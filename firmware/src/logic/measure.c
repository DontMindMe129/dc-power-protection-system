#include "measure.h"

#include <stddef.h>

/* Divider (3.3k + 3.3k + 1k) / 1k = 7.6 = 76 / 10 */
#define VDIV_NUM 76
#define VDIV_DEN 10
/* Current: 0.6 mV per mA -> mA = mV * 10 / 6 */
#define I_NUM 10
#define I_DEN 6

/* Rounded division of a non-negative or negative value by a positive divisor. */
static int64_t div_round(int64_t num, int64_t den)
{
    return (num >= 0) ? (num + den / 2) / den : -((-num + den / 2) / den);
}

static int32_t apply_cal(int64_t value, int32_t gain_ppm, int32_t offset)
{
    return (int32_t)(div_round(value * gain_ppm, 1000000) + offset);
}

void measure_cal_default(measure_cal_t *cal)
{
    cal->vrefint_mv      = 1200;   /* datasheet typical; replace per board */
    cal->vin_gain_ppm    = 1000000;
    cal->vin_offset_mv   = 0;
    cal->vload_gain_ppm  = 1000000;
    cal->vload_offset_mv = 0;
    cal->i_gain_ppm      = 1000000;
    cal->i_offset_ma     = 0;
}

void measure_convert(const measure_cal_t *cal, const adc_raw_t *raw, measurement_t *out)
{
    out->valid = false;
    out->vin_mv = out->vload_mv = out->iload_ma = out->vdd_mv = 0;

    if (raw->vrefint == 0u) {
        return;
    }

    const int64_t vref_mv = cal->vrefint_mv;
    const int64_t vref_raw = raw->vrefint;

    out->vdd_mv = (int32_t)div_round(vref_mv * 4095, vref_raw);
    if (out->vdd_mv < MEASURE_VDD_MIN_MV || out->vdd_mv > MEASURE_VDD_MAX_MV) {
        return;   /* rail or V_REFINT reading not plausible: data invalid */
    }

    /* x_mV_at_connector = raw * vref_mV / vref_raw * 7.6 */
    out->vin_mv = apply_cal(div_round((int64_t)raw->vin * vref_mv * VDIV_NUM, vref_raw * VDIV_DEN),
                            cal->vin_gain_ppm, cal->vin_offset_mv);
    out->vload_mv = apply_cal(div_round((int64_t)raw->vload * vref_mv * VDIV_NUM, vref_raw * VDIV_DEN),
                              cal->vload_gain_ppm, cal->vload_offset_mv);
    out->iload_ma = apply_cal(div_round((int64_t)raw->iload * vref_mv * I_NUM, vref_raw * I_DEN),
                              cal->i_gain_ppm, cal->i_offset_ma);
    out->valid = true;
}

void mavg_reset(mavg_t *f)
{
    for (size_t i = 0; i < MAVG_N; i++) {
        f->hist[i] = 0;
    }
    f->sum = 0;
    f->idx = 0;
    f->count = 0;
}

int32_t mavg_push(mavg_t *f, int32_t x)
{
    f->sum -= f->hist[f->idx];
    f->hist[f->idx] = x;
    f->sum += x;
    f->idx = (uint8_t)((f->idx + 1u) % MAVG_N);
    if (f->count < MAVG_N) {
        f->count++;
    }
    return (int32_t)div_round(f->sum, f->count);
}

bool mavg_full(const mavg_t *f)
{
    return f->count >= MAVG_N;
}

void measure_filter_step(measure_filter_t *f, const measure_cal_t *cal,
                         const adc_raw_t *raw, measurement_t *out)
{
    *out = (measurement_t){0};
    if (raw != NULL) {
        measure_convert(cal, raw, out);
    }

    if (!out->valid) {
        if (raw == NULL || f->last_bad) {
            *f = (measure_filter_t){0};
        }
        f->last_bad = true;
        return;
    }
    f->last_bad = false;
    out->vin_mv   = mavg_push(&f->vin, out->vin_mv);
    out->vload_mv = mavg_push(&f->vload, out->vload_mv);
    out->iload_ma = mavg_push(&f->iload, out->iload_ma);
    out->valid    = mavg_full(&f->vin);
}
