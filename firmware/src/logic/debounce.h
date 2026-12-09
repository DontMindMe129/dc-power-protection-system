/*
 * Button debouncing by polling (SW Spec 8.1).
 *
 * Called every BTN_POLL_MS with the raw pressed-bitmask. A change is accepted
 * after BTN_STABLE_SAMPLES equal samples (4 x 5 ms = 20 ms), so one physical
 * press gives exactly one PRESS event however much the contact bounces.
 *
 * Buttons already pressed at startup are locked until released (team
 * decision: a button held during power-up/reset needs release + new press).
 */
#ifndef DEBOUNCE_H
#define DEBOUNCE_H

#include <stddef.h>
#include <stdint.h>

#define BTN_COUNT            4u
#define BTN_POLL_MS          5u
#define BTN_STABLE_SAMPLES   4u
#define BTN_LONG_MS          1000u   /* long press (used for RECOVER)      */
#define BTN_REPEAT_DELAY_MS  500u    /* auto-repeat start, UP/DOWN only    */
#define BTN_REPEAT_MS        100u

typedef enum { BTN_ONOFF = 0, BTN_OK, BTN_UP, BTN_DOWN } btn_id_t;

typedef enum {
    BTN_EV_PRESS = 0,
    BTN_EV_RELEASE,
    BTN_EV_LONG,      /* once, BTN_LONG_MS after the press   */
    BTN_EV_REPEAT,    /* while held, only for repeat_mask    */
} btn_ev_type_t;

typedef struct {
    uint8_t       button;   /* btn_id_t */
    btn_ev_type_t type;
} btn_event_t;

typedef struct {
    uint8_t  stable;               /* debounced pressed bitmask   */
    uint8_t  locked;               /* held at startup             */
    uint8_t  repeat_mask;
    uint8_t  cnt[BTN_COUNT];
    uint32_t held_ms[BTN_COUNT];
    uint32_t next_repeat_ms[BTN_COUNT];
} debounce_t;

void   debounce_init(debounce_t *d, uint8_t raw_at_start, uint8_t repeat_mask);
size_t debounce_step(debounce_t *d, uint8_t raw, uint32_t dt_ms,
                     btn_event_t *events, size_t max_events);

#endif /* DEBOUNCE_H */
