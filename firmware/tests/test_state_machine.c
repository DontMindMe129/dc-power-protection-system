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

int main(void)
{
    slow_ramp_reaches_ready();
    low_vin_times_out();
    recover_reports_reason();
    return failures;
}
