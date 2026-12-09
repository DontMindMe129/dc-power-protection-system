#include "uart_log.h"

#include <stdarg.h>
#include <stdio.h>

#include "FreeRTOS.h"
#include "stream_buffer.h"
#include "task.h"

#include "usart.h" /* huart1 (CubeMX) */

#define LOG_BUF_SIZE    512u   /* ~45 ms of output at 115200 baud */
#define LOG_LINE_MAX    96u
#define LOG_CHUNK       64u    /* bytes per DMA transfer */
#define LOG_TX_TIMEOUT  pdMS_TO_TICKS(100)   /* 64 B take ~6 ms */

static StreamBufferHandle_t s_buf;
static TaskHandle_t s_task;
static volatile uint32_t s_dropped;   /* lines lost to a full buffer */

void uart_log_printf(const char *fmt, ...)
{
    if (s_buf == NULL)
        return;

    char line[LOG_LINE_MAX];
    int n = snprintf(line, sizeof line, "[%lu] ", (unsigned long)xTaskGetTickCount());

    va_list ap;
    va_start(ap, fmt);
    n += vsnprintf(line + n, sizeof line - (size_t)n, fmt, ap);
    va_end(ap);

    /* Cut too-long lines but keep the line ending. */
    if (n > (int)sizeof line - 3)
        n = (int)sizeof line - 3;
    line[n++] = '\r';
    line[n++] = '\n';

    /*
     * A stream buffer allows one writer at a time; several tasks log.
     * Suspending the scheduler serialises them without a mutex and leaves
     * every interrupt running. The copy is a few microseconds.
     */
    vTaskSuspendAll();
    if (xStreamBufferSpacesAvailable(s_buf) >= (size_t)n)
        (void)xStreamBufferSend(s_buf, line, (size_t)n, 0);
    else
        s_dropped++;      /* whole line or nothing: no half lines */
    (void)xTaskResumeAll();
}

/* Overrides the weak HAL callback: DMA finished sending the chunk. */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart == &huart1 && s_task != NULL) {
        BaseType_t woken = pdFALSE;
        vTaskNotifyGiveFromISR(s_task, &woken);
        portYIELD_FROM_ISR(woken);
    }
}

static void log_task(void *arg)
{
    (void)arg;
    static uint8_t chunk[LOG_CHUNK];   /* read by DMA: must outlive the call */
    uint32_t dropped_reported = 0;

    for (;;) {
        size_t n = xStreamBufferReceive(s_buf, chunk, sizeof chunk, portMAX_DELAY);

        if (HAL_UART_Transmit_DMA(&huart1, chunk, (uint16_t)n) == HAL_OK) {
            if (ulTaskNotifyTake(pdTRUE, LOG_TX_TIMEOUT) == 0u)
                (void)HAL_UART_AbortTransmit(&huart1);   /* stuck: give up chunk */
        }

        /* Report losses once the buffer has drained. */
        uint32_t dropped = s_dropped;
        if (dropped != dropped_reported && xStreamBufferIsEmpty(s_buf)) {
            uart_log_printf("log: %lu lines dropped", (unsigned long)(dropped - dropped_reported));
            dropped_reported = dropped;
        }
    }
}

void uart_log_start(void)
{
    s_buf = xStreamBufferCreate(LOG_BUF_SIZE, 1);
    configASSERT(s_buf != NULL);

    /* Lowest application priority: logging only uses spare CPU time.
     * 256 words: it formats the "dropped" line itself (vsnprintf). */
    BaseType_t ok = xTaskCreate(log_task, "log", 256, NULL,
                                tskIDLE_PRIORITY + 1, &s_task);
    configASSERT(ok == pdPASS);
}
