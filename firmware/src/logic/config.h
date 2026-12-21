/*
 * Operating configuration (PR section 3, FR-01, SW Spec 4).
 *
 * Units are integers: mV, mA, ms. No floats on the protection path.
 */
#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    PROFILE_RESISTIVE = 0,
    PROFILE_ELECTRONIC,
    PROFILE_FAN,
    PROFILE_CUSTOM,      /* a preset that the user then edited */
    PROFILE_COUNT
} profile_t;

typedef struct {
    /* V_in: trip < warn < warn < trip */
    int32_t  vin_uv_trip_mv;
    int32_t  vin_uv_warn_mv;
    int32_t  vin_ov_warn_mv;
    int32_t  vin_ov_trip_mv;
    uint32_t vin_uv_time_ms;   /* allowed time continuously in the UV warning band */
    uint32_t vin_ov_time_ms;   /* allowed time continuously in the OV warning band */

    /* I_load */
    int32_t  i_warn_ma;
    int32_t  i_trip_ma;
    uint32_t i_time_ms;        /* allowed time continuously above i_warn */

    /* V_drop = V_in - V_load, evaluated only while the output is ON */
    int32_t  vdrop_warn_mv;
    int32_t  vdrop_trip_mv;

    profile_t profile;         /* informational: shown on the OLED/log */
} protection_config_t;

typedef enum {
    CFG_OK = 0,
    CFG_ERR_VIN_RANGE,     /* a V_in threshold outside the device limits       */
    CFG_ERR_VIN_ORDER,     /* not uv_trip < uv_warn < ov_warn < ov_trip (+gap)  */
    CFG_ERR_VIN_TIME,
    CFG_ERR_I_RANGE,       /* violates PR-PERF-02/03 current limits             */
    CFG_ERR_I_ORDER,
    CFG_ERR_I_TIME,        /* time + reaction latency would exceed 1 s above 1 A */
    CFG_ERR_VDROP_RANGE,
    CFG_ERR_VDROP_ORDER,
    CFG_ERR_STATE,         /* apply requested while the output may be ON       */
} cfg_result_t;

/*
 * Device limits used by validation. These are design choices filling the
 * "TBD" of SW Spec 11 (default values and adjustment ranges); each one is
 * traced to the requirement it protects.
 */
#define CFG_VIN_MIN_MV          4500   /* below PR-PERF-01 5 V, room for a UV trip  */
#define CFG_VIN_MAX_MV          15900  /* below HW OVP ~16.0 V minus V_in error, so SW trips first */
#define CFG_VIN_GAP_MV          100    /* > 2x the +-50 mV V_in error (PR-PERF-04)   */
#define CFG_TIME_MIN_MS         10
#define CFG_TIME_MAX_MS         60000
#define CFG_I_WARN_MIN_MA       100    /* > 2x the +-50 mA current error (PR-PERF-06) */
#define CFG_I_CONT_MAX_MA       950    /* PR-PERF-02 1 A minus 50 mA error (SW Spec 4.2) */
#define CFG_I_SHORT_MAX_MA      1950   /* PR-PERF-03 2 A minus 50 mA error (SW Spec 4.2) */
#define CFG_I_SHORT_TIME_MS     1000   /* PR-PERF-03: at most 1 s above 1 A          */
#define CFG_I_GAP_MA            100    /* 2x the +-50 mA current error */
#define CFG_TRIP_LATENCY_MS     10     /* PR-PERF-11 budget, reserved inside the 1 s */
#define CFG_I_TIME_MAX_MS       (CFG_I_SHORT_TIME_MS - CFG_TRIP_LATENCY_MS)
#define CFG_VDROP_WARN_MIN_MV   300    /* normal 0.2 V at 1 A (PR-PERF-12) + 0.1 V error */
#define CFG_VDROP_MAX_MV        1000   /* ~1 W in the power path at 1 A; estimate, check thermal */
#define CFG_VDROP_GAP_MV        200    /* 2x error; with WARN_MIN gives trip >= 0.5 V = normal 0.4 V at 2 A (PR-PERF-13) + error */

/* Validate the whole set before it replaces the active one (FR-01). */
cfg_result_t config_validate(const protection_config_t *cfg);

/* Preset values of a profile. Default after reset = RESISTIVE. */
void config_load_profile(protection_config_t *cfg, profile_t profile);
void config_default(protection_config_t *cfg);

const char *profile_name(profile_t profile);
const char *config_result_text(cfg_result_t r);  /* <= 21 chars */

#endif /* CONFIG_H */
