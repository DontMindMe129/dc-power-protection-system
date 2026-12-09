#include "adc_sampler.h"

#include "adc.h" /* hadc1, hdma_adc1 (CubeMX) */
#include "tim.h" /* htim3 */

/* Rank order set in CubeMX: IN0 V_in, IN1 V_load, IN2 I_load, V_REFINT. */
enum { RANK_VIN, RANK_VLOAD, RANK_ILOAD, RANK_VREFINT, RANK_COUNT };

extern DMA_HandleTypeDef hdma_adc1;

static uint16_t s_dma_buf[RANK_COUNT];   /* written by DMA only */

/* Written by the DMA IRQ, read by take() inside a critical section. */
static adc_raw_t s_latest;
static uint32_t  s_scans;
static uint32_t  s_scans_taken;          /* consumer side only */

static TaskHandle_t s_notify;

void adc_sampler_start(TaskHandle_t notify)
{
    s_notify = notify;

    /* F1 ADC needs a self-calibration after power-up (RM0008 11.4). */
    if (HAL_ADCEx_Calibration_Start(&hadc1) != HAL_OK)
        Error_Handler();

    /* Arms the ADC: it now waits for TIM3 TRGO, nothing converts yet. */
    if (HAL_ADC_Start_DMA(&hadc1, (uint32_t *)s_dma_buf, RANK_COUNT) != HAL_OK)
        Error_Handler();

    /* HAL also enables the half-transfer IRQ; with a 4-sample buffer it would
     * fire mid-scan, 1000 useless interrupts per second. */
    __HAL_DMA_DISABLE_IT(&hdma_adc1, DMA_IT_HT);

    if (HAL_TIM_Base_Start(&htim3) != HAL_OK)
        Error_Handler();
}

/*
 * DMA transfer complete = one full scan in s_dma_buf. The next scan starts
 * ~1 ms later, so copying here never races the DMA.
 * Overrides the weak HAL callback (only ADC1 exists on this board).
 */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    (void)hadc;

    s_latest.vin     = s_dma_buf[RANK_VIN];
    s_latest.vload   = s_dma_buf[RANK_VLOAD];
    s_latest.iload   = s_dma_buf[RANK_ILOAD];
    s_latest.vrefint = s_dma_buf[RANK_VREFINT];
    s_scans++;

    if (s_notify != NULL) {
        BaseType_t woken = pdFALSE;
        vTaskNotifyGiveFromISR(s_notify, &woken);
        portYIELD_FROM_ISR(woken);
    }
}

uint32_t adc_sampler_take(adc_raw_t *out)
{
    /* Masks IRQs at priority >= 5, including the DMA IRQ: the snapshot and
     * the counter are read as one consistent pair. */
    taskENTER_CRITICAL();
    uint32_t scans = s_scans;
    adc_raw_t raw = s_latest;
    taskEXIT_CRITICAL();

    uint32_t elapsed = scans - s_scans_taken;   /* wraps correctly */
    if (elapsed != 0u) {
        *out = raw;
        s_scans_taken = scans;
    }
    return elapsed;
}
