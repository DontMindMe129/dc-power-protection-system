/*
 * config_validate: every rule of SW Spec 4.1 (FR-01), each checked at the
 * last accepted value and the first rejected one.
 */
#include <stddef.h>

#include "check.h"
#include "config.h"

static protection_config_t c;

/* The default set with one or two fields changed, then validated. */
#define WITH(...) (config_default(&c), __VA_ARGS__, config_validate(&c))

static void profiles_are_valid(void)
{
    for (int p = 0; p < PROFILE_CUSTOM; p++) {
        config_load_profile(&c, (profile_t)p);
        CHECK(config_validate(&c) == CFG_OK);
    }
    CHECK(config_validate(NULL) != CFG_OK);
}

static void vin(void)
{
    CHECK(WITH(c.vin_uv_trip_mv = 4500) == CFG_OK);
    CHECK(WITH(c.vin_uv_trip_mv = 4499) == CFG_ERR_VIN_RANGE);
    CHECK(WITH(c.vin_ov_trip_mv = 15900) == CFG_OK);
    CHECK(WITH(c.vin_ov_trip_mv = 15901) == CFG_ERR_VIN_RANGE);   /* HW OVP ~16 V */

    /* gap >= 100 mV between each pair of neighbours */
    CHECK(WITH(c.vin_uv_warn_mv = 4700) == CFG_OK);               /* uv_trip 4600 */
    CHECK(WITH(c.vin_uv_warn_mv = 4699) == CFG_ERR_VIN_ORDER);
    CHECK(WITH(c.vin_ov_warn_mv = 4900) == CFG_OK);               /* uv_warn 4800 */
    CHECK(WITH(c.vin_ov_warn_mv = 4899) == CFG_ERR_VIN_ORDER);
    CHECK(WITH(c.vin_ov_trip_mv = 15300) == CFG_OK);              /* ov_warn 15200 */
    CHECK(WITH(c.vin_ov_trip_mv = 15299) == CFG_ERR_VIN_ORDER);

    CHECK(WITH(c.vin_uv_time_ms = 10, c.vin_ov_time_ms = 60000) == CFG_OK);
    CHECK(WITH(c.vin_uv_time_ms = 60000, c.vin_ov_time_ms = 10) == CFG_OK);
    CHECK(WITH(c.vin_uv_time_ms = 9) == CFG_ERR_VIN_TIME);
    CHECK(WITH(c.vin_uv_time_ms = 60001) == CFG_ERR_VIN_TIME);
    CHECK(WITH(c.vin_ov_time_ms = 9) == CFG_ERR_VIN_TIME);
    CHECK(WITH(c.vin_ov_time_ms = 60001) == CFG_ERR_VIN_TIME);
}

static void current(void)
{
    CHECK(WITH(c.i_warn_ma = 100) == CFG_OK);
    CHECK(WITH(c.i_warn_ma = 99) == CFG_ERR_I_RANGE);
    CHECK(WITH(c.i_warn_ma = 950) == CFG_OK);
    CHECK(WITH(c.i_warn_ma = 951) == CFG_ERR_I_RANGE);            /* PR-PERF-02 */
    CHECK(WITH(c.i_trip_ma = 1950) == CFG_OK);
    CHECK(WITH(c.i_trip_ma = 1951) == CFG_ERR_I_RANGE);           /* PR-PERF-03 */
    CHECK(WITH(c.i_trip_ma = 1050) == CFG_OK);                    /* i_warn 950 */
    CHECK(WITH(c.i_trip_ma = 1049) == CFG_ERR_I_ORDER);

    /* time + 10 ms latency <= 1 s (PR-PERF-03, PR-PERF-11) */
    CHECK(WITH(c.i_time_ms = 10) == CFG_OK);
    CHECK(WITH(c.i_time_ms = 9) == CFG_ERR_I_TIME);
    CHECK(WITH(c.i_time_ms = 990) == CFG_OK);
    CHECK(WITH(c.i_time_ms = 991) == CFG_ERR_I_TIME);
    CHECK(WITH(c.i_time_ms = UINT32_MAX) == CFG_ERR_I_TIME);      /* no wrap-around */
}

static void vdrop(void)
{
    CHECK(WITH(c.vdrop_warn_mv = 299) == CFG_ERR_VDROP_RANGE);    /* 300 = default */
    CHECK(WITH(c.vdrop_trip_mv = 1000) == CFG_OK);
    CHECK(WITH(c.vdrop_trip_mv = 1001) == CFG_ERR_VDROP_RANGE);
    CHECK(WITH(c.vdrop_trip_mv = 499) == CFG_ERR_VDROP_ORDER);    /* 500 = default */
}

int main(void)
{
    profiles_are_valid();
    vin();
    current();
    vdrop();
    return failures;
}
