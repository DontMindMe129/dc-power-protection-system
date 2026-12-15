/*
 * monitor_step: FR-07 (evaluation), FR-08 (warnings), FR-09 (trip by level
 * or time), SW Spec 5.1-5.3. Default config = RESISTIVE:
 *   V_in  UV trip 4600 / warn 4800, OV warn 15200 / trip 15600 mV,
 *         UV time 500 ms, OV time 200 ms
 *   I     warn 950 / trip 1500 mA, time 100 ms
 *   Vdrop warn 300 / trip 500 mV
 */
#include "check.h"
#include "monitor.h"
#include "codes.h"

static protection_config_t cfg;
static monitor_t mon;

static measurement_t meas(int32_t vin, int32_t vload, int32_t i)
{
    measurement_t x = { .vin_mv = vin, .vload_mv = vload, .iload_ma = i, .valid = true };
    return x;
}

static monitor_result_t step(measurement_t x, bool on)
{
    return monitor_step(&mon, &cfg, &x, on, 1u);
}

/* Run n 1 ms steps; return the result of the last one. */
static monitor_result_t run(int n, measurement_t x, bool on)
{
    monitor_result_t r = {0};
    for (int k = 0; k < n; k++)
        r = step(x, on);
    return r;
}

static void setup(void)
{
    config_default(&cfg);
    monitor_reset(&mon);
}

static void normal_no_warn_no_trip(void)
{
    setup();
    monitor_result_t r = run(1000, meas(12000, 11900, 500), true);
    CHECK(r.warn == 0u);
    CHECK(r.trip == 0u);
}

/* "vuot nguong" = strictly above; trip only after MON_TRIP_CONFIRM samples. */
static void current_level_trip(void)
{
    setup();
    CHECK(!(run(50, meas(12000, 11900, 1500), true).trip & FAULT_I_LEVEL));

    setup();
    CHECK(!(step(meas(12000, 11900, 1501), true).trip & FAULT_I_LEVEL));
    CHECK(step(meas(12000, 11900, 1501), true).trip & FAULT_I_LEVEL);
}

/* Warn immediately, trip when the allowed time has elapsed, not before. */
static void current_time_trip(void)
{
    setup();
    monitor_result_t r = step(meas(12000, 11900, 1000), true);
    CHECK(r.warn & WARN_I_HIGH);
    CHECK(!(r.trip & FAULT_I_TIME));
    r = run(98, meas(12000, 11900, 1000), true);          /* t = 99 ms */
    CHECK(!(r.trip & FAULT_I_TIME));
    r = step(meas(12000, 11900, 1000), true);             /* t = 100 ms */
    CHECK(r.trip & FAULT_I_TIME);
    CHECK(!(r.trip & FAULT_I_LEVEL));
}

/* Each continuous interval counts on its own (PR 5.1); hysteresis holds the band. */
static void current_time_resets_when_band_left(void)
{
    setup();
    run(60, meas(12000, 11900, 1000), true);
    run(60, meas(12000, 11900, 940), true);    /* inside hysteresis: still counting */
    CHECK(run(1, meas(12000, 11900, 1000), true).trip & FAULT_I_TIME);

    setup();
    run(60, meas(12000, 11900, 1000), true);
    monitor_result_t r = step(meas(12000, 11900, 900), true);   /* left the band */
    CHECK(r.warn == 0u);
    r = run(60, meas(12000, 11900, 1000), true);
    CHECK(!(r.trip & FAULT_I_TIME));
}

/* The allowed-time counters run only while the output is ON. */
static void time_counters_only_while_on(void)
{
    setup();
    monitor_result_t r = run(2000, meas(4700, 0, 1000), false);
    CHECK(r.warn == (WARN_VIN_LOW | WARN_I_HIGH));
    CHECK(r.trip == 0u);
}

static void vin_uv(void)
{
    setup();
    monitor_result_t r = run(10, meas(4601, 4500, 100), true);
    CHECK(r.warn & WARN_VIN_LOW);
    CHECK(!(r.trip & FAULT_VIN_UV_LEVEL));

    setup();
    r = run(2, meas(4600, 4500, 100), true);              /* "giam den" = <= */
    CHECK(r.trip & FAULT_VIN_UV_LEVEL);

    setup();
    r = run(499, meas(4700, 4600, 100), true);
    CHECK(!(r.trip & FAULT_VIN_UV_TIME));
    CHECK(step(meas(4700, 4600, 100), true).trip & FAULT_VIN_UV_TIME);
}

