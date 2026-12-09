/*
 * buttons: raw state of the 4 front-panel buttons.
 *
 * Board: each button pulls its pin to GND, R41-R44 pull up to 3.3 V
 * (GPIO is NOPULL), no RC filter -> pressed = LOW, bouncing is handled in
 * software by logic/debounce, polled every BTN_POLL_MS from the UI task.
 */
#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdint.h>

/* Pressed-bitmask, bit n = btn_id_t n (debounce.h). Not debounced. */
uint8_t buttons_read_raw(void);

#endif /* BUTTONS_H */
