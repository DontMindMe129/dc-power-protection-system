#include "ui_menu.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "fmt.h"

typedef enum { K_MV, K_MA, K_MS, K_PROFILE, K_APPLY, K_EXIT } kind_t;

typedef struct {
    const char *name;     /* <= 9 chars */
    kind_t      kind;
    size_t      off;      /* field in protection_config_t */
    int32_t     min, max, step;   /* step 0 = time: 10 ms below 1 s, else 100 ms */
} item_t;

#define F(field) offsetof(protection_config_t, field)

static const item_t items[] = {
    { "Profile", K_PROFILE, 0, 0, 0, 0 },
    { "UV trip", K_MV, F(vin_uv_trip_mv), CFG_VIN_MIN_MV, CFG_VIN_MAX_MV, 100 },
    { "UV warn", K_MV, F(vin_uv_warn_mv), CFG_VIN_MIN_MV, CFG_VIN_MAX_MV, 100 },
    { "OV warn", K_MV, F(vin_ov_warn_mv), CFG_VIN_MIN_MV, CFG_VIN_MAX_MV, 100 },
    { "OV trip", K_MV, F(vin_ov_trip_mv), CFG_VIN_MIN_MV, CFG_VIN_MAX_MV, 100 },
    { "UV time", K_MS, F(vin_uv_time_ms), CFG_TIME_MIN_MS, CFG_TIME_MAX_MS, 0 },
    { "OV time", K_MS, F(vin_ov_time_ms), CFG_TIME_MIN_MS, CFG_TIME_MAX_MS, 0 },
    { "I warn",  K_MA, F(i_warn_ma), CFG_I_WARN_MIN_MA, CFG_I_CONT_MAX_MA, 50 },
    { "I trip",  K_MA, F(i_trip_ma), CFG_I_WARN_MIN_MA, CFG_I_SHORT_MAX_MA, 50 },
    { "I time",  K_MS, F(i_time_ms), CFG_TIME_MIN_MS, CFG_I_TIME_MAX_MS, 0 },
    { "Vd warn", K_MV, F(vdrop_warn_mv), CFG_VDROP_WARN_MIN_MV, CFG_VDROP_MAX_MV, 50 },
    { "Vd trip", K_MV, F(vdrop_trip_mv), CFG_VDROP_WARN_MIN_MV, CFG_VDROP_MAX_MV, 50 },
    { "Apply",   K_APPLY, 0, 0, 0, 0 },
    { "Exit",    K_EXIT, 0, 0, 0, 0 },
};
#define ITEM_COUNT   (sizeof items / sizeof items[0])
#define VISIBLE      (UI_ROWS - 2u)   /* row 0 = header, last row = system status */

/* Every edited field is int32_t or uint32_t; both are accessed as int32_t
 * (same size, values far below 2^31; allowed aliasing in C). */
static int32_t *field(protection_config_t *c, const item_t *it)
{
    return (int32_t *)((uint8_t *)c + it->off);
}

static int32_t get(const protection_config_t *c, const item_t *it)
{
    return *(const int32_t *)((const uint8_t *)c + it->off);
}

static int32_t step_of(const item_t *it, int32_t value, int dir)
{
    if (it->step != 0)
        return it->step;
    /* time: going down from 1000 uses the fine step */
    return (dir > 0 ? value >= 1000 : value > 1000) ? 100 : 10;
}

static void change_value(ui_t *ui, int dir)
{
    const item_t *it = &items[ui->cursor];

    if (it->kind == K_PROFILE) {
        /* cycle the presets; CUSTOM is reached by editing, not chosen */
        int p = (ui->draft.profile == PROFILE_CUSTOM) ? 0 : (int)ui->draft.profile + dir;
        if (p < 0)
            p = PROFILE_CUSTOM - 1;
        if (p >= PROFILE_CUSTOM)
            p = 0;
        config_load_profile(&ui->draft, (profile_t)p);
        return;
    }

    int32_t *v = field(&ui->draft, it);
    int32_t n = *v + dir * step_of(it, *v, dir);
    if (n < it->min) n = it->min;
    if (n > it->max) n = it->max;
    if (n != *v) {
        *v = n;
        ui->draft.profile = PROFILE_CUSTOM;
    }
}

static void move_cursor(ui_t *ui, int dir)
{
    if (dir < 0 && ui->cursor > 0)
        ui->cursor--;
    else if (dir > 0 && ui->cursor < ITEM_COUNT - 1u)
        ui->cursor++;

    if (ui->cursor < ui->top)
        ui->top = ui->cursor;
    else if (ui->cursor >= ui->top + VISIBLE)
        ui->top = (uint8_t)(ui->cursor - VISIBLE + 1u);
}

void ui_init(ui_t *ui)
{
    memset(ui, 0, sizeof *ui);
    ui->mode = UI_OPERATE;
}