/* Warning exit needs warn + hysteresis; then the warning clears (FR-08). */
static void vin_uv_warning_hysteresis(void)
{
    setup();
    CHECK(step(meas(4800, 4700, 100), false).warn & WARN_VIN_LOW);
    CHECK(step(meas(4850, 4750, 100), false).warn & WARN_VIN_LOW);
    CHECK(!(step(meas(4851, 4750, 100), false).warn & WARN_VIN_LOW));
}

static void vin_ov(void)
{
    setup();
    monitor_result_t r = run(2, meas(15600, 15500, 100), true);
    CHECK(r.trip & FAULT_VIN_OV_LEVEL);

    setup();
    r = run(199, meas(15300, 15200, 100), true);
    CHECK(r.warn & WARN_VIN_HIGH);
    CHECK(!(r.trip & FAULT_VIN_OV_TIME));
    CHECK(step(meas(15300, 15200, 100), true).trip & FAULT_VIN_OV_TIME);
}

/* V_drop only while ON, and only after the turn-on blanking time. */
static void vdrop_only_while_on(void)
{
    setup();
    monitor_result_t r = run(1000, meas(12000, 0, 0), false);
    CHECK(r.trip == 0u);
    CHECK(r.warn == 0u);

    setup();
    r = run(MON_VDROP_BLANK_MS, meas(12000, 11400, 500), true);  /* first evaluation */
    CHECK(!(r.trip & FAULT_VDROP));
    CHECK(r.warn & WARN_VDROP);
    CHECK(step(meas(12000, 11400, 500), true).trip & FAULT_VDROP);

    setup();
    r = run(100, meas(12000, 11650, 500), true);   /* 350 mV: warning only */
    CHECK(r.warn == WARN_VDROP);
    CHECK(r.trip == 0u);
}

/* Invalid data: FAULT_DATA while ON (SW Spec 3), nothing while OFF. */
static void invalid_data(void)
{
    measurement_t bad = meas(12000, 11900, 500);
    bad.valid = false;

    setup();
    CHECK(run(100, bad, false).trip == 0u);

    setup();
    run(60, meas(12000, 11900, 1000), true);
    CHECK(!(step(bad, true).trip & FAULT_DATA));
    CHECK(step(bad, true).trip & FAULT_DATA);
    /* stale band timers are dropped: the 60 ms above i_warn do not carry over */
    CHECK(!(run(60, meas(12000, 11900, 1000), true).trip & FAULT_I_TIME));
}

/* One lost evaluation while ON: no fault, warnings kept, and the time above
 * i_warn keeps counting (it must not extend the PR-PERF-03 limit). */
static void one_invalid_evaluation_is_ridden_through(void)
{
    const measurement_t high = meas(12000, 11900, 1000);   /* i_time = 100 ms */
    measurement_t bad = high;
    bad.valid = false;

    setup();
    run(60, high, true);
    monitor_result_t r = step(bad, true);
    CHECK(r.trip == 0u);
    CHECK(r.warn == WARN_I_HIGH);
    CHECK(!(run(38, high, true).trip & FAULT_I_TIME));     /* 99 ms */
    CHECK(step(high, true).trip & FAULT_I_TIME);           /* 100 ms */
}

/* Several causes at once are all reported (Design Spec 6.5). */
static void several_causes(void)
{
    setup();
    monitor_result_t r = run(2, meas(4500, 4400, 1600), true);
    CHECK(r.trip & FAULT_VIN_UV_LEVEL);
    CHECK(r.trip & FAULT_I_LEVEL);
}

static void vin_allows_on(void)
{
    config_default(&cfg);
    CHECK(!monitor_vin_allows_on(&cfg, 4600));
    CHECK(monitor_vin_allows_on(&cfg, 4601));
    CHECK(monitor_vin_allows_on(&cfg, 15599));
    CHECK(!monitor_vin_allows_on(&cfg, 15600));
}

int main(void)
{
    normal_no_warn_no_trip();
    current_level_trip();
    current_time_trip();
    current_time_resets_when_band_left();
    time_counters_only_while_on();
    vin_uv();
    vin_uv_warning_hysteresis();
    vin_ov();
    vdrop_only_while_on();
    invalid_data();
    one_invalid_evaluation_is_ridden_through();
    several_causes();
    vin_allows_on();
    return failures;
}
