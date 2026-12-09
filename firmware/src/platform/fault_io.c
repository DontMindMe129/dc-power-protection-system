#include "fault_io.h"

#include "main.h"        /* pin names (CubeMX) */
#include "fault_log_flash.h"
#include "power_ctrl.h"

/* Set by the priority-0 ISR, taken by the core task. */
static volatile uint32_t s_events;

/*
 * Overrides the weak HAL callback. Called from EXTI15_10_IRQHandler
 * (stm32f1xx_it.c) once per pending pin. Buttons are polled, so these are
 * the only EXTI lines in use.
 */
void HAL_GPIO_EXTI_Callback(uint16_t pin)
{
    /* Safe state first, before anything else (SW Spec 7). */
    power_ctrl_disable();

    if (pin == OVERCURRENT_FAULT_STATUS_Pin) {
        s_events |= FAULT_IO_EV_OCP;
        /* SW Spec 7: persist "HW_OCP held" right here, before any reset can
         * lose it. Only if the latch really holds: a noise edge with PB12
         * already LOW must not leave a FAULT that survives power cycles. */
        if (fault_io_ocp_latched())
            fault_log_write_ocp_from_isr();
    } else if (pin == POWER_GOOD_MCU_Pin) {
        s_events |= FAULT_IO_EV_POWER;
    }
}

/*
 * HSE failed (CSS, enabled in SystemClock_Config). Called from NMI_Handler,
 * which then spins forever (CubeMX code): the IWDG resets the board and
 * reset_cause reports IWDG. Only job here: output OFF before that.
 */
void HAL_RCC_CSSCallback(void)
{
    power_ctrl_disable();
}

bool fault_io_enable_output(void)
{
    /*
     * The core task decided ON from events it took up to 1 ms ago. If a
     * fault ISR ran since then, it already forced the output OFF and left an
     * event: turning ON now would undo it. Check and enable with every
     * interrupt masked (PRIMASK, also priority 0), so no ISR fits between.
     * A fault arriving after this runs as soon as interrupts are back.
     */
    bool ok;
    __disable_irq();
    ok = (s_events == 0u);
    if (ok)
        power_ctrl_enable();
    __enable_irq();
    return ok;
}

uint32_t fault_io_take_events(void)
{
    /*
     * Read and clear in one atomic step. taskENTER_CRITICAL() would not
     * help: it masks priorities 5..15 only, and this ISR is priority 0.
     * __atomic_exchange_n compiles to LDREX/STREX: if the ISR runs between
     * them, the STREX fails and the loop retries, so no event is lost.
     */
    return __atomic_exchange_n(&s_events, 0u, __ATOMIC_SEQ_CST);
}

bool fault_io_ocp_latched(void)
{
    return (OVERCURRENT_FAULT_STATUS_GPIO_Port->IDR & OVERCURRENT_FAULT_STATUS_Pin) != 0u;
}

bool fault_io_power_good(void)
{
    return (POWER_GOOD_MCU_GPIO_Port->IDR & POWER_GOOD_MCU_Pin) != 0u;
}

void fault_io_set_clear(bool high)
{
    /* BSRR/BRR: one store, no read-modify-write (see power_ctrl.c). */
    if (high)
        CLEAR_FAULT_REQUEST_GPIO_Port->BSRR = CLEAR_FAULT_REQUEST_Pin;
    else
        CLEAR_FAULT_REQUEST_GPIO_Port->BRR = CLEAR_FAULT_REQUEST_Pin;
}