/* OK short press = release without a LONG during this hold. */
static bool ok_short(ui_t *ui, const btn_event_t *ev)
{
    if (ev->button != BTN_OK)
        return false;
    if (ev->type == BTN_EV_PRESS)
        ui->ok_long = false;
    else if (ev->type == BTN_EV_LONG)
        ui->ok_long = true;
    return ev->type == BTN_EV_RELEASE && !ui->ok_long;
}

ui_action_t ui_handle(ui_t *ui, const btn_event_t *ev, bool output_on,
                      const protection_config_t *active)
{
    /* ON/OFF: same in every mode, acts on press. */
    if (ev->button == BTN_ONOFF)
        return (ev->type == BTN_EV_PRESS) ? (output_on ? UI_ACT_OFF : UI_ACT_ON)
                                          : UI_ACT_NONE;

    /* Once per hold, and not for a hold that a FAULT took out of the menu:
     * it was meant to leave the menu, not to clear a fault not yet seen. */
    const bool ok_hold = ev->button == BTN_OK && ev->type == BTN_EV_LONG && !ui->ok_long;
    const bool ok = ok_short(ui, ev);
    const bool step = ev->type == BTN_EV_PRESS || ev->type == BTN_EV_REPEAT;
    const int dir = (ev->button == BTN_UP && step) ? -1     /* UP = towards the top */
                  : (ev->button == BTN_DOWN && step) ? 1 : 0;

    if (ok_hold && ui->mode != UI_OPERATE) {
        ui->mode = UI_OPERATE;
        return UI_ACT_NONE;
    }

    switch (ui->mode) {
    case UI_OPERATE:
        if (ok_hold)
            return UI_ACT_RECOVER;
        if (ok) {
            ui->mode = UI_MENU;
            ui->cursor = 0;
            ui->top = 0;
            ui->draft = *active;
            ui->msg[0] = '\0';
        }
        break;

    case UI_MENU:
        if (dir != 0) {
            move_cursor(ui, dir);
        } else if (ok) {
            switch (items[ui->cursor].kind) {
            case K_APPLY:
                snprintf(ui->msg, sizeof ui->msg, "APPLYING...");
                return UI_ACT_APPLY;
            case K_EXIT:
                ui->mode = UI_OPERATE;
                break;
            default:
                ui->mode = UI_EDIT;
                ui->msg[0] = '\0';
                break;
            }
        }
        break;

    case UI_EDIT:
        if (dir != 0)
            change_value(ui, -dir);   /* UP increases the value */
        else if (ok)
            ui->mode = UI_MENU;
        break;
    }
    return UI_ACT_NONE;
}

void ui_apply_result(ui_t *ui, cfg_result_t r)
{
    snprintf(ui->msg, sizeof ui->msg, "%s", config_result_text(r));
}

void ui_on_fault(ui_t *ui)
{
    if (ui->mode == UI_OPERATE)
        return;
    ui->mode = UI_OPERATE;
    ui->ok_long = true;   /* releasing an OK held right now must not reopen the menu */
}

static void format_value(const ui_t *ui, const item_t *it, char *out, size_t size)
{
    char num[12];
    const protection_config_t *c = &ui->draft;

    switch (it->kind) {
    case K_MV:
        fmt_milli(num, sizeof num, get(c, it), 2);
        snprintf(out, size, "%s V", num);
        break;
    case K_MA:
        fmt_milli(num, sizeof num, get(c, it), 2);
        snprintf(out, size, "%s A", num);
        break;
    case K_MS:
        snprintf(out, size, "%ld ms", (long)get(c, it));
        break;
    case K_PROFILE:
        snprintf(out, size, "%s", profile_name(ui->draft.profile));
        break;
    default:
        out[0] = '\0';
        break;
    }
}

uint8_t ui_render_menu(const ui_t *ui, char lines[UI_ROWS][UI_LINE_LEN])
{
    uint8_t invert = 1u;   /* header */

    if (ui->msg[0] != '\0')
        snprintf(lines[0], UI_LINE_LEN, " %.20s", ui->msg);   /* 1 + 20 = 21 cols */
    else
        snprintf(lines[0], UI_LINE_LEN, " CONFIG%s", ui->mode == UI_EDIT ? " - EDIT" : "");

    lines[UI_ROWS - 1u][0] = '\0';
    for (unsigned row = 1; row <= VISIBLE; row++) {
        const unsigned i = ui->top + row - 1u;
        if (i >= ITEM_COUNT) {
            lines[row][0] = '\0';
            continue;
        }
        char value[16];   /* "-2147483.65 V" worst case */
        format_value(ui, &items[i], value, sizeof value);
        const bool here = (i == ui->cursor);
        snprintf(lines[row], UI_LINE_LEN, "%c%-9s%11.11s",
                 (here && ui->mode == UI_MENU) ? '>' : ' ', items[i].name, value);
        if (here && ui->mode == UI_EDIT)
            invert |= (uint8_t)(1u << row);
    }
    return invert;
}
