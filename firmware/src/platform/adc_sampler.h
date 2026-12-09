/*
 * adc_sampler: 1 kHz sampling of V_in, V_load, I_load and V_REFINT.
 *
 * Chain (all hardware, no CPU per sample):
 *   TIM3 update (1 kHz) -> TRGO -> ADC1 scans 4 ranks (~84 us)
 *   -> DMA1_Ch1 writes 4 halfwords (circular) -> transfer-complete IRQ.
 *
 * The IRQ copies the scan to a snapshot, counts it and wakes the consumer
 * task with a task notification. The consumer calls adc_sampler_take().
 */
#ifndef ADC_SAMPLER_H
#define ADC_SAMPLER_H

#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"

#include "measure.h" /* adc_raw_t */

/*
 * Calibrates the ADC and starts TIM3 + ADC + DMA.
 * notify: task woken after each scan (NULL = nobody, poll with take()).
 * Call once, before or after the scheduler starts.
 */
void adc_sampler_start(TaskHandle_t notify);

/*
 * Copies the latest scan to *out and returns how many scans happened since
 * the previous call (0 = nothing new, *out untouched).
 * One scan = 1 ms of TIM3 (crystal-driven), so the return value is the
 * real elapsed time in ms for dt_ms (SW Spec 5.2). Values > 1 mean the
 * consumer missed scans.
 */
uint32_t adc_sampler_take(adc_raw_t *out);

#endif /* ADC_SAMPLER_H */
