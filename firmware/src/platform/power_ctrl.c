#include "power_ctrl.h"

#include "main.h" /* MCU_ENABLE_Pin / MCU_ENABLE_GPIO_Port from CubeMX */

/*
 * BSRR/BRR are write-only "set/reset these bits" registers: one store changes
 * only our pin, with no read-modify-write of ODR. So a call can never be torn
 * by an interrupt, and an ISR and a task can both use this module safely
 * without a lock. That is what makes power_ctrl_disable() ISR-safe.
 */

void power_ctrl_enable(void)
{
    MCU_ENABLE_GPIO_Port->BSRR = MCU_ENABLE_Pin;
}

void power_ctrl_disable(void)
{
    MCU_ENABLE_GPIO_Port->BRR = MCU_ENABLE_Pin;
}

bool power_ctrl_is_enabled(void)
{
    return (MCU_ENABLE_GPIO_Port->ODR & MCU_ENABLE_Pin) != 0u;
}
