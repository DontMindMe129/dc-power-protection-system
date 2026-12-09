#include "core_task.h"

#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#include "config.h"
#include "monitor.h"
#include "state_machine.h"

#include "adc_sampler.h"
#include "fault_io.h"
#include "fault_log_flash.h"
#include "power_ctrl.h"
#include "uart_log.h"
#include "watchdog.h"

#define CORE_PRIORITY      (configMAX_PRIORITIES - 1)
#define CORE_STACK_WORDS   384u   /* + uart_log_printf (vsnprintf) */
#define CORE_ADC_TIMEOUT   pdMS_TO_TICKS(10)
#define CORE_CMD_QUEUE_LEN 4u

static TaskHandle_t  s_task;
static QueueHandle_t s_cmds;
static core_status_t s_status;   /* guarded by a critical section */

/* Config mailbox: UI writes, core takes (both under a critical section). */
static protection_config_t s_cfg_req;
static bool                s_cfg_pending;

typedef struct {
    measure_cal_t       cal;
    mavg_t              f_vin, f_vload, f_iload;
    protection_config_t cfg;        /* written by core under a critical section */
    bool                cfg_valid;
    cfg_result_t        cfg_result;
    uint32_t            cfg_seq;
    monitor_t           mon;
    sm_t                sm;
} core_t;

static core_t s_core;   /* file scope: core_get_config() reads cfg */

/* ---- per-cycle steps ---- */

/* Raw scan -> filtered measurement. valid only with a full average. */
static void filter(core_t *c, const adc_raw_t *raw, bool fresh, measurement_t *out)
{
    measurement_t m = {0};
    if (fresh)
        measure_convert(&c->cal, raw, &m);

    if (!fresh || !m.valid) {
        /* No usable scan: restart the averages so stale values never mix
         * with new ones. */
        mavg_reset(&c->f_vin);
        mavg_reset(&c->f_vload);
        mavg_reset(&c->f_iload);
        m.valid = false;
    } else {
        m.vin_mv   = mavg_push(&c->f_vin, m.vin_mv);
        m.vload_mv = mavg_push(&c->f_vload, m.vload_mv);
        m.iload_ma = mavg_push(&c->f_iload, m.iload_ma);
        m.valid    = mavg_full(&c->f_vin);
    }
    *out = m;
}

/*
 * A configuration sent by the UI: accepted only with the output OFF
 * (READY/FAULT, SW Spec 4.2) and only if the whole set validates.
 */
static void take_config_request(core_t *c)
{
    protection_config_t req;
    bool have;
    taskENTER_CRITICAL();
    have = s_cfg_pending;
    if (have) {
        req = s_cfg_req;
        s_cfg_pending = false;
    }
    taskEXIT_CRITICAL();
    if (!have)
        return;

    const cfg_result_t r = sm_config_change_allowed(&c->sm) ? config_validate(&req)
                                                             : CFG_ERR_STATE;
    if (r == CFG_OK) {
        taskENTER_CRITICAL();
        c->cfg = req;
        taskEXIT_CRITICAL();
        c->cfg_valid = true;
        monitor_reset(&c->mon);   /* band timers belonged to the old thresholds */
    }
    c->cfg_result = r;
    c->cfg_seq++;
    uart_log_printf("config %s: %s", profile_name(req.profile), config_result_text(r));
}

static void read_commands(sm_in_t *in)
{
    core_cmd_t cmd;
    while (xQueueReceive(s_cmds, &cmd, 0) == pdTRUE) {
        switch (cmd) {
        case CORE_CMD_ON:      in->cmd_on = true; break;
        case CORE_CMD_OFF:     in->cmd_off = true; break;
        case CORE_CMD_RECOVER: in->cmd_recover = true; break;
        }
    }
}

/* Drive the hardware from the state machine's decision. OFF first. */
static void apply_outputs(const sm_out_t *out)
{
    if (!out->enable)
        power_ctrl_disable();

    fault_io_set_clear(out->clear_request);

    if (out->write_ocp_record)
        fault_log_write_ocp();
    if (out->clear_ocp_record && !fault_log_clear_ocp())
        uart_log_printf("core: HW_OCP record not cleared");

    /*
     * ON only on the OFF->ON edge, never re-asserted every cycle: a fault
     * ISR that dropped MCU_ENABLE must stay in charge until the state
     * machine has seen its event.
     */
    if (out->turn_on && !fault_io_enable_output())
        uart_log_printf("core: ON blocked by pending fault event");
}

static void publish(const core_t *c, const measurement_t *m, const sm_in_t *in)
{
    taskENTER_CRITICAL();
    s_status.meas        = *m;
    s_status.state       = c->sm.state;
    s_status.faults      = c->sm.faults;
    s_status.warn        = c->sm.warn;
    s_status.last_result = c->sm.last_result;
    s_status.result_seq  = c->sm.result_seq;
    s_status.output_on   = power_ctrl_is_enabled();
    s_status.ocp_latched = in->ocp_latched;
    s_status.power_good  = in->power_good;
    s_status.cfg_result  = c->cfg_result;
    s_status.cfg_seq     = c->cfg_seq;
    taskEXIT_CRITICAL();
}

