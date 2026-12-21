/*
 * ADC raw counts -> mV / mA, with V_REFINT compensation of the 3.3 V rail.
 *
 * Front-end (schematic):
 *   V_in, V_load : (R39 3.3k + R31 3.3k) / R32 1k divider -> x7.6
 *   I_load       : 10 mOhm shunt x INA180A3 (100 V/V) x R15/R16 (0.6) = 0.6 V/A
 *
 * The ADC measures against VDDA = the 3.3 V rail (+-3 %). V_REFINT (~1.2 V,
 * independent of the rail) is sampled in the same scan, so
 *     pin_mV = raw * VREFINT_mV / raw_vrefint
 * and the rail value cancels out.
 */
#ifndef MEASURE_H
#define MEASURE_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint16_t vin;
    uint16_t vload;
    uint16_t iload;
    uint16_t vrefint;
} adc_raw_t;

/*
 * Per-board calibration (HW Spec 5.8 budget). V_REFINT is 1.16-1.26 V on
 * the F103 with no factory value, so absolute accuracy needs a measured
 * board: adjust vrefint_mv first, then gains/offsets.
 */
typedef struct {
    int32_t vrefint_mv;
    int32_t vin_gain_ppm;    /* 1000000 = x1.0 */
    int32_t vin_offset_mv;
    int32_t vload_gain_ppm;
    int32_t vload_offset_mv;
    int32_t i_gain_ppm;
    int32_t i_offset_ma;
} measure_cal_t;

typedef struct {
    int32_t vin_mv;
    int32_t vload_mv;
    int32_t iload_ma;
    int32_t vdd_mv;    /* computed rail, for diagnostics */
    bool    valid;     /* false: rail implausible / V_REFINT unusable */
} measurement_t;

#define MEASURE_VDD_MIN_MV 2800
#define MEASURE_VDD_MAX_MV 3600

void measure_cal_default(measure_cal_t *cal);
void measure_convert(const measure_cal_t *cal, const adc_raw_t *raw, measurement_t *out);

/* Moving average over MAVG_N samples, used on the protection path. */
#define MAVG_N 4u
typedef struct {
    int32_t  hist[MAVG_N];
    int32_t  sum;
    uint8_t  idx;
    uint8_t  count;
} mavg_t;

void    mavg_reset(mavg_t *f);
int32_t mavg_push(mavg_t *f, int32_t x);   /* returns the current average */
bool    mavg_full(const mavg_t *f);

/* Raw scans -> filtered measurement (SW Spec 3). Zero-initialise before use. */
typedef struct {
    mavg_t vin, vload, iload;
    bool   last_bad;   /* the previous step had no usable scan */
} measure_filter_t;

/*
 * One evaluation. raw = NULL: no new scan arrived in time. out->valid only
 * with a full average of usable scans.
 * A single implausible scan is dropped: this evaluation is invalid, the
 * average is kept. A second one in a row, or no scan at all, restarts the
 * average so stale values never mix with new ones.
 */
void measure_filter_step(measure_filter_t *f, const measure_cal_t *cal,
                         const adc_raw_t *raw, measurement_t *out);

#endif /* MEASURE_H */
