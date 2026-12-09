#include "fatal.h"

#include "FreeRTOS.h"

#include "main.h"        /* IWDG register (CMSIS) */
#include "power_ctrl.h"

/* For the debugger: where the last fatal error came from. */
static volatile const char *s_fatal_where;
static volatile int s_fatal_line;

void fatal_error(const char *where, int line)
{
    /* Safe state first: the firmware can no longer be trusted to protect the
     * load. One store to BRR, works from any context. */
    power_ctrl_disable();

    s_fatal_where = where;
    s_fatal_line = line;

    /*
     * Make sure the reset comes. Normally the IWDG already runs
     * (MX_IWDG_Init). Error_Handler can be called earlier, e.g. a clock
     * failure in SystemClock_Config: 0xCCCC starts the IWDG with its reset
     * values (/4, reload 4095 -> ~0.27..0.55 s). Writing it again while it
     * runs changes nothing.
     */
    IWDG->KR = 0xCCCCu;

    /*
     * Masks priorities 5..15 only (BASEPRI). Emergency ISRs at 0..4 still
     * run, so the hardware fault paths keep forcing the load OFF.
     * (From a fault handler they cannot preempt anyway; harmless.)
     */
    portDISABLE_INTERRUPTS();

    for (;;) {
    }
}
