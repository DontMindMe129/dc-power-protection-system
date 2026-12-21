#include "check.h"
#include "ui_menu.h"
#include <string.h>

static protection_config_t active;

static ui_action_t ev(ui_t *ui, btn_id_t b, btn_ev_type_t t, bool on)
{
    btn_event_t e = { (uint8_t)b, t };
    return ui_handle(ui, &e, on, &active);
}

/* Short press of OK = PRESS then RELEASE. */
static ui_action_t ok_click(ui_t *ui)
{
    ev(ui, BTN_OK, BTN_EV_PRESS, false);
    return ev(ui, BTN_OK, BTN_EV_RELEASE, false);
}

static void onoff_toggles(void)
{
    ui_t ui;
    ui_init(&ui);
    CHECK(ev(&ui, BTN_ONOFF, BTN_EV_PRESS, false) == UI_ACT_ON);
    CHECK(ev(&ui, BTN_ONOFF, BTN_EV_PRESS, true) == UI_ACT_OFF);
    CHECK(ev(&ui, BTN_ONOFF, BTN_EV_RELEASE, true) == UI_ACT_NONE);

    /* still works inside the menu */
    ok_click(&ui);
    CHECK(ui.mode == UI_MENU);
    CHECK(ev(&ui, BTN_ONOFF, BTN_EV_PRESS, true) == UI_ACT_OFF);
}

static void ok_hold_recovers_once_without_menu(void)
{
    ui_t ui;
    ui_init(&ui);
    CHECK(ev(&ui, BTN_OK, BTN_EV_PRESS, false) == UI_ACT_NONE);
    CHECK(ev(&ui, BTN_OK, BTN_EV_LONG, false) == UI_ACT_RECOVER);
    CHECK(ev(&ui, BTN_OK, BTN_EV_RELEASE, false) == UI_ACT_NONE);
    CHECK(ui.mode == UI_OPERATE);   /* the release after a hold is not a click */
}

static void edit_marks_custom_and_clamps(void)
{
    ui_t ui;
    ui_init(&ui);
    ok_click(&ui);                                   /* menu, cursor on Profile */
    ev(&ui, BTN_DOWN, BTN_EV_PRESS, false);          /* -> UV trip */
    ok_click(&ui);
    CHECK(ui.mode == UI_EDIT);

    ev(&ui, BTN_UP, BTN_EV_PRESS, false);            /* +100 mV */
    CHECK(ui.draft.vin_uv_trip_mv == active.vin_uv_trip_mv + 100);
    CHECK(ui.draft.profile == PROFILE_CUSTOM);
    CHECK(active.profile == PROFILE_RESISTIVE);      /* active untouched */

    for (int i = 0; i < 200; i++)
        ev(&ui, BTN_DOWN, BTN_EV_REPEAT, false);
    CHECK(ui.draft.vin_uv_trip_mv == CFG_VIN_MIN_MV);
}

static void time_step_is_fine_below_one_second(void)
{
    ui_t ui;
    ui_init(&ui);
    ok_click(&ui);
    for (int i = 0; i < 5; i++)                      /* -> UV time (index 5) */
        ev(&ui, BTN_DOWN, BTN_EV_PRESS, false);
    ok_click(&ui);
    ui.draft.vin_uv_time_ms = 1000;
    ev(&ui, BTN_DOWN, BTN_EV_PRESS, false);
    CHECK(ui.draft.vin_uv_time_ms == 990);
    ev(&ui, BTN_UP, BTN_EV_PRESS, false);
    CHECK(ui.draft.vin_uv_time_ms == 1000);
    ev(&ui, BTN_UP, BTN_EV_PRESS, false);
    CHECK(ui.draft.vin_uv_time_ms == 1100);
}

/* The menu must not offer an I time that Apply rejects. */
static void i_time_stops_at_accepted_maximum(void)
{
    ui_t ui;
    ui_init(&ui);
    ok_click(&ui);
    for (int i = 0; i < 9; i++)                      /* -> I time (index 9) */
        ev(&ui, BTN_DOWN, BTN_EV_PRESS, false);
    ok_click(&ui);
    for (int i = 0; i < 200; i++)
        ev(&ui, BTN_UP, BTN_EV_REPEAT, false);
    CHECK(ui.draft.i_time_ms == 990);
    CHECK(config_validate(&ui.draft) == CFG_OK);
}

