#include "app_main.h"

#include "FreeRTOS.h"
#include "task.h"

#include "core_task.h"
#include "display_task.h"
#include "fault_log_flash.h"
#include "reset_cause.h"
#include "status_led.h"
#include "ui_task.h"
#include "uart_log.h"
#include "watchdog.h"

/*
 * Heartbeat: LED PC13 blinks at 1 Hz while the scheduler runs.
 * Tasks: core, ui, display, log, watchdog, heartbeat.
 */

/* Incremented every 250 ms; watch it in the debugger. */
static volatile uint32_t s_heartbeat_count;

static void heartbeat_task(void *arg)
{
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        s_heartbeat_count++;
        if (s_heartbeat_count & 1u)     /* toggle every 500 ms: 1 Hz blink */
            status_led_toggle();
        watchdog_checkin(WD_CLIENT_HEARTBEAT);
        /* 250 ms: must stay below WD_CHECKIN_MAX_MS. */
        xTaskDelayUntil(&last_wake, pdMS_TO_TICKS(250));
    }
}

void app_start(void)
{
    /*
     * Hardware must be fully initialised before this point: once a FreeRTOS
     * object is created, interrupts at priority >= 5 stay masked until the
     * scheduler starts, so HAL_Delay() would hang here.
     */
    reset_cause_init();   /* first: read RCC_CSR before anything else */
    fault_log_init();     /* HW_OCP record, for Startup Checks */

    uart_log_start();     /* lines queue up until the scheduler runs */
    uart_log_printf("boot: reset=%s ocp_record=%d",
                    reset_cause_name(reset_cause_get()), fault_log_ocp_record());

    core_start();         /* protection loop, also starts the ADC */
    ui_start();
    display_start();

    BaseType_t ok = xTaskCreate(heartbeat_task, "heartbeat", 128, NULL,
                                tskIDLE_PRIORITY + 1, NULL);
    configASSERT(ok == pdPASS);

    /* The IWDG has been running since MX_IWDG_Init(): no long work before
     * the scheduler starts. */
    watchdog_start();

    vTaskStartScheduler();

    /* Only reached if the idle task could not be created (heap too small). */
    configASSERT(0);
}
