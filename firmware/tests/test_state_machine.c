#include "check.h"
#include "state_machine.h"

/* Healthy inputs for one 1 ms step. */
static sm_in_t healthy(void)
{
    sm_in_t in = {0};
    in.dt_ms = 1;
    in.data_valid = true;
    in.power_good = true;
    in.config_valid = true;
    in.vin_allows_on = true;
    return in;
}

/* Slow supply ramp: V_in below the UV trip for 500 ms is not a fault. */
static void slow_ramp_reaches_ready(void)
{
    sm_t sm;
    sm_init(&sm);
    for (int t = 0; t < 500; t++) {
        sm_in_t in = healthy();
        in.vin_allows_on = false;
        in.trip = (t > 1) ? FAULT_VIN_UV_LEVEL : 0;
        sm_step(&sm, &in);
        CHECK(sm.state == ST_INITIALIZING);
    }
    sm_in_t in = healthy();
    sm_step(&sm, &in);
    CHECK(sm.state == ST_READY);
}

/* V_in never comes up: FAULT after SM_INIT_TIMEOUT_MS, with the cause. */
static void low_vin_times_out(void)
{
    sm_t sm;
    sm_init(&sm);
    for (unsigned t = 0; t <= SM_INIT_TIMEOUT_MS; t++) {
        sm_in_t in = healthy();
        in.vin_allows_on = false;
        in.trip = FAULT_VIN_UV_LEVEL;
        sm_step(&sm, &in);
    }
    CHECK(sm.state == ST_FAULT);
    CHECK(sm.faults == (FAULT_INIT_TIMEOUT | FAULT_VIN_UV_LEVEL));
}

/* FR-11: a refused recovery names the first failing check, stays FAULT/OFF. */
static void recover_reports_reason(void)
{
    sm_t sm;
    sm_init(&sm);
    sm_in_t in = healthy();
    sm_step(&sm, &in);                 /* -> READY */
    in.trip = FAULT_I_LEVEL;
    sm_step(&sm, &in);                 /* -> FAULT */
    CHECK(sm.state == ST_FAULT);

    struct { sm_in_t in; sm_result_t want; } cases[5];
    for (int i = 0; i < 5; i++) {
        cases[i].in = healthy();
        cases[i].in.cmd_recover = true;
    }
    cases[0].in.power_good = false;            cases[0].want = RES_RECOVER_FAIL_POWER;
    cases[1].in.data_valid = false;            cases[1].want = RES_RECOVER_FAIL_DATA;
    cases[2].in.config_valid = false;          cases[2].want = RES_RECOVER_FAIL_CONFIG;
    cases[3].in.vin_allows_on = false;         cases[3].want = RES_RECOVER_FAIL_VIN;
    cases[4].in.trip = FAULT_I_LEVEL;          cases[4].want = RES_RECOVER_FAIL_ACTIVE;

    for (int i = 0; i < 5; i++) {
        const sm_out_t out = sm_step(&sm, &cases[i].in);
        CHECK(sm.last_result == cases[i].want);
        CHECK(sm.state == ST_FAULT);
        CHECK(!out.enable);
    }

    in = healthy();
    in.cmd_recover = true;
    sm_step(&sm, &in);
    CHECK(sm.state == ST_READY);
    CHECK(sm.last_result == RES_RECOVER_OK);
}

/* ---- helpers for the scenarios below ---- */

/* Fresh state machine taken to READY with healthy inputs. */
static void to_ready(sm_t *sm)
{
    sm_init(sm);
    sm_in_t in = healthy();
    sm_step(sm, &in);
    CHECK(sm->state == ST_READY);
}

/* READY -> RUNNING with one ON command. */
static void to_running(sm_t *sm)
{
    to_ready(sm);
    sm_in_t in = healthy();
    in.cmd_on = true;
    sm_step(sm, &in);
    CHECK(sm->state == ST_RUNNING);
}