static void log_changes(const core_t *c, sys_state_t *last_state, uint32_t *last_seq)
{
    if (c->sm.state != *last_state) {
        uart_log_printf("state %s faults=0x%04lx warn=0x%lx",
                        state_name(c->sm.state), (unsigned long)c->sm.faults,
                        (unsigned long)c->sm.warn);
        *last_state = c->sm.state;
    }
    if (c->sm.result_seq != *last_seq) {
        uart_log_printf("result: %s", result_text(c->sm.last_result));
        *last_seq = c->sm.result_seq;
    }
}

/* ---- the task ---- */

static void core_task(void *arg)
{
    (void)arg;
    core_t *const c = &s_core;

    /* shortcut: datasheet calibration until board_cal.h has measured values. */
    measure_cal_default(&c->cal);
    mavg_reset(&c->f_vin);
    mavg_reset(&c->f_vload);
    mavg_reset(&c->f_iload);
    monitor_reset(&c->mon);
    sm_init(&c->sm);

    sys_state_t last_state = c->sm.state;
    uint32_t last_seq = c->sm.result_seq;
    TickType_t last_tick = xTaskGetTickCount();

    for (;;) {
        (void)ulTaskNotifyTake(pdTRUE, CORE_ADC_TIMEOUT);

        /* dt from the ADC scan count (TIM3, crystal). If the ADC stalled,
         * fall back to the RTOS tick so the timers still advance. */
        adc_raw_t raw;
        uint32_t dt_ms = adc_sampler_take(&raw);
        const bool fresh = (dt_ms != 0u);
        const TickType_t now = xTaskGetTickCount();
        if (!fresh)
            dt_ms = (uint32_t)(now - last_tick) * portTICK_PERIOD_MS;
        last_tick = now;

        take_config_request(c);

        measurement_t m;
        filter(c, &raw, fresh, &m);

        const bool output_on = sm_output_on(&c->sm);
        const monitor_result_t r = monitor_step(&c->mon, &c->cfg, &m, output_on, dt_ms);
        const uint32_t ev = fault_io_take_events();

        sm_in_t in = {0};
        in.dt_ms         = dt_ms;
        in.data_valid    = m.valid;
        in.warn          = r.warn;
        in.trip          = r.trip;
        in.vin_allows_on = m.valid && monitor_vin_allows_on(&c->cfg, m.vin_mv);
        in.config_valid  = c->cfg_valid;
        in.ocp_latched   = fault_io_ocp_latched();
        in.power_good    = fault_io_power_good();
        in.ocp_event     = (ev & FAULT_IO_EV_OCP) != 0u;
        in.power_event   = (ev & FAULT_IO_EV_POWER) != 0u;
        in.clock_event   = false;   /* CSS ends in NMI + IWDG reset, see fault_io */
        in.ocp_record    = fault_log_ocp_record();
        read_commands(&in);

        const sm_out_t out = sm_step(&c->sm, &in);
        apply_outputs(&out);

        publish(c, &m, &in);
        watchdog_checkin(WD_CLIENT_CORE);
        log_changes(c, &last_state, &last_seq);
    }
}

void core_start(void)
{
    /* Before the scheduler: core_get_config() is valid from the start. */
    config_default(&s_core.cfg);
    s_core.cfg_valid = (config_validate(&s_core.cfg) == CFG_OK);

    s_cmds = xQueueCreate(CORE_CMD_QUEUE_LEN, sizeof(core_cmd_t));
    configASSERT(s_cmds != NULL);

    BaseType_t ok = xTaskCreate(core_task, "core", CORE_STACK_WORDS, NULL,
                                CORE_PRIORITY, &s_task);
    configASSERT(ok == pdPASS);

    adc_sampler_start(s_task);   /* every scan now wakes the core task */
}

bool core_send_cmd(core_cmd_t cmd)
{
    return xQueueSend(s_cmds, &cmd, 0) == pdTRUE;
}

void core_get_status(core_status_t *out)
{
    taskENTER_CRITICAL();
    *out = s_status;
    taskEXIT_CRITICAL();
}

bool core_apply_config(const protection_config_t *cfg)
{
    bool ok;
    taskENTER_CRITICAL();
    ok = !s_cfg_pending;
    if (ok) {
        s_cfg_req = *cfg;
        s_cfg_pending = true;
    }
    taskEXIT_CRITICAL();
    return ok;
}

void core_get_config(protection_config_t *out)
{
    taskENTER_CRITICAL();
    *out = s_core.cfg;
    taskEXIT_CRITICAL();
}
