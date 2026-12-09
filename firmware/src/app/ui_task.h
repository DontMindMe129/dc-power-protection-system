/*
 * ui_task: polls the buttons every BTN_POLL_MS (5 ms), debounces them, runs
 * the ui_menu logic and sends commands / configurations to the core task.
 *
 * It does not draw: the display task asks ui_get_view() whether the menu is
 * open and draws its lines (the OLED has a single owner).
 */
#ifndef UI_TASK_H
#define UI_TASK_H

#include <stdbool.h>
#include <stdint.h>

#include "ui_menu.h"

void ui_start(void);

/* Copies the menu screen. Returns false when the operating screen is shown
 * (lines untouched). *invert: rows to draw inverted. */
bool ui_get_view(char lines[UI_ROWS][UI_LINE_LEN], uint8_t *invert);

#endif /* UI_TASK_H */