/* READY -> FAULT on a held hardware over-current; Flash record now written. */
static void to_hw_ocp_fault(sm_t *sm)
{
    to_ready(sm);
    sm_in_t in = healthy();
    in.ocp_event = true;
    in.ocp_latched = true;
    const sm_out_t out = sm_step(sm, &in);
    CHECK(sm->state == ST_FAULT);
    CHECK(sm->faults == FAULT_HW_OCP);
    CHECK(out.write_ocp_record);
    CHECK(!out.enable);
}

/* SW Spec 6.4: OFF and ON in the same cycle, OFF wins and the ON is dropped. */
static void off_beats_on_same_cycle(void)
{
    sm_t sm;
    to_ready(&sm);
    sm_in_t in = healthy();
    in.cmd_on = true;
    in.cmd_off = true;
    sm_out_t out = sm_step(&sm, &in);
    CHECK(sm.state == ST_READY);
    CHECK(sm.last_result == RES_OFF_OK);
    CHECK(!out.enable && !out.turn_on);

    in = healthy();                      /* next cycle: the ON was not stored */
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_READY);
    CHECK(!out.enable);

    /* same rule while RUNNING: OFF is executed, the ON ignored */
    to_running(&sm);
    in = healthy();
    in.cmd_on = true;
    in.cmd_off = true;
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_READY);
    CHECK(sm.last_result == RES_OFF_OK);
    CHECK(!out.enable);
    in = healthy();
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_READY);
    CHECK(!out.enable);
}

/* SW Spec 6.1: an ON outside READY is rejected and never stored for later. */
static void on_outside_ready_not_stored(void)
{
    sm_t sm;
    sm_in_t in;
    sm_out_t out;

    /* during INITIALIZING: rejected with a reason (FR-02), and reaching
     * READY later must not turn the output on */
    sm_init(&sm);
    in = healthy();
    in.vin_allows_on = false;
    in.cmd_on = true;
    const uint32_t seq = sm.result_seq;
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_INITIALIZING);
    CHECK(sm.last_result == RES_ON_REJECTED_STATE);
    CHECK(sm.result_seq == seq + 1u);
    CHECK(!out.enable);
    in = healthy();
    in.vin_allows_on = false;
    in.cmd_recover = true;
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_INITIALIZING);
    CHECK(sm.last_result == RES_RECOVER_REJECTED_STATE);
    CHECK(!out.enable);
    in = healthy();
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_READY);
    CHECK(!out.enable && !out.turn_on);

    /* during FAULT: rejected with a reason; recovery does not create an ON */
    to_ready(&sm);
    in = healthy();
    in.trip = FAULT_I_LEVEL;
    sm_step(&sm, &in);
    in = healthy();
    in.cmd_on = true;
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_FAULT);
    CHECK(sm.last_result == RES_ON_REJECTED_STATE);
    CHECK(!out.enable);
    in = healthy();
    in.cmd_recover = true;
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_READY);
    CHECK(!out.enable);
    in = healthy();
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_READY);
    CHECK(!out.enable);

    /* during RECOVERING: rejected, and READY afterwards stays OFF */
    to_hw_ocp_fault(&sm);
    in = healthy();
    in.ocp_latched = true;
    in.ocp_record = true;
    in.cmd_recover = true;
    sm_step(&sm, &in);
    CHECK(sm.state == ST_RECOVERING);
    in = healthy();
    in.ocp_record = true;
    in.cmd_on = true;
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_RECOVERING);
    CHECK(sm.last_result == RES_ON_REJECTED_STATE);
    CHECK(!out.enable);
    for (int t = 0; t < 10; t++) {
        in = healthy();
        in.ocp_record = true;
        out = sm_step(&sm, &in);
        CHECK(!out.enable && !out.turn_on);
    }
    CHECK(sm.state == ST_READY);
}

