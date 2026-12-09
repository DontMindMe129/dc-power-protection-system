/*
 * display_task: draws the operating screen from core_get_status() every
 * DISPLAY_PERIOD_MS (SW Spec 8.2: refresh <= 200 ms).
 *
 * The OLED being absent or failing never stops the task: it keeps checking
 * in with the watchdog and retries the init every DISPLAY_RETRY_MS.
 */
#ifndef DISPLAY_TASK_H
#define DISPLAY_TASK_H

#define DISPLAY_PERIOD_MS   100u
#define DISPLAY_RETRY_MS    1000u
#define DISPLAY_RESULT_MS   3000u   /* how long a command result stays on row 7 */

void display_start(void);

#endif /* DISPLAY_TASK_H */
