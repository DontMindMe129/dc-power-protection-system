#include "state_machine.h"

static void set_result(sm_t *sm, sm_result_t r)
{
    sm->last_result = r;
    sm->result_seq++;
}

static void go(sm_t *sm, sys_state_t st, sm_phase_t ph)
{
    sm->state = st;
    sm->phase = ph;
    sm->phase_ms = 0;
}

static void enter_fault(sm_t *sm, uint32_t causes)
{
    sm->faults |= causes;
    go(sm, ST_FAULT, PH_NONE);
}

/*
 * Keep HW_OCP across power loss. Only while the latch really holds: a noise
 * edge on PB12 is a FAULT now, but must not survive a power cycle.
 */
static bool need_ocp_record(const sm_in_t *in)
{
    return in->ocp_latched && !in->ocp_record;
}

/* Fault conditions that are observable in any operating state. */
static uint32_t operating_faults(const sm_in_t *in)
{
    uint32_t f = in->trip;
    if (in->ocp_event || in->ocp_latched) {
        f |= FAULT_HW_OCP;
    }
    if (in->power_event || !in->power_good) {
        f |= FAULT_POWER;
    }
    if (in->clock_event) {
        f |= FAULT_CLOCK;
    }
    return f;
}

/* Startup Checks 2-4 (SW Spec 6.2), after data/POWER_GOOD and the HW_OCP table. */
static void startup_checks(sm_t *sm, const sm_in_t *in)
{
    if (!in->config_valid) {
        enter_fault(sm, FAULT_CONFIG);
    } else if (in->trip != 0u) {
        enter_fault(sm, in->trip);
    } else {
        go(sm, ST_READY, PH_NONE);
    }
}

static void step_init(sm_t *sm, const sm_in_t *in, sm_out_t *out)
{
    sm->phase_ms += in->dt_ms;

    /* not ready yet: say why instead of dropping the command (FR-02) */
    if (in->cmd_on) {
        set_result(sm, RES_ON_REJECTED_STATE);
    }
    if (in->cmd_recover) {
        set_result(sm, RES_RECOVER_REJECTED_STATE);
    }

    if (in->clock_event) {
        enter_fault(sm, FAULT_CLOCK);
        return;
    }
    if (in->ocp_event) {
        /* over-current during startup; the ISR wrote the record if the latch holds */
        enter_fault(sm, FAULT_HW_OCP);
        return;
    }

    switch (sm->phase) {
    case PH_INIT_WAIT:
    default:
        if (in->power_event) {
            sm->phase_ms = 0;   /* supply still settling: restart the wait */
        }
        /*
         * V_in between the POWER_GOOD level (~4.2 V) and the configured UV trip
         * is "supply still rising", not a fault yet (SW Spec 6.2 check 3).
         */
        if (!in->data_valid || !in->power_good || !in->vin_allows_on) {
            if (sm->phase_ms >= SM_INIT_TIMEOUT_MS) {
                uint32_t f = FAULT_INIT_TIMEOUT;
                f |= in->power_good ? 0u : FAULT_POWER;
                f |= in->data_valid ? 0u : FAULT_DATA;
                f |= in->trip & (FAULT_VIN_UV_LEVEL | FAULT_VIN_OV_LEVEL);
                enter_fault(sm, f);
            }
            return;
        }
        /* HW_OCP table, SW Spec 6.2 (POR flag deliberately not used) */
        if (in->ocp_record) {
            enter_fault(sm, FAULT_HW_OCP);          /* record valid or corrupt */
        } else if (in->ocp_latched) {
            go(sm, ST_INITIALIZING, PH_INIT_CLEAR); /* latch state invalid at power-up */
            out->clear_request = true;
        } else {
            startup_checks(sm, in);
        }
        return;

    case PH_INIT_CLEAR:
        out->clear_request = true;
        if (sm->phase_ms >= SM_CLEAR_PULSE_MS) {
            out->clear_request = false;
            go(sm, ST_INITIALIZING, PH_INIT_VERIFY);
        }
        return;

    case PH_INIT_VERIFY:
        if (sm->phase_ms < SM_CLEAR_SETTLE_MS) {
            return;
        }
        if (in->ocp_latched) {
            out->write_ocp_record = true;           /* it is a present fault */
            enter_fault(sm, FAULT_HW_OCP);
        } else {
            startup_checks(sm, in);
        }
        return;
    }
}

/*
 * Recovery Checks (SW Spec 6.3): the first check that fails, as the reason
 * shown to the user (FR-11). Power first: without it data and V_in are moot.
 */
static sm_result_t recover_blocked(const sm_in_t *in)
{
    if (!in->power_good || in->power_event)
        return RES_RECOVER_FAIL_POWER;
    if (!in->data_valid)
        return RES_RECOVER_FAIL_DATA;
    if (!in->config_valid)
        return RES_RECOVER_FAIL_CONFIG;
    if (!in->vin_allows_on)
        return RES_RECOVER_FAIL_VIN;
    if (in->trip != 0u || in->ocp_event)
        return RES_RECOVER_FAIL_ACTIVE;
    return RES_NONE;
}