/* SW Spec 6.4: a fault in the same cycle as ON keeps the output OFF. */
static void fault_beats_on_same_cycle(void)
{
    sm_t sm;
    to_ready(&sm);
    sm_in_t in = healthy();
    in.cmd_on = true;
    in.trip = FAULT_VIN_OV_LEVEL;
    sm_out_t out = sm_step(&sm, &in);
    CHECK(sm.state == ST_FAULT);
    CHECK(sm.faults == FAULT_VIN_OV_LEVEL);
    CHECK(!out.enable && !out.turn_on);
    CHECK(sm.last_result == RES_ON_REJECTED_STATE);

    /* hardware over-current edge with ON: FAULT, record written, output off */
    to_ready(&sm);
    in = healthy();
    in.cmd_on = true;
    in.ocp_event = true;
    in.ocp_latched = true;
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_FAULT);
    CHECK(sm.faults & FAULT_HW_OCP);
    CHECK(out.write_ocp_record);
    CHECK(!out.enable && !out.turn_on);

    /* POWER_GOOD falling edge with ON */
    to_ready(&sm);
    in = healthy();
    in.cmd_on = true;
    in.power_event = true;
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_FAULT);
    CHECK(sm.faults & FAULT_POWER);
    CHECK(!out.enable && !out.turn_on);
}

/* Noise edge on PB12 with the latch LOW: FAULT now, but no Flash record, or
 * it would come back after every power cycle. */
static void ocp_noise_edge_leaves_no_record(void)
{
    sm_t sm;
    for (int on = 0; on <= 1; on++) {
        if (on) to_running(&sm); else to_ready(&sm);
        sm_in_t in = healthy();
        in.ocp_event = true;
        sm_out_t out = sm_step(&sm, &in);
        CHECK(sm.state == ST_FAULT);
        CHECK(sm.faults == FAULT_HW_OCP);
        CHECK(!out.enable);
        CHECK(!out.write_ocp_record);

        in = healthy();
        out = sm_step(&sm, &in);             /* still none while FAULT is held */
        CHECK(sm.state == ST_FAULT);
        CHECK(!out.write_ocp_record);

        in.ocp_latched = true;               /* the latch does trip later */
        out = sm_step(&sm, &in);
        CHECK(out.write_ocp_record);
    }
}

/* SW Spec 6.2 table, rows "record present" and "record corrupt". The Flash
 * layer reports a corrupt record as ocp_record = true, so both are this input. */
static void startup_ocp_record_faults(void)
{
    for (int latched = 0; latched <= 1; latched++) {
        sm_t sm;
        sm_init(&sm);
        sm_in_t in = healthy();
        in.ocp_record = true;
        in.ocp_latched = latched;
        const sm_out_t out = sm_step(&sm, &in);
        CHECK(sm.state == ST_FAULT);
        CHECK(sm.faults == FAULT_HW_OCP);
        CHECK(!out.clear_request);       /* no automatic clear with a record */
        CHECK(!out.write_ocp_record);    /* already stored */
        CHECK(!out.enable);
    }
}

/*
 * Runs the "no record, latch set" startup with the latch read back as
 * latch_after. Checks the CLEAR pulse is HIGH exactly SM_CLEAR_PULSE_MS
 * cycles, then the read-back waits SM_CLEAR_SETTLE_MS, enable never set.
 * Returns the output of the read-back cycle.
 */
static sm_out_t startup_clear_once(sm_t *sm, bool latch_after)
{
    sm_init(sm);
    sm_in_t in = healthy();
    in.ocp_latched = true;
    sm_out_t out = sm_step(sm, &in);           /* table lookup: start the pulse */
    CHECK(sm->state == ST_INITIALIZING);
    CHECK(out.clear_request);
    CHECK(!out.enable);

    unsigned high = 1, settle = 0;
    for (int t = 0; t < 20 && sm->state == ST_INITIALIZING; t++) {
        in = healthy();
        in.ocp_latched = (high < SM_CLEAR_PULSE_MS) ? true : latch_after;
        out = sm_step(sm, &in);
        CHECK(!out.enable);
        CHECK(!out.write_ocp_record || sm->state == ST_FAULT);
        if (out.clear_request) {
            CHECK(settle == 0);                /* exactly one pulse */
            high++;
        } else if (sm->state == ST_INITIALIZING) {
            settle++;
        }
    }
    CHECK(high == SM_CLEAR_PULSE_MS);
    /* LOW for SM_CLEAR_SETTLE_MS cycles, read back on the next one, i.e.
     * SM_CLEAR_SETTLE_MS ms after the falling edge of CLEAR */
    CHECK(settle == SM_CLEAR_SETTLE_MS);
    return out;
}

