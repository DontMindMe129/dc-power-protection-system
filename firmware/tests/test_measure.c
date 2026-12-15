/*
 * measure_convert / mavg: FR-03..05 conversion, V_REFINT rail compensation,
 * invalid data (SW Spec 3). Accuracy against PR-PERF-04..07 needs the board.
 *
 * With vrefint_mv = 1200 and raw_vrefint = 1500: 1 count = 0.8 mV at the pin,
 *   V = raw * 0.8 * 7.6 = raw * 6.08 mV,  I = raw * 0.8 / 0.6 = raw * 4/3 mA.
 */
#include <stdlib.h>

#include "check.h"
#include "measure.h"

static measure_cal_t cal;

static measurement_t conv(uint16_t vin, uint16_t vload, uint16_t iload, uint16_t vref)
{
    adc_raw_t raw = { .vin = vin, .vload = vload, .iload = iload, .vrefint = vref };
    measurement_t m;
    measure_convert(&cal, &raw, &m);
    return m;
}

static void nominal_conversion(void)
{
    measure_cal_default(&cal);
    measurement_t m = conv(2000, 1000, 750, 1500);
    CHECK(m.valid);
    CHECK(m.vdd_mv == 3276);
    CHECK(m.vin_mv == 12160);
    CHECK(m.vload_mv == 6080);
    CHECK(m.iload_ma == 1000);

    m = conv(4095, 4095, 4095, 1500);   /* full scale: no overflow */
    CHECK(m.valid);
    CHECK(m.vin_mv == 24898);
    CHECK(m.iload_ma == 5460);
}

/* Same 1.6 V at the pin read on a 3.0 V and a 3.3 V rail: same result. */
static void rail_compensation(void)
{
    measure_cal_default(&cal);
    const measurement_t a = conv(2184, 0, 0, 1638);   /* rail 3.0 V */
    const measurement_t b = conv(1985, 0, 0, 1489);   /* rail 3.3 V */
    CHECK(a.valid && b.valid);
    CHECK(abs(a.vin_mv - 12160) <= 10);   /* 1 LSB ~ 6 mV at the connector */
    CHECK(abs(b.vin_mv - 12160) <= 10);
}

/* Implausible rail / V_REFINT: data invalid and all values zeroed. */
static void invalid_reference(void)
{
    measure_cal_default(&cal);
    measurement_t m = conv(2000, 2000, 2000, 0);
    CHECK(!m.valid);
    CHECK(m.vin_mv == 0 && m.iload_ma == 0);

    CHECK(!conv(2000, 0, 0, 1200).valid);   /* rail 4.1 V > MAX */
    CHECK(!conv(2000, 0, 0, 2000).valid);   /* rail 2.5 V < MIN */
    CHECK(conv(2000, 0, 0, 1365).valid);    /* rail 3.6 V, edge */
}

/* Per-board gain (ppm) then offset; negative results keep their sign. */
static void calibration(void)
{
    measure_cal_default(&cal);
    cal.vin_gain_ppm = 1010000;
    cal.vin_offset_mv = -20;
    cal.i_offset_ma = -5;
    measurement_t m = conv(2000, 1000, 0, 1500);
    CHECK(m.vin_mv == 12282 - 20);      /* 12160 x 1.01 = 12281.6 */
    CHECK(m.vload_mv == 6080);          /* other channels untouched */
    CHECK(m.iload_ma == -5);
}

static void moving_average(void)
{
    mavg_t f;
    mavg_reset(&f);
    CHECK(mavg_push(&f, 100) == 100);
    CHECK(!mavg_full(&f));
    CHECK(mavg_push(&f, 200) == 150);
    CHECK(mavg_push(&f, 300) == 200);
    CHECK(mavg_push(&f, 400) == 250);
    CHECK(mavg_full(&f));
    CHECK(mavg_push(&f, 500) == 350);   /* oldest (100) dropped */

    mavg_reset(&f);
    CHECK(!mavg_full(&f));
    CHECK(mavg_push(&f, -3) == -3);
    CHECK(mavg_push(&f, -4) == -4);     /* -3.5 rounds away from zero */
}

/* SW Spec 3: one implausible scan costs one evaluation, not the average. */
static void filter_tolerates_one_bad_scan(void)
{
    const adc_raw_t ok  = { .vin = 2000, .vload = 1000, .iload = 750, .vrefint = 1500 };
    const adc_raw_t bad = { .vin = 2000, .vload = 1000, .iload = 750, .vrefint = 1000 };
    measure_filter_t f = {0};
    measurement_t m;
    measure_cal_default(&cal);

    for (int i = 0; i < 4; i++) {
        measure_filter_step(&f, &cal, &ok, &m);
        CHECK(m.valid == (i == 3));            /* valid with the 4th sample */
    }

    measure_filter_step(&f, &cal, &bad, &m);
    CHECK(!m.valid);
    measure_filter_step(&f, &cal, &ok, &m);
    CHECK(m.valid);
    CHECK(m.vin_mv == 12160 && m.vload_mv == 6080 && m.iload_ma == 1000);

    /* two in a row: the average restarts */
    measure_filter_step(&f, &cal, &bad, &m);
    measure_filter_step(&f, &cal, &bad, &m);
    for (int i = 0; i < 4; i++) {
        measure_filter_step(&f, &cal, &ok, &m);
        CHECK(m.valid == (i == 3));
    }

    /* no scan at all: restarts at once, the kept samples are too old */
    measure_filter_step(&f, &cal, NULL, &m);
    CHECK(!m.valid);
    for (int i = 0; i < 4; i++) {
        measure_filter_step(&f, &cal, &ok, &m);
        CHECK(m.valid == (i == 3));
    }
}

int main(void)
{
    nominal_conversion();
    rail_compensation();
    invalid_reference();
    calibration();
    moving_average();
    filter_tolerates_one_bad_scan();
    return failures;
}
