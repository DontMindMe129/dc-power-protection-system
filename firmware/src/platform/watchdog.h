/*
 * watchdog: refreshes the IWDG only while every monitored task is alive.
 *
 * IWDG (CubeMX): LSI / 64, reload 625 -> timeout 40000 / f_LSI.
 * f_LSI is 30..60 kHz on the F103, so the timeout is 0.67..1.33 s.
 * Design for the worst case, 0.67 s.
 *
 * A low-priority watchdog task wakes every WD_POLL_MS. It refreshes the IWDG
 * only when every client has called watchdog_checkin() since the previous
 * refresh, then clears the marks. So the board resets if:
 *   - any client task hangs or stops looping,
 *   - higher-priority work starves the watchdog task itself,
 *   - interrupts stay masked (fatal_stop(), a stuck ISR).
 *
 * Rule for clients: check in at least every WD_CHECKIN_MAX_MS.
 */
#ifndef WATCHDOG_H
#define WATCHDOG_H

#define WD_POLL_MS          100u
#define WD_CHECKIN_MAX_MS   400u   /* + WD_POLL_MS < 0.67 s worst-case timeout */

/* One entry per monitored task. Add new tasks here. */
typedef enum {
    WD_CLIENT_HEARTBEAT,
    WD_CLIENT_CORE,
    WD_CLIENT_DISPLAY,
    WD_CLIENT_UI,
    WD_CLIENT_COUNT
} wd_client_t;

/* Creates the watchdog task. Call from app_start(), before the scheduler. */
void watchdog_start(void);

/* Task context only. "I am still looping." */
void watchdog_checkin(wd_client_t client);

#endif /* WATCHDOG_H */
