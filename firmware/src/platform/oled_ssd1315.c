#include "oled_ssd1315.h"

#include <string.h>

#include "FreeRTOS.h"
#include "task.h"

#include "font5x7.h"
#include "i2c.h" /* hi2c1 (CubeMX) */

#define OLED_ADDR        (0x3Cu << 1)   /* HAL wants the 8-bit form */
#define OLED_W           128u
#define OLED_PAGES       8u             /* 8 rows of 8 px */
#define CTRL_CMD         0x00u          /* control byte: commands follow */
#define CTRL_DATA        0x40u          /* control byte: display RAM follows */
#define CMD_TIMEOUT_MS   10u
#define SCL_PIN          GPIO_PIN_6     /* GPIOB, as in HAL_I2C_MspInit */
#define SDA_PIN          GPIO_PIN_7
#define FLUSH_TIMEOUT    pdMS_TO_TICKS(50)   /* 1 KB @ 400 kHz ~ 23 ms */

static uint8_t s_fb[OLED_PAGES * OLED_W];   /* byte = 8 vertical px of one page */

static TaskHandle_t  s_waiter;
static volatile bool s_i2c_error;

static bool send_cmds(const uint8_t *cmds, uint16_t n)
{
    return HAL_I2C_Mem_Write(&hi2c1, OLED_ADDR, CTRL_CMD, I2C_MEMADD_SIZE_8BIT,
                             (uint8_t *)cmds, n, CMD_TIMEOUT_MS) == HAL_OK;
}

/*
 * Frees a stuck bus. An MCU reset in the middle of a flush can leave the OLED
 * holding SDA low, and the F1 I2C can latch its BUSY flag; HAL then returns
 * HAL_BUSY forever. Nine SCL pulses finish the pending byte + ACK, and the
 * DeInit / Init pair resets the peripheral (SWRST) and its DMA channel.
 */
static void bus_recover(void)
{
    (void)HAL_I2C_DeInit(&hi2c1);

    GPIO_InitTypeDef io = { .Pin = SCL_PIN | SDA_PIN, .Mode = GPIO_MODE_OUTPUT_OD,
                            .Speed = GPIO_SPEED_FREQ_LOW };
    HAL_GPIO_WritePin(GPIOB, SCL_PIN | SDA_PIN, GPIO_PIN_SET);   /* released */
    HAL_GPIO_Init(GPIOB, &io);
    for (int i = 0; i < 9; i++) {
        HAL_GPIO_WritePin(GPIOB, SCL_PIN, GPIO_PIN_RESET);
        vTaskDelay(1);
        HAL_GPIO_WritePin(GPIOB, SCL_PIN, GPIO_PIN_SET);
        vTaskDelay(1);
    }

    (void)HAL_I2C_Init(&hi2c1);   /* MspInit gives the pins back to I2C1 */
}

bool oled_init(void)
{
    static const uint8_t init[] = {
        0xAE,             /* display off                              */
        0xD5, 0x80,       /* clock divide / oscillator: default       */
        0xA8, 0x3F,       /* multiplex: 64 rows                       */
        0xD3, 0x00,       /* display offset 0                         */
        0x40,             /* start line 0                             */
        0x8D, 0x14,       /* charge pump on (module has no 7-12 V)    */
        0x20, 0x00,       /* horizontal addressing: one burst = full  */
        0xA1,             /* column 127 = SEG0 (flip X)               */
        0xC8,             /* scan COM63..0 (flip Y): text upright     */
        0xDA, 0x12,       /* COM pins: alternative, for 128x64        */
        0x81, 0xCF,       /* contrast                                 */
        0xD9, 0xF1,       /* pre-charge                               */
        0xDB, 0x40,       /* VCOMH level                              */
        0xA4,             /* show RAM content                         */
        0xA6,             /* normal (not inverted)                    */
        0xAF,             /* display on                               */
    };
    bus_recover();
    oled_clear();
    return send_cmds(init, sizeof init) && oled_flush();
}

void oled_clear(void)
{
    memset(s_fb, 0, sizeof s_fb);
}

void oled_text(uint8_t col, uint8_t row, const char *s, bool inverted)
{
    if (row >= OLED_ROWS)
        return;
    uint8_t *p = &s_fb[row * OLED_W];
    const uint8_t mask = inverted ? 0xFFu : 0x00u;

    for (; *s != '\0' && col < OLED_COLS; s++, col++) {
        uint8_t ch = (uint8_t)*s;
        if (ch < FONT_FIRST || ch > FONT_LAST)
            ch = '?';
        uint8_t *cell = p + col * (FONT_WIDTH + 1u);
        for (unsigned i = 0; i < FONT_WIDTH; i++)
            cell[i] = font5x7[ch - FONT_FIRST][i] ^ mask;
        cell[FONT_WIDTH] = mask;   /* 1 px gap */
    }
}

bool oled_flush(void)
{
    /* Write window = whole screen, so the RAM pointer starts at (0,0). */
    static const uint8_t window[] = { 0x21, 0, OLED_W - 1u, 0x22, 0, OLED_PAGES - 1u };
    if (!send_cmds(window, sizeof window))
        return false;

    s_waiter = xTaskGetCurrentTaskHandle();
    s_i2c_error = false;
    (void)ulTaskNotifyTake(pdTRUE, 0);   /* drop a stale notification */

    if (HAL_I2C_Mem_Write_DMA(&hi2c1, OLED_ADDR, CTRL_DATA, I2C_MEMADD_SIZE_8BIT,
                              s_fb, sizeof s_fb) != HAL_OK)
        return false;

    if (ulTaskNotifyTake(pdTRUE, FLUSH_TIMEOUT) == 0u)
        return false;   /* bus stuck: the caller's oled_init() recovers it */
    return !s_i2c_error;
}

/* ---- HAL callbacks (I2C1 is used by the OLED only) ---- */

static void wake_waiter(void)
{
    if (s_waiter != NULL) {
        BaseType_t woken = pdFALSE;
        vTaskNotifyGiveFromISR(s_waiter, &woken);
        portYIELD_FROM_ISR(woken);
    }
}

void HAL_I2C_MemTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    (void)hi2c;
    wake_waiter();
}

void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
    (void)hi2c;
    s_i2c_error = true;
    wake_waiter();
}
