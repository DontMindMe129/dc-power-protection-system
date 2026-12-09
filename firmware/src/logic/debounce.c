#include "debounce.h"

void debounce_init(debounce_t *d, uint8_t raw_at_start, uint8_t repeat_mask)
{
    *d = (debounce_t){0};
    d->stable = raw_at_start;
    d->locked = raw_at_start;
    d->repeat_mask = repeat_mask;
}

static void emit(btn_event_t *ev, size_t max, size_t *n, uint8_t b, btn_ev_type_t t)
{
    if (*n < max) {
        ev[*n].button = b;
        ev[*n].type = t;
        (*n)++;
    }
}

size_t debounce_step(debounce_t *d, uint8_t raw, uint32_t dt_ms,
                     btn_event_t *ev, size_t max)
{
    size_t n = 0;

    for (uint8_t b = 0; b < BTN_COUNT; b++) {
        const uint8_t bit = (uint8_t)(1u << b);
        const uint8_t now = raw & bit;
        const uint8_t was = d->stable & bit;

        if (now != was) {
            if (++d->cnt[b] >= BTN_STABLE_SAMPLES) {
                d->cnt[b] = 0;
                d->stable ^= bit;
                d->held_ms[b] = 0;
                if (d->locked & bit) {
                    if (!now) {
                        d->locked &= (uint8_t)~bit;   /* released: unlocked, no event */
                    }
                    continue;
                }
                if (now) {
                    d->next_repeat_ms[b] = BTN_REPEAT_DELAY_MS;
                    emit(ev, max, &n, b, BTN_EV_PRESS);
                } else {
                    emit(ev, max, &n, b, BTN_EV_RELEASE);
                }
            }
            continue;
        }

        d->cnt[b] = 0;
        if (!was || (d->locked & bit)) {
            continue;
        }

        /* held */
        const uint32_t before = d->held_ms[b];
        d->held_ms[b] += dt_ms;
        if (before < BTN_LONG_MS && d->held_ms[b] >= BTN_LONG_MS) {
            emit(ev, max, &n, b, BTN_EV_LONG);
        }
        if ((d->repeat_mask & bit) && d->held_ms[b] >= d->next_repeat_ms[b]) {
            d->next_repeat_ms[b] += BTN_REPEAT_MS;
            emit(ev, max, &n, b, BTN_EV_REPEAT);
        }
    }
    return n;
}
