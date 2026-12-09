/*
 * power_ctrl: the MCU_ENABLE output (PA8) that allows the load switch to turn on.
 *
 * MCU_ENABLE is only one input of the hardware AND: the load is ON only if
 * MCU_ENABLE is HIGH *and* the hardware protection allows it. LOW always wins.
 *
 * Ownership rule (SW Spec, firmware-decisions):
 *   - power_ctrl_enable():  Control task only. It is the single place that
 *                           decides the load may turn on.
 *   - power_ctrl_disable(): anyone, any context (task, any ISR including the
 *                           priority-0 emergency ISRs, fatal error hooks).
 */
#ifndef POWER_CTRL_H
#define POWER_CTRL_H

#include <stdbool.h>

void power_ctrl_enable(void);
void power_ctrl_disable(void);

/* What the MCU is commanding (output latch), not whether the load is really ON. */
bool power_ctrl_is_enabled(void);

#endif /* POWER_CTRL_H */