static void apply_exit_and_scroll(void)
{
    ui_t ui;
    char lines[UI_ROWS][UI_LINE_LEN];
    ui_init(&ui);
    ok_click(&ui);
    for (int i = 0; i < 20; i++)                     /* past the end: clamps */
        ev(&ui, BTN_DOWN, BTN_EV_PRESS, false);
    ui_render_menu(&ui, lines);
    CHECK(strstr(lines[UI_ROWS - 2], ">Exit") != NULL);
    CHECK(lines[UI_ROWS - 1][0] == '\0');            /* left for the system status */

    ev(&ui, BTN_UP, BTN_EV_PRESS, false);            /* Apply */
    CHECK(ok_click(&ui) == UI_ACT_APPLY);
    ui_apply_result(&ui, CFG_ERR_STATE);
    ui_render_menu(&ui, lines);
    CHECK(strstr(lines[0], "TURN OFF") != NULL);

    ev(&ui, BTN_DOWN, BTN_EV_PRESS, false);          /* Exit */
    ok_click(&ui);
    CHECK(ui.mode == UI_OPERATE);
}

/* Holding OK leaves the menu from browse and edit, and never sends RECOVER. */
static void ok_hold_leaves_menu(void)
{
    ui_t ui;
    for (int edit = 0; edit < 2; edit++) {
        ui_init(&ui);
        ok_click(&ui);
        if (edit) {
            ev(&ui, BTN_DOWN, BTN_EV_PRESS, false);  /* -> UV trip */
            ok_click(&ui);
            ev(&ui, BTN_UP, BTN_EV_PRESS, false);
        }
        CHECK(ui.mode == (edit ? UI_EDIT : UI_MENU));
        ev(&ui, BTN_OK, BTN_EV_PRESS, false);
        CHECK(ev(&ui, BTN_OK, BTN_EV_LONG, false) == UI_ACT_NONE);
        CHECK(ui.mode == UI_OPERATE);
        CHECK(ev(&ui, BTN_OK, BTN_EV_RELEASE, false) == UI_ACT_NONE);
        CHECK(ui.mode == UI_OPERATE);                /* the release does not reopen it */
    }
    ok_click(&ui);                                   /* the unapplied edit is gone */
    CHECK(ui.draft.vin_uv_trip_mv == active.vin_uv_trip_mv);

    /* a FAULT during the hold: it must not turn into RECOVER */
    ev(&ui, BTN_OK, BTN_EV_PRESS, false);
    ui_on_fault(&ui);
    CHECK(ev(&ui, BTN_OK, BTN_EV_LONG, false) == UI_ACT_NONE);
    ev(&ui, BTN_OK, BTN_EV_RELEASE, false);
    ev(&ui, BTN_OK, BTN_EV_PRESS, false);            /* a new hold does */
    CHECK(ev(&ui, BTN_OK, BTN_EV_LONG, false) == UI_ACT_RECOVER);
}

static void render_fits_and_inverts_edit_row(void)
{
    ui_t ui;
    char lines[UI_ROWS][UI_LINE_LEN];
    ui_init(&ui);
    ok_click(&ui);
    ev(&ui, BTN_DOWN, BTN_EV_PRESS, false);
    ok_click(&ui);                                   /* edit UV trip, row 2 */
    uint8_t inv = ui_render_menu(&ui, lines);
    CHECK(inv == ((1u << 0) | (1u << 2)));
    CHECK(strcmp(lines[1], " Profile    RESISTIVE") == 0);
    CHECK(strcmp(lines[2], " UV trip       4.60 V") == 0);
    for (unsigned r = 0; r < UI_ROWS; r++)
        CHECK(strlen(lines[r]) <= UI_COLS);
}

/* FR-10: a FAULT closes the menu so the cause is on screen. */
static void fault_leaves_menu(void)
{
    ui_t ui;
    ui_init(&ui);
    ok_click(&ui);
    ok_click(&ui);
    CHECK(ui.mode == UI_EDIT);
    ui_on_fault(&ui);
    CHECK(ui.mode == UI_OPERATE);

    /* OK was held when the fault came: its release does not reopen the menu */
    ok_click(&ui);
    CHECK(ui.mode == UI_MENU);
    ev(&ui, BTN_OK, BTN_EV_PRESS, false);
    ui_on_fault(&ui);
    ev(&ui, BTN_OK, BTN_EV_RELEASE, false);
    CHECK(ui.mode == UI_OPERATE);

    /* configuration can still be changed in FAULT (SW Spec 4.2) */
    ok_click(&ui);
    CHECK(ui.mode == UI_MENU);
}

int main(void)
{
    config_load_profile(&active, PROFILE_RESISTIVE);
    onoff_toggles();
    ok_hold_recovers_once_without_menu();
    edit_marks_custom_and_clamps();
    time_step_is_fine_below_one_second();
    i_time_stops_at_accepted_maximum();
    apply_exit_and_scroll();
    ok_hold_leaves_menu();
    render_fits_and_inverts_edit_row();
    fault_leaves_menu();
    return failures;
}
