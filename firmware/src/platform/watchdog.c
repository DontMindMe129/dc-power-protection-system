#include "watchdog.h"

#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"

#include "iwdg.h" /* hiwdg (CubeMX) */

#define ALL_CLIENTS ((1u << WD_CLIENT_COUNT) - 1u)

static uint32_t s_alive;   /* bit n set = client n checked in */

void watchdog_checkin(wd_client_t client)
{
    /* |= is read-modify-write: two tasks could interleave and lose a bit. */
    taskENTER_CRITICAL();
    s_alive |= 1u << client;
    taskEXIT_CRITICAL();
}

static void watchdog_task(void *arg)
{
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        xTaskDelayUntil(&last_wake, pdMS_TO_TICKS(WD_POLL_MS));

        taskENTER_CRITICAL();
        uint32_t alive = s_alive;
        if (alive == ALL_CLIENTS)
            s_alive = 0u;
        taskEXIT_CRITICAL();

        if (alive == ALL_CLIENTS)
            HAL_IWDG_Refresh(&hiwdg);
    }
}

void watchdog_start(void)
{
    /* Stop the IWDG while the core is halted by the debugger, so a
     * breakpoint does not reset the board. No effect without a debugger. */
    __HAL_DBGMCU_FREEZE_IWDG();

    /* Lowest application priority: if anything above starves it, the IWDG
     * resets the board. */
    BaseType_t ok = xTaskCreate(watchdog_task, "wdog", configMINIMAL_STACK_SIZE,
                                NULL, tskIDLE_PRIORITY + 1, NULL);
    configASSERT(ok == pdPASS);
}
