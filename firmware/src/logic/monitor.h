/*
 * Evaluation of the operating conditions (FR-07..FR-09, PR 5.1, SW Spec 5).
 *
 * Called once per measurement (every 1 ms) with the filtered values. Returns
 * the current warnings and the trip conditions; the state machine decides
 * what to do with them.
 *
 * Comparison wording follows the PR text:
 *   V_in "giam den / tang den nguong"   -> <= / >=
 *   I_load "vuot nguong"                -> >
 *   V_drop "dat nguong"                 -> >=
 *
 * Latency (PR-PERF-11, <= 10 ms from the condition to the switch OFF):
 *   wait for next sample        <= 1 ms
 *   4-sample average reaching
 *   the threshold                <= 4 ms
 *   trip confirmation (2 evals)  +1 ms
 *   task + GPIO                  << 0.1 ms
 *   total                        ~ 6 ms, leaving margin for the switch turn-off.
 */
#ifndef MONITOR_H
#define MONITOR_H

#include <stdbool.h>
#include <stdint.h>

#include "config.h"
#include "measure.h"

#define MON_TRIP_CONFIRM      2u    /* consecutive evaluations at trip level */
#define MON_HYST_VIN_MV       50    /* warning exit hysteresis */
#define MON_HYST_I_MA         20
#define MON_HYST_VDROP_MV     20
/*
 * V_drop is not evaluated during the first 20 ms after turn-on: V_load needs
 * time to rise through the switch and the load capacitance, and V_drop would
 * otherwise read as the full V_in. Design choice for SW Spec 11 "loc / xu ly
 * nhieu"; to be verified on the board.
 */
#define MON_VDROP_BLANK_MS    20u

typedef struct {
    bool     active;       /* in the warning band (with hysteresis) */
    uint32_t elapsed_ms;   /* continuous time in the band while ON  */
} band_t;

typedef struct {
    band_t   uv, ov, ih;
    bool     vdrop_warn;
    uint32_t warn;         /* warnings of the last valid evaluation */
    uint8_t  cnt_uv, cnt_ov, cnt_i, cnt_vdrop, cnt_data;
    uint32_t on_ms;        /* time since the output was turned ON */
} monitor_t;

typedef struct {
    uint32_t warn;   /* WARN_* bits  */
    uint32_t trip;   /* FAULT_* bits */
} monitor_result_t;

void monitor_reset(monitor_t *m);

monitor_result_t monitor_step(monitor_t *m, const protection_config_t *cfg,
                              const measurement_t *x, bool output_on, uint32_t dt_ms);

/* V_in inside the range where turning the output ON is allowed. */
bool monitor_vin_allows_on(const protection_config_t *cfg, int32_t vin_mv);

#endif /* MONITOR_H */
