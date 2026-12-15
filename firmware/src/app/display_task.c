#include "display_task.h"

#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "codes.h"
#include "fmt.h"

#include "core_task.h"
#include "oled_ssd1315.h"
#include "ui_task.h"
#include "uart_log.h"
#include "watchdog.h"

#define LINE_LEN  (OLED_COLS + 1u)

/* "Vin     12.03 V", or "Vin        -- V" when the data is not valid. */
static void draw_value(uint8_t row, const char *name, int32_t milli,
                       const char *unit, bool valid)
{
    char num[12] = "--";
    if (valid)
        fmt_milli(num, sizeof num, milli, 2);

    char line[LINE_LEN];
    snprintf(line, sizeof line, "%-6s%8s %s", name, num, unit);
    oled_text(0, row, line, false);
}

/* "F: UVL HWOCP" from a bitmask, cut at the screen edge. */
static void draw_bits(uint8_t row, const char *label, uint32_t bits,
                      unsigned count, const char *(*name)(uint32_t))
{
    char line[LINE_LEN];
    int n = snprintf(line, sizeof line, "%s:", label);

    if (bits == 0u)
        snprintf(line + n, sizeof line - (size_t)n, " -");
    for (unsigned i = 0; i < count && n < (int)sizeof line - 1; i++) {
        if (bits & (1u << i))
            n += snprintf(line + n, sizeof line - (size_t)n, " %s", name(1u << i));
    }
    oled_text(0, row, line, false);
}

static void draw(const core_status_t *s, bool show_result)
{
    char line[LINE_LEN];
    const bool v = s->meas.valid;

    oled_clear();

    snprintf(line, sizeof line, " %-12s%s", state_name(s->state),
             s->output_on ? "OUT ON " : "OUT OFF");
    oled_text(0, 0, line, true);

    draw_value(1, "Vin",   s->meas.vin_mv,   "V", v);
    draw_value(2, "Vload", s->meas.vload_mv, "V", v);
    draw_value(3, "Iload", s->meas.iload_ma, "A", v);
    draw_value(4, "Vdrop", s->meas.vin_mv - s->meas.vload_mv, "V", v);

    draw_bits(5, "W", s->warn, WARN_COUNT, warn_short_name);
    draw_bits(6, "F", s->faults, FAULT_COUNT, fault_short_name);

    if (show_result)
        oled_text(0, 7, result_text(s->last_result), false);
    else {
        snprintf(line, sizeof line, "HW OCP:%d PG:%d", s->ocp_latched, s->power_good);
        oled_text(0, 7, line, false);
    }
}

/* Last row of the menu: the output can be ON meanwhile, so the state and its
 * warnings / faults stay visible (FR-08, FR-10). */
static void draw_menu(char lines[UI_ROWS][UI_LINE_LEN], uint8_t invert,
                      const core_status_t *s, bool show_result)
{
    oled_clear();
    for (uint8_t r = 0; r < UI_ROWS - 1u; r++)
        oled_text(0, r, lines[r], (invert >> r) & 1u);

    if (show_result)
        oled_text(0, UI_ROWS - 1u, result_text(s->last_result), false);
    else if (s->state == ST_FAULT)
        draw_bits(UI_ROWS - 1u, state_name(s->state), s->faults, FAULT_COUNT, fault_short_name);
    else
        draw_bits(UI_ROWS - 1u, state_name(s->state), s->warn, WARN_COUNT, warn_short_name);
}

/* 1 Hz measurement log, for calibration (board_cal.c) and test records. Here
 * and not in core_task: formatting must not cost protection time. */
static void log_measurement(const core_status_t *s)
{
    uart_log_printf("meas vin=%ld vload=%ld i=%ld vdd=%ld valid=%d out=%d",
                    (long)s->meas.vin_mv, (long)s->meas.vload_mv,
                    (long)s->meas.iload_ma, (long)s->meas.vdd_mv,
                    s->meas.valid, s->output_on);
}

static void display_task(void *arg)
{
    (void)arg;
    bool oled_ok = false;
    TickType_t next_init = 0;
    uint32_t seen_seq = 0;
    uint32_t cycle = 0;
    TickType_t result_until = 0;
    TickType_t last_wake = xTaskGetTickCount();

    uart_log_printf("heap free %u B", (unsigned)xPortGetFreeHeapSize());

    for (;;) {
        const TickType_t now = xTaskGetTickCount();

        if (!oled_ok && (TickType_t)(now - next_init) < portMAX_DELAY / 2u) {
            oled_ok = oled_init();
            if (!oled_ok) {
                uart_log_printf("oled: init failed");
                next_init = now + pdMS_TO_TICKS(DISPLAY_RETRY_MS);
            }
        }

        core_status_t s;
        core_get_status(&s);
        if (cycle++ % (1000u / DISPLAY_PERIOD_MS) == 0u)
            log_measurement(&s);

        /* A new command result stays on screen for DISPLAY_RESULT_MS. */
        if (s.result_seq != seen_seq) {
            seen_seq = s.result_seq;
            result_until = now + pdMS_TO_TICKS(DISPLAY_RESULT_MS);
        }
        const bool show_result = (TickType_t)(result_until - now) < portMAX_DELAY / 2u;

        if (oled_ok) {
            char menu[UI_ROWS][UI_LINE_LEN];
            uint8_t invert;
            if (ui_get_view(menu, &invert))
                draw_menu(menu, invert, &s, show_result);
            else
                draw(&s, show_result);
            if (!oled_flush()) {
                uart_log_printf("oled: flush failed");
                oled_ok = false;
                next_init = now + pdMS_TO_TICKS(DISPLAY_RETRY_MS);
            }
        }

        watchdog_checkin(WD_CLIENT_DISPLAY);
        xTaskDelayUntil(&last_wake, pdMS_TO_TICKS(DISPLAY_PERIOD_MS));
    }
}

void display_start(void)
{
    /* Above log/watchdog/heartbeat, below core. 320 words: snprintf. */
    BaseType_t ok = xTaskCreate(display_task, "disp", 320, NULL,
                                tskIDLE_PRIORITY + 2, NULL);
    configASSERT(ok == pdPASS);
}
