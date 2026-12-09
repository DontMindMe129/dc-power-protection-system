/*
 * debounce_step: one event per physical press despite bounce, long press,
 * auto-repeat only where enabled, buttons held at startup locked until
 * released (SW Spec 8.1).
 */
#include <string.h>

#include "check.h"
#include "debounce.h"

#define ON   (1u << BTN_ONOFF)
#define OK   (1u << BTN_OK)
#define UP   (1u << BTN_UP)
#define DOWN (1u << BTN_DOWN)

static debounce_t d;
static int counts[BTN_COUNT][4];   /* [button][btn_ev_type_t] */

static void feed(uint8_t raw, int steps)
{
    for (int k = 0; k < steps; k++) {
        btn_event_t ev[8];
        const size_t n = debounce_step(&d, raw, BTN_POLL_MS, ev, 8);
        for (size_t i = 0; i < n; i++)
            counts[ev[i].button][ev[i].type]++;
    }
}

static void setup(uint8_t raw_at_start, uint8_t repeat_mask)
{
    debounce_init(&d, raw_at_start, repeat_mask);
    memset(counts, 0, sizeof counts);
}

/* Contact bounce on press and release: exactly one PRESS and one RELEASE. */
static void bounce_gives_one_event(void)
{
    setup(0, 0);
    const uint8_t pattern[] = { ON, 0, ON, 0, ON, ON, 0 };
    for (size_t i = 0; i < sizeof pattern; i++)
        feed(pattern[i], 1);
    CHECK(counts[BTN_ONOFF][BTN_EV_PRESS] == 0);
    feed(ON, BTN_STABLE_SAMPLES);
    CHECK(counts[BTN_ONOFF][BTN_EV_PRESS] == 1);

    feed(0, 1); feed(ON, 1); feed(0, 2); feed(ON, 1);
    CHECK(counts[BTN_ONOFF][BTN_EV_RELEASE] == 0);
    feed(0, BTN_STABLE_SAMPLES);
    CHECK(counts[BTN_ONOFF][BTN_EV_PRESS] == 1);
    CHECK(counts[BTN_ONOFF][BTN_EV_RELEASE] == 1);
}

/* A glitch shorter than the stable time is ignored. */
static void short_glitch_ignored(void)
{
    setup(0, 0);
    feed(OK, BTN_STABLE_SAMPLES - 1);
    feed(0, 20);
    CHECK(counts[BTN_OK][BTN_EV_PRESS] == 0);
}

/* LONG once at BTN_LONG_MS, however long the hold; no repeat without the mask. */
static void long_press_once(void)
{
    setup(0, 0);
    feed(OK, BTN_STABLE_SAMPLES);                 /* PRESS */
    feed(OK, BTN_LONG_MS / BTN_POLL_MS - 1);
    CHECK(counts[BTN_OK][BTN_EV_LONG] == 0);
    feed(OK, 1);
    CHECK(counts[BTN_OK][BTN_EV_LONG] == 1);
    feed(OK, 1000);                               /* 5 more seconds */
    CHECK(counts[BTN_OK][BTN_EV_LONG] == 1);
    CHECK(counts[BTN_OK][BTN_EV_REPEAT] == 0);
}

/* UP repeats after 500 ms then every 100 ms; ON/OFF never repeats. */
static void auto_repeat(void)
{
    setup(0, UP | DOWN);
    feed(UP | ON, BTN_STABLE_SAMPLES);
    feed(UP | ON, 1000 / BTN_POLL_MS);            /* held 1 s after the press */
    CHECK(counts[BTN_UP][BTN_EV_PRESS] == 1);
    CHECK(counts[BTN_UP][BTN_EV_REPEAT] == 6);    /* 500, 600 ... 1000 ms */
    CHECK(counts[BTN_ONOFF][BTN_EV_REPEAT] == 0);
    CHECK(counts[BTN_ONOFF][BTN_EV_PRESS] == 1);
}

/* Held at startup: nothing until released, then a new press works. */
static void held_at_startup_locked(void)
{
    setup(ON, 0);
    feed(ON, 1000);                               /* held 5 s */
    feed(0, 20);                                  /* released */
    for (int t = 0; t < 4; t++)
        CHECK(counts[BTN_ONOFF][t] == 0);
    feed(ON, BTN_STABLE_SAMPLES);
    CHECK(counts[BTN_ONOFF][BTN_EV_PRESS] == 1);
}

/* More events than room: capped, no overflow. */
static void events_capped(void)
{
    setup(0, 0);
    for (int k = 0; k < (int)BTN_STABLE_SAMPLES - 1; k++) {
        btn_event_t ev[2];
        (void)debounce_step(&d, ON | OK | UP | DOWN, BTN_POLL_MS, ev, 2);
    }
    btn_event_t ev[2];
    CHECK(debounce_step(&d, ON | OK | UP | DOWN, BTN_POLL_MS, ev, 2) == 2);
}

int main(void)
{
    bounce_gives_one_event();
    short_glitch_ignored();
    long_press_once();
    auto_repeat();
    held_at_startup_locked();
    events_capped();
    return failures;
}