/* SW Spec 6.2 table, rows "no record". */
static void startup_ocp_no_record(void)
{
    sm_t sm;

    /* latch set, clears with the pulse: continue Startup Checks -> READY */
    sm_out_t out = startup_clear_once(&sm, false);
    CHECK(sm.state == ST_READY);
    CHECK(sm.faults == 0);
    CHECK(!out.write_ocp_record);

    /* latch set and still set after the pulse: present fault, store and FAULT */
    out = startup_clear_once(&sm, true);
    CHECK(sm.state == ST_FAULT);
    CHECK(sm.faults == FAULT_HW_OCP);
    CHECK(out.write_ocp_record);
    CHECK(!out.clear_request);

    /* stays FAULT: no second clear attempt on its own */
    for (int t = 0; t < 10; t++) {
        sm_in_t in = healthy();
        in.ocp_latched = true;
        in.ocp_record = true;
        out = sm_step(&sm, &in);
        CHECK(sm.state == ST_FAULT);
        CHECK(!out.clear_request);
    }

    /* latch not set: Startup Checks directly, no pulse */
    sm_init(&sm);
    sm_in_t in = healthy();
    out = sm_step(&sm, &in);
    CHECK(sm.state == ST_READY);
    CHECK(!out.clear_request && !out.write_ocp_record);
}

/*
 * Starts recovery of a held HW_OCP and runs it with the latch read back as
 * latch_after once the pulse is over. Returns the output of the last cycle.
 */
static sm_out_t recover_hw_ocp(sm_t *sm, bool latch_after)
{
    to_hw_ocp_fault(sm);
    sm_in_t in = healthy();
    in.ocp_latched = true;
    in.ocp_record = true;
    in.cmd_recover = true;
    sm_out_t out = sm_step(sm, &in);
    CHECK(sm->state == ST_RECOVERING);
    CHECK(out.clear_request);
    CHECK(!out.enable);

    unsigned high = 1;
    bool cleared_early = false;
    for (int t = 0; t < 20 && sm->state == ST_RECOVERING; t++) {
        in = healthy();
        in.ocp_record = true;
        in.ocp_latched = (high < SM_CLEAR_PULSE_MS) ? true : latch_after;
        out = sm_step(sm, &in);
        CHECK(!out.enable);
        cleared_early |= out.clear_ocp_record && sm->state == ST_RECOVERING;
        if (out.clear_request) {
            high++;
        }
    }
    CHECK(high == SM_CLEAR_PULSE_MS);
    CHECK(!cleared_early);
    return out;
}

/* SW Spec 6.3 / 7: HW_OCP recovery sequence and its failure. */
static void hw_ocp_recovery(void)
{
    sm_t sm;

    /* latch clears: record marked handled, READY with output OFF */
    sm_out_t out = recover_hw_ocp(&sm, false);
    CHECK(sm.state == ST_READY);
    CHECK(sm.faults == 0);
    CHECK(sm.last_result == RES_RECOVER_OK);
    CHECK(out.clear_ocp_record);
    CHECK(!out.enable && !out.clear_request);

    /* latch stays set: FAULT, reason shown, record kept */
    out = recover_hw_ocp(&sm, true);
    CHECK(sm.state == ST_FAULT);
    CHECK(sm.faults & FAULT_HW_OCP);
    CHECK(sm.last_result == RES_RECOVER_FAIL_CLEAR);
    CHECK(!out.clear_ocp_record);
    CHECK(!out.enable && !out.clear_request);

    /* no automatic retry */
    for (int t = 0; t < 10; t++) {
        sm_in_t in = healthy();
        in.ocp_latched = true;
        in.ocp_record = true;
        out = sm_step(&sm, &in);
        CHECK(sm.state == ST_FAULT);
        CHECK(!out.clear_request);
    }
}

