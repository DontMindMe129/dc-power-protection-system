#include "config.h"

#include <stddef.h>

static bool time_ok(uint32_t t)
{
    return t >= CFG_TIME_MIN_MS && t <= CFG_TIME_MAX_MS;
}

cfg_result_t config_validate(const protection_config_t *c)
{
    if (c == NULL) {
        return CFG_ERR_VIN_RANGE;
    }

    /* V_in thresholds */
    const int32_t v[4] = { c->vin_uv_trip_mv, c->vin_uv_warn_mv,
                           c->vin_ov_warn_mv, c->vin_ov_trip_mv };
    for (size_t i = 0; i < 4; i++) {
        if (v[i] < CFG_VIN_MIN_MV || v[i] > CFG_VIN_MAX_MV) {
            return CFG_ERR_VIN_RANGE;
        }
    }
    for (size_t i = 0; i < 3; i++) {
        if (v[i] + CFG_VIN_GAP_MV > v[i + 1]) {
            return CFG_ERR_VIN_ORDER;
        }
    }
    if (!time_ok(c->vin_uv_time_ms) || !time_ok(c->vin_ov_time_ms)) {
        return CFG_ERR_VIN_TIME;
    }

    /*
     * I_load. The warning level must not exceed the continuous limit, or a
     * current between 1 A and i_warn could flow forever (PR-PERF-02). The trip
     * level must not exceed the short-term limit (PR-PERF-03).
     */
    if (c->i_warn_ma < CFG_I_WARN_MIN_MA || c->i_warn_ma > CFG_I_CONT_MAX_MA ||
        c->i_trip_ma > CFG_I_SHORT_MAX_MA) {
        return CFG_ERR_I_RANGE;
    }
    if (c->i_warn_ma + CFG_I_GAP_MA > c->i_trip_ma) {
        return CFG_ERR_I_ORDER;
    }
    /*
     * The time above i_warn plus the software trip latency must stay within
     * the 1 s short-term limit, not 1 s *plus* the latency (Design Spec 6.3).
     */
    if (c->i_time_ms < CFG_TIME_MIN_MS ||
        c->i_time_ms + CFG_TRIP_LATENCY_MS > CFG_I_SHORT_TIME_MS) {
        return CFG_ERR_I_TIME;
    }

    /* V_drop */
    if (c->vdrop_warn_mv < CFG_VDROP_WARN_MIN_MV || c->vdrop_trip_mv > CFG_VDROP_MAX_MV) {
        return CFG_ERR_VDROP_RANGE;
    }
    if (c->vdrop_warn_mv + CFG_VDROP_GAP_MV > c->vdrop_trip_mv) {
        return CFG_ERR_VDROP_ORDER;
    }

    return CFG_OK;
}

/*
 * Profile presets (Concept: RESISTIVE, ELECTRONIC, FAN). Same evaluation
 * rules for all; only the numbers differ. Values are starting points to be
 * tuned during load testing (SW Spec 11).
 */
void config_load_profile(protection_config_t *c, profile_t profile)
{
    /* V_in limits are about the source, identical for every profile. */
    c->vin_uv_trip_mv = 4600;
    c->vin_uv_warn_mv = 4800;
    c->vin_ov_warn_mv = 15200;
    c->vin_ov_trip_mv = 15600;
    c->vin_uv_time_ms = 500;
    c->vin_ov_time_ms = 200;

    switch (profile) {
    case PROFILE_ELECTRONIC:
        /* input capacitors: short inrush up to 2 A */
        c->i_warn_ma     = 950;
        c->i_trip_ma     = 1950;
        c->i_time_ms     = 200;
        c->vdrop_warn_mv = 400;
        c->vdrop_trip_mv = 700;
        break;
    case PROFILE_FAN:
        /* motor start: high current for up to ~1 s */
        c->i_warn_ma     = 950;
        c->i_trip_ma     = 1950;
        c->i_time_ms     = 900;
        c->vdrop_warn_mv = 400;
        c->vdrop_trip_mv = 700;
        break;
    case PROFILE_RESISTIVE:
    default:
        /* no inrush expected */
        c->i_warn_ma     = 950;
        c->i_trip_ma     = 1500;
        c->i_time_ms     = 100;
        c->vdrop_warn_mv = 300;
        c->vdrop_trip_mv = 500;
        profile = PROFILE_RESISTIVE;
        break;
    }
    c->profile = profile;
}

void config_default(protection_config_t *c)
{
    config_load_profile(c, PROFILE_RESISTIVE);
}

const char *profile_name(profile_t profile)
{
    switch (profile) {
    case PROFILE_RESISTIVE:  return "RESISTIVE";
    case PROFILE_ELECTRONIC: return "ELECTRONIC";
    case PROFILE_FAN:        return "FAN";
    case PROFILE_CUSTOM:     return "CUSTOM";
    default:                 return "?";
    }
}

const char *config_result_text(cfg_result_t r)
{
    switch (r) {
    case CFG_OK:              return "CONFIG APPLIED";
    case CFG_ERR_VIN_RANGE:   return "REJECT: VIN RANGE";
    case CFG_ERR_VIN_ORDER:   return "REJECT: VIN ORDER";
    case CFG_ERR_VIN_TIME:    return "REJECT: VIN TIME";
    case CFG_ERR_I_RANGE:     return "REJECT: I RANGE";
    case CFG_ERR_I_ORDER:     return "REJECT: I ORDER";
    case CFG_ERR_I_TIME:      return "REJECT: I TIME>1S";
    case CFG_ERR_VDROP_RANGE: return "REJECT: VDROP RANGE";
    case CFG_ERR_VDROP_ORDER: return "REJECT: VDROP ORDER";
    case CFG_ERR_STATE:       return "REJECT: TURN OFF 1ST";
    }
    return "?";
}
