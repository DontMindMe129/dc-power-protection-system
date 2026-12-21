/*
 * User interface logic (SW Spec 8.1): button events -> commands and the
 * configuration menu. Pure logic, no hardware: tested on the PC.
 *
 * Operating screen:
 *   ON/OFF press      output ON -> OFF command, output OFF -> ON command
 *   OK short press    open the configuration menu
 *   OK hold 1 s       RECOVER (one per hold; only useful in FAULT)
 * Menu (browse):
 *   UP/DOWN           move the cursor
 *   OK                edit the item / Apply the draft / Exit
 * Menu (edit):
 *   UP/DOWN           change the value (auto-repeat while held)
 *   OK                back to browse
 * Menu (browse or edit):
 *   OK hold 1 s       leave the menu, same as Exit
 * ON/OFF works the same everywhere: the user can always turn the load OFF.
 *
 * Edits change a draft copy only. Apply sends the draft to the core task,
 * which checks state and validity; leaving the menu drops a draft not applied.
 */
#ifndef UI_MENU_H
#define UI_MENU_H

#include <stdbool.h>
#include <stdint.h>

#include "config.h"
#include "debounce.h"

#define UI_ROWS      8u
#define UI_COLS      21u
#define UI_LINE_LEN  (UI_COLS + 1u)

typedef enum { UI_OPERATE, UI_MENU, UI_EDIT } ui_mode_t;

typedef enum {
    UI_ACT_NONE,
    UI_ACT_ON,
    UI_ACT_OFF,
    UI_ACT_RECOVER,
    UI_ACT_APPLY,     /* send ui_t.draft to the core */
} ui_action_t;

typedef struct {
    ui_mode_t           mode;
    uint8_t             cursor;     /* menu item index */
    uint8_t             top;        /* first item shown */
    bool                ok_long;    /* current OK hold already gave LONG */
    protection_config_t draft;
    char                msg[UI_LINE_LEN];   /* menu header message */
} ui_t;

void ui_init(ui_t *ui);

/* One debounced event. active: config to start the draft from. */
ui_action_t ui_handle(ui_t *ui, const btn_event_t *ev, bool output_on,
                      const protection_config_t *active);

/* The core's answer to UI_ACT_APPLY, shown in the menu header. */
void ui_apply_result(ui_t *ui, cfg_result_t r);

/* The system entered FAULT: back to the operating screen, which shows the
 * cause (FR-10). The draft is dropped; the menu can be opened again. */
void ui_on_fault(ui_t *ui);

/*
 * Menu text, UI_ROWS lines; the last one is left empty for the system status,
 * drawn by the display task. Returns a bitmask of rows to draw inverted
 * (header, and the value being edited). Only meaningful when mode != UI_OPERATE.
 */
uint8_t ui_render_menu(const ui_t *ui, char lines[UI_ROWS][UI_LINE_LEN]);

#endif /* UI_MENU_H */