static void step_fault(sm_t *sm, const sm_in_t *in, sm_out_t *out)
{
    /* new causes keep being recorded while in FAULT */
    sm->faults |= operating_faults(in);

    out->write_ocp_record = need_ocp_record(in);

    if (in->cmd_on) {
        set_result(sm, RES_ON_REJECTED_STATE);
    }
    if (!in->cmd_recover) {
        return;
    }

    /* Recovery Checks, SW Spec 6.3 / Design Spec 6.5 */
    if (sm->faults & FAULT_CLOCK) {
        set_result(sm, RES_RECOVER_FAIL_CLOCK);
        return;
    }
    const sm_result_t blocked = recover_blocked(in);
    if (blocked != RES_NONE) {
        set_result(sm, blocked);
        return;
    }
    if ((sm->faults & FAULT_HW_OCP) || in->ocp_latched || in->ocp_record) {
        go(sm, ST_RECOVERING, PH_REC_CLEAR);
        out->clear_request = true;
        return;
    }
    sm->faults = 0;
    go(sm, ST_READY, PH_NONE);
    set_result(sm, RES_RECOVER_OK);
}

static void step_recovering(sm_t *sm, const sm_in_t *in, sm_out_t *out)
{
    sm->phase_ms += in->dt_ms;

    /* a new fault during recovery stops it (the latch itself is expected set) */
    uint32_t f = in->trip;
    f |= (in->power_event || !in->power_good) ? FAULT_POWER : 0u;
    f |= in->clock_event ? FAULT_CLOCK : 0u;
    if (f != 0u) {
        enter_fault(sm, f);
        set_result(sm, (f & FAULT_POWER) ? RES_RECOVER_FAIL_POWER
                     : (f & FAULT_CLOCK) ? RES_RECOVER_FAIL_CLOCK
                                         : RES_RECOVER_FAIL_ACTIVE);
        return;
    }
    if (in->cmd_on) {
        set_result(sm, RES_ON_REJECTED_STATE);
    }

    if (sm->phase == PH_REC_CLEAR) {
        out->clear_request = true;
        if (sm->phase_ms >= SM_CLEAR_PULSE_MS) {
            out->clear_request = false;
            go(sm, ST_RECOVERING, PH_REC_VERIFY);
        }
        return;
    }

    /* PH_REC_VERIFY */
    if (sm->phase_ms < SM_CLEAR_SETTLE_MS) {
        return;
    }
    if (in->ocp_latched) {
        enter_fault(sm, FAULT_HW_OCP);   /* fault still present: clear refused */
        set_result(sm, RES_RECOVER_FAIL_CLEAR);
        return;
    }
    out->clear_ocp_record = true;
    sm->faults = 0;
    go(sm, ST_READY, PH_NONE);
    set_result(sm, RES_RECOVER_OK);
}

void sm_init(sm_t *sm)
{
    *sm = (sm_t){0};
    go(sm, ST_INITIALIZING, PH_INIT_WAIT);
}

sm_out_t sm_step(sm_t *sm, const sm_in_t *in)
{
    sm_out_t out = {0};
    sm->warn = in->warn;

    switch (sm->state) {
    case ST_INITIALIZING:
        step_init(sm, in, &out);
        break;

    case ST_READY: {
        const uint32_t f = operating_faults(in);
        if (f != 0u) {
            enter_fault(sm, f);
            out.write_ocp_record = need_ocp_record(in);
            if (in->cmd_on) {
                set_result(sm, RES_ON_REJECTED_STATE);
            }
            break;
        }
        if (in->cmd_recover) {
            set_result(sm, RES_RECOVER_REJECTED_STATE);
        }
        if (in->cmd_off) {
            if (in->cmd_on) {
                set_result(sm, RES_OFF_OK);   /* OFF wins, the ON is dropped */
            }
            break;
        }
        if (in->cmd_on) {
            if (!in->data_valid) {
                set_result(sm, RES_ON_REJECTED_DATA);
            } else if (!in->vin_allows_on) {
                set_result(sm, RES_ON_REJECTED_VIN);
            } else {
                go(sm, (in->warn != 0u) ? ST_WARNING : ST_RUNNING, PH_NONE);
                out.enable = true;
                out.turn_on = true;
                set_result(sm, RES_ON_OK);
            }
        }
        break;
    }

    case ST_RUNNING:
    case ST_WARNING: {
        const uint32_t f = operating_faults(in);
        if (f != 0u) {
            enter_fault(sm, f);
            out.write_ocp_record = need_ocp_record(in);
            break;
        }
        if (in->cmd_off) {
            go(sm, ST_READY, PH_NONE);
            set_result(sm, RES_OFF_OK);
            break;
        }
        if (in->cmd_recover) {
            set_result(sm, RES_RECOVER_REJECTED_STATE);
        }
        sm->state = (in->warn != 0u) ? ST_WARNING : ST_RUNNING;
        out.enable = true;
        break;
    }

    case ST_FAULT:
        step_fault(sm, in, &out);
        break;

    case ST_RECOVERING:
        step_recovering(sm, in, &out);
        break;
    }

    /* Safety net: the output may only be requested in RUNNING / WARNING. */
    if (!sm_output_on(sm)) {
        out.enable = false;
        out.turn_on = false;
    }
    return out;
}
