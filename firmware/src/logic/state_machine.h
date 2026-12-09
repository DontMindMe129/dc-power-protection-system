/*
 * System state machine (Design Spec 6.1-6.5, SW Spec 6-7).
 *
 * Pure function of its inputs: called once per 1 ms cycle by the core task,
 * it returns what the outputs must be. It never touches hardware, so every
 * branch of the state diagram can be tested on the PC.
 *
 * Rules it enforces:
 *   - output ON only in RUNNING / WARNING;
 *   - fault beats warning, ON, OFF and recovery results (SW Spec 6.4);
 *   - OFF beats ON in the same cycle (team decision, SW Spec 6.4);
 *   - commands are edges: an ON outside READY is rejected, never stored;
 *   - recovery never turns the output ON, a new ON is needed afterwards.
 */
#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <stdbool.h>
#include <stdint.h>

#include "codes.h"

/* Timing of the startup / recovery sequences (SW Spec 11 TBD, chosen here). */
#define SM_INIT_TIMEOUT_MS   2000u  /* wait for valid data + POWER_GOOD + V_in in range */
#define SM_CLEAR_PULSE_MS    2u     /* CLEAR_FAULT_REQUEST HIGH time (74HC00 latch needs ns) */
#define SM_CLEAR_SETTLE_MS   2u     /* wait after releasing CLEAR before reading back */

typedef enum {
    PH_NONE = 0,
    PH_INIT_WAIT,      /* waiting for valid data and POWER_GOOD          */
    PH_INIT_CLEAR,     /* latch set without Flash record: one clear pulse */
    PH_INIT_VERIFY,
    PH_REC_CLEAR,      /* recovery of HW_OCP: clear pulse                 */
    PH_REC_VERIFY,
} sm_phase_t;

typedef struct {
    sys_state_t state;
    sm_phase_t  phase;
    uint32_t    phase_ms;
    uint32_t    faults;      /* held fault causes (FAULT_* bits) */
    uint32_t    warn;        /* current warnings (WARN_* bits)   */
    sm_result_t last_result;
    uint32_t    result_seq;  /* incremented on every new result  */
} sm_t;

typedef struct {
    uint32_t dt_ms;

    /* measurement and evaluation */
    bool     data_valid;
    uint32_t warn;           /* from monitor_step */
    uint32_t trip;           /* from monitor_step */
    bool     vin_allows_on;  /* monitor_vin_allows_on() */
    bool     config_valid;   /* active config passes config_validate() */

    /* hardware status */
    bool     ocp_latched;    /* OVERCURRENT_FAULT_STATUS level (PB12) */
    bool     power_good;     /* POWER_GOOD_MCU level (PB14)          */
    bool     ocp_event;      /* PB12 rising edge seen by the ISR     */
    bool     power_event;    /* PB14 falling edge seen by the ISR    */
    bool     clock_event;    /* CSS: HSE failed                      */
    bool     ocp_record;     /* Flash holds an active/corrupt HW_OCP record */

    /* user commands (edges, this cycle only) */
    bool     cmd_on;
    bool     cmd_off;
    bool     cmd_recover;
} sm_in_t;

typedef struct {
    bool enable;             /* MCU_ENABLE level requested        */
    bool turn_on;            /* this cycle is the OFF->ON edge     */
    bool clear_request;      /* CLEAR_FAULT_REQUEST level          */
    bool write_ocp_record;   /* store "HW_OCP held" in Flash       */
    bool clear_ocp_record;   /* mark the Flash record as handled   */
} sm_out_t;

void     sm_init(sm_t *sm);
sm_out_t sm_step(sm_t *sm, const sm_in_t *in);

static inline bool sm_output_on(const sm_t *sm)
{
    return sm->state == ST_RUNNING || sm->state == ST_WARNING;
}

/* Config changes are accepted only with the output requested OFF (SW Spec 4.2). */
static inline bool sm_config_change_allowed(const sm_t *sm)
{
    return sm->state == ST_READY || sm->state == ST_FAULT;
}

#endif /* STATE_MACHINE_H */
