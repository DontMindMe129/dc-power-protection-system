/*
 * core_task: the 1 ms protection loop, highest application priority.
 *
 * Woken by every ADC scan (adc_sampler), it runs
 *   measure -> filter -> monitor -> state machine -> outputs
 * and is the only place that turns the output ON. Other tasks talk to it
 * through core_send_cmd() and read its results with core_get_status().
 */
#ifndef CORE_TASK_H
#define CORE_TASK_H

#include <stdbool.h>
#include <stdint.h>

#include "codes.h"
#include "config.h"
#include "measure.h"

typedef enum {
    CORE_CMD_ON,
    CORE_CMD_OFF,
    CORE_CMD_RECOVER,
} core_cmd_t;

/* Published once per cycle for the UI, display and log. */
typedef struct {
    measurement_t meas;        /* filtered; meas.valid = data usable */
    sys_state_t   state;
    uint32_t      faults;      /* FAULT_* held */
    uint32_t      warn;        /* WARN_* current */
    sm_result_t   last_result;
    uint32_t      result_seq;
    bool          output_on;   /* MCU_ENABLE commanded HIGH */
    bool          ocp_latched;
    bool          power_good;
    cfg_result_t  cfg_result;  /* answer to the last core_apply_config() */
    uint32_t      cfg_seq;     /* incremented on every answer */
} core_status_t;

/* Creates the task and starts the ADC. Call from app_start(). */
void core_start(void);

/* Non-blocking; false if the queue is full (command dropped). */
bool core_send_cmd(core_cmd_t cmd);

void core_get_status(core_status_t *out);

/* Ask the core to apply cfg (copied). Non-blocking; false if the previous
 * request is still pending. The answer arrives in core_status_t.cfg_result. */
bool core_apply_config(const protection_config_t *cfg);

/* The configuration in use. */
void core_get_config(protection_config_t *out);

#endif /* CORE_TASK_H */