/* SW Spec 6.4: a power event during RECOVERING stops it, FAULT kept. */
static void power_event_aborts_recovery(void)
{
    for (int at = 0; at < 4; at++) {       /* during the pulse and the settle */
        sm_t sm;
        to_hw_ocp_fault(&sm);
        sm_in_t in = healthy();
        in.ocp_latched = true;
        in.ocp_record = true;
        in.cmd_recover = true;
        sm_step(&sm, &in);
        CHECK(sm.state == ST_RECOVERING);

        for (int t = 0; t < at; t++) {
            in = healthy();
            in.ocp_latched = (t == 0);
            in.ocp_record = true;
            sm_step(&sm, &in);
            CHECK(sm.state == ST_RECOVERING);
        }
        in = healthy();
        in.ocp_record = true;
        in.power_event = true;
        in.power_good = false;
        const sm_out_t out = sm_step(&sm, &in);
        CHECK(sm.state == ST_FAULT);
        CHECK(sm.last_result == RES_RECOVER_FAIL_POWER);
        CHECK(sm.faults == (FAULT_HW_OCP | FAULT_POWER));
        CHECK(!out.clear_ocp_record);
        CHECK(!out.clear_request && !out.enable);
    }
}

/* SW Spec 6.2: a POWER_GOOD falling edge while waiting restarts the 2 s timer. */
static void init_timeout_restarts_on_power_event(void)
{
    sm_t sm;
    sm_init(&sm);
    sm_in_t in;
    for (int t = 0; t < 1500; t++) {
        in = healthy();
        in.vin_allows_on = false;
        sm_step(&sm, &in);
    }
    in = healthy();
    in.power_event = true;
    in.power_good = false;
    sm_step(&sm, &in);
    CHECK(sm.state == ST_INITIALIZING);

    for (unsigned t = 1; t < SM_INIT_TIMEOUT_MS; t++) {
        in = healthy();
        in.vin_allows_on = false;
        sm_step(&sm, &in);
        CHECK(sm.state == ST_INITIALIZING);
    }
    in = healthy();
    in.vin_allows_on = false;
    sm_step(&sm, &in);
    CHECK(sm.state == ST_FAULT);
    CHECK(sm.faults & FAULT_INIT_TIMEOUT);
}

/* SW Spec 4.2: config changes only with the output requested OFF. */
static void config_change_only_ready_or_fault(void)
{
    sm_t sm;
    sm_init(&sm);
    CHECK(!sm_config_change_allowed(&sm));          /* INITIALIZING */

    to_ready(&sm);
    CHECK(sm_config_change_allowed(&sm));           /* READY */

    to_running(&sm);
    CHECK(!sm_config_change_allowed(&sm));          /* RUNNING */
    sm_in_t in = healthy();
    in.warn = WARN_I_HIGH;
    sm_step(&sm, &in);
    CHECK(sm.state == ST_WARNING);
    CHECK(!sm_config_change_allowed(&sm));          /* WARNING */

    to_hw_ocp_fault(&sm);
    CHECK(sm_config_change_allowed(&sm));           /* FAULT */
    in = healthy();
    in.ocp_latched = true;
    in.ocp_record = true;
    in.cmd_recover = true;
    sm_step(&sm, &in);
    CHECK(sm.state == ST_RECOVERING);
    CHECK(!sm_config_change_allowed(&sm));          /* RECOVERING */
}

int main(void)
{
    slow_ramp_reaches_ready();
    low_vin_times_out();
    recover_reports_reason();
    off_beats_on_same_cycle();
    on_outside_ready_not_stored();
    fault_beats_on_same_cycle();
    ocp_noise_edge_leaves_no_record();
    startup_ocp_record_faults();
    startup_ocp_no_record();
    hw_ocp_recovery();
    power_event_aborts_recovery();
    init_timeout_restarts_on_power_event();
    config_change_only_ready_or_fault();
    return failures;
}
