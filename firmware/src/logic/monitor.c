#include "monitor.h"

#include "codes.h"

static uint32_t sat_add(uint32_t a, uint32_t b)
{
    return (a > UINT32_MAX - b) ? UINT32_MAX : a + b;
}

/* Count consecutive evaluations of a trip condition. */
static bool confirmed(uint8_t *cnt, bool cond)
{
    if (cond) {
        if (*cnt < UINT8_MAX) {
            (*cnt)++;
        }
    } else {
        *cnt = 0;
    }
    return *cnt >= MON_TRIP_CONFIRM;
}

/* Time passes in a band without a new value to judge it. */
static void band_hold(band_t *b, uint32_t dt_ms)
{
    if (b->active) {
        b->elapsed_ms = sat_add(b->elapsed_ms, dt_ms);
    }
}

/*
 * Warning band with hysteresis. The allowed-time counter runs only while the
 * output is ON and the value stays in the band continuously; leaving the band
 * resets it (PR 5.1 "theo tung khoang lien tuc").
 */
static void band_update(band_t *b, bool enter, bool stay, bool output_on, uint32_t dt_ms)
{
    b->active = b->active ? stay : enter;
    if (b->active && output_on) {
        b->elapsed_ms = sat_add(b->elapsed_ms, dt_ms);
    } else {
        b->elapsed_ms = 0;
    }
}

void monitor_reset(monitor_t *m)
{
    *m = (monitor_t){0};
}

monitor_result_t monitor_step(monitor_t *m, const protection_config_t *c,
                              const measurement_t *x, bool output_on, uint32_t dt_ms)
{
    monitor_result_t r = { 0u, 0u };

    m->on_ms = output_on ? sat_add(m->on_ms, dt_ms) : 0u;

    /*
     * Invalid data: while ON this is a fault (SW Spec 3, confirmed by the
     * team); while OFF it only blocks ON, which the state machine handles.
     * Never keep evaluating on stale values.
     */
    if (!x->valid) {
        if (confirmed(&m->cnt_data, output_on)) {
            r.trip |= FAULT_DATA;
        } else if (output_on) {
            /* One lost evaluation: keep the warnings and let the timers run.
             * Clearing them would let a noise sample extend the time above 1 A. */
            band_hold(&m->uv, dt_ms);
            band_hold(&m->ov, dt_ms);
            band_hold(&m->ih, dt_ms);
            r.warn = m->warn;
            return r;
        }
        m->uv = m->ov = m->ih = (band_t){0};
        m->vdrop_warn = false;
        m->warn = 0;
        m->cnt_uv = m->cnt_ov = m->cnt_i = m->cnt_vdrop = 0;
        return r;
    }
    m->cnt_data = 0;

    /* ---- V_in under-voltage ---- */
    if (confirmed(&m->cnt_uv, x->vin_mv <= c->vin_uv_trip_mv)) {
        r.trip |= FAULT_VIN_UV_LEVEL;
    }
    band_update(&m->uv,
                x->vin_mv <= c->vin_uv_warn_mv,
                x->vin_mv <= c->vin_uv_warn_mv + MON_HYST_VIN_MV,
                output_on, dt_ms);
    if (m->uv.active) {
        r.warn |= WARN_VIN_LOW;
        if (output_on && m->uv.elapsed_ms >= c->vin_uv_time_ms) {
            r.trip |= FAULT_VIN_UV_TIME;
        }
    }

    /* ---- V_in over-voltage ---- */
    if (confirmed(&m->cnt_ov, x->vin_mv >= c->vin_ov_trip_mv)) {
        r.trip |= FAULT_VIN_OV_LEVEL;
    }
    band_update(&m->ov,
                x->vin_mv >= c->vin_ov_warn_mv,
                x->vin_mv >= c->vin_ov_warn_mv - MON_HYST_VIN_MV,
                output_on, dt_ms);
    if (m->ov.active) {
        r.warn |= WARN_VIN_HIGH;
        if (output_on && m->ov.elapsed_ms >= c->vin_ov_time_ms) {
            r.trip |= FAULT_VIN_OV_TIME;
        }
    }

    /* ---- I_load ---- */
    if (confirmed(&m->cnt_i, x->iload_ma > c->i_trip_ma)) {
        r.trip |= FAULT_I_LEVEL;
    }
    band_update(&m->ih,
                x->iload_ma > c->i_warn_ma,
                x->iload_ma > c->i_warn_ma - MON_HYST_I_MA,
                output_on, dt_ms);
    if (m->ih.active) {
        r.warn |= WARN_I_HIGH;
        if (output_on && m->ih.elapsed_ms >= c->i_time_ms) {
            r.trip |= FAULT_I_TIME;
        }
    }

    /* ---- V_drop: only while ON (FR-07), after the turn-on blanking ---- */
    if (output_on && m->on_ms >= MON_VDROP_BLANK_MS) {
        const int32_t vdrop = x->vin_mv - x->vload_mv;
        if (confirmed(&m->cnt_vdrop, vdrop >= c->vdrop_trip_mv)) {
            r.trip |= FAULT_VDROP;
        }
        m->vdrop_warn = m->vdrop_warn ? (vdrop >= c->vdrop_warn_mv - MON_HYST_VDROP_MV)
                                      : (vdrop >= c->vdrop_warn_mv);
        if (m->vdrop_warn) {
            r.warn |= WARN_VDROP;
        }
    } else {
        m->vdrop_warn = false;
        m->cnt_vdrop = 0;
    }

    m->warn = r.warn;
    return r;
}

bool monitor_vin_allows_on(const protection_config_t *c, int32_t vin_mv)
{
    return vin_mv > c->vin_uv_trip_mv && vin_mv < c->vin_ov_trip_mv;
}
