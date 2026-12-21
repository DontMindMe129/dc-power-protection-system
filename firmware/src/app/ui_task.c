#include "ui_task.h"

#include <string.h>

#include "FreeRTOS.h"
#include "task.h"

#include "debounce.h"

#include "buttons.h"
#include "core_task.h"
#include "uart_log.h"
#include "watchdog.h"

#define UI_MAX_EVENTS  8u

/* Menu screen for the display task, guarded by a critical section. */
static char    s_view[UI_ROWS][UI_LINE_LEN];
static uint8_t s_view_invert;
static bool    s_view_menu;

static void send(core_cmd_t cmd)
{
    if (!core_send_cmd(cmd))
        uart_log_printf("ui: command %d dropped (queue full)", (int)cmd);
}

static void dispatch(ui_t *ui, ui_action_t act)
{
    switch (act) {
    case UI_ACT_ON:      send(CORE_CMD_ON); break;
    case UI_ACT_OFF:     send(CORE_CMD_OFF); break;
    case UI_ACT_RECOVER: send(CORE_CMD_RECOVER); break;
    case UI_ACT_APPLY:
        /* The core takes a request within 1 ms: a pending one is unlikely. */
        if (!core_apply_config(&ui->draft))
            uart_log_printf("ui: apply dropped (previous pending)");
        break;
    case UI_ACT_NONE:
        break;
    }
}

static void publish_view(const ui_t *ui)
{
    char lines[UI_ROWS][UI_LINE_LEN];
    const bool menu = (ui->mode != UI_OPERATE);
    const uint8_t invert = menu ? ui_render_menu(ui, lines) : 0u;

    taskENTER_CRITICAL();
    s_view_menu = menu;
    if (menu) {
        memcpy(s_view, lines, sizeof s_view);
        s_view_invert = invert;
    }
    taskEXIT_CRITICAL();
}

static void ui_task(void *arg)
{
    (void)arg;
    static ui_t ui;              /* static: ~90 B off the stack */
    static debounce_t deb;
    btn_event_t events[UI_MAX_EVENTS];

    ui_init(&ui);
    /* Buttons held at power-up are locked until released (SW Spec 8.1). */
    debounce_init(&deb, buttons_read_raw(), (1u << BTN_UP) | (1u << BTN_DOWN));

    core_status_t st;
    core_get_status(&st);
    uint32_t cfg_seen = st.cfg_seq;
    sys_state_t last_state = st.state;
    bool dirty = true;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        const size_t n = debounce_step(&deb, buttons_read_raw(), BTN_POLL_MS,
                                       events, UI_MAX_EVENTS);
        core_get_status(&st);

        if (n > 0u) {
            protection_config_t active;
            core_get_config(&active);
            for (size_t i = 0; i < n; i++)
                dispatch(&ui, ui_handle(&ui, &events[i], st.output_on, &active));
            dirty = true;
        }

        /* After the events: a press in this same poll cannot reopen the menu. */
        if (st.state == ST_FAULT && last_state != ST_FAULT) {
            ui_on_fault(&ui);
            dirty = true;
        }
        last_state = st.state;

        /* The core answered an Apply. */
        if (st.cfg_seq != cfg_seen) {
            cfg_seen = st.cfg_seq;
            ui_apply_result(&ui, st.cfg_result);
            dirty = true;
        }

        if (dirty) {        /* render only on change, not every 5 ms */
            publish_view(&ui);
            dirty = false;
        }
        watchdog_checkin(WD_CLIENT_UI);
        xTaskDelayUntil(&last_wake, pdMS_TO_TICKS(BTN_POLL_MS));
    }
}

void ui_start(void)
{
    /* Above display (buttons stay responsive while it flushes), below core.
     * 320 words: ui_render_menu uses snprintf. */
    BaseType_t ok = xTaskCreate(ui_task, "ui", 320, NULL,
                                tskIDLE_PRIORITY + 3, NULL);
    configASSERT(ok == pdPASS);
}

bool ui_get_view(char lines[UI_ROWS][UI_LINE_LEN], uint8_t *invert)
{
    bool menu;
    taskENTER_CRITICAL();
    menu = s_view_menu;
    if (menu) {
        memcpy(lines, s_view, sizeof s_view);
        *invert = s_view_invert;
    }
    taskEXIT_CRITICAL();
    return menu;
}
