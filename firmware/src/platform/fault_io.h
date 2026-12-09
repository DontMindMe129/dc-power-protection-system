/*
 * fault_io: the HW_OCP / POWER_GOOD interface (SW Spec 7).
 *
 *   PB12 OVERCURRENT_FAULT_STATUS  in,  HIGH = HW_OCP latch holds a fault
 *                                       EXTI rising edge
 *   PB14 POWER_GOOD_MCU            in,  HIGH = power path supply valid
 *                                       EXTI falling edge
 *   PB13 CLEAR_FAULT_REQUEST       out, HIGH = ask the latch to clear
 *
 * Emergency path: the EXTI ISR runs at NVIC priority 0, above
 * configMAX_SYSCALL_INTERRUPT_PRIORITY, so FreeRTOS never masks it and it
 * must not call any FreeRTOS API. It drops MCU_ENABLE and sets an event
 * bit; the core task collects the bits every 1 ms with take_events().
 *
 * GPIO and EXTI are set up by CubeMX (MX_GPIO_Init); no init here.
 */
#ifndef FAULT_IO_H
#define FAULT_IO_H

#include <stdbool.h>
#include <stdint.h>

#define FAULT_IO_EV_OCP     (1u << 0)   /* PB12 rising: HW_OCP tripped  */
#define FAULT_IO_EV_POWER   (1u << 1)   /* PB14 falling: power fault    */

/* Returns the events seen since the previous call and clears them.
 * Edges are sticky: a pulse shorter than 1 ms is not lost. */
uint32_t fault_io_take_events(void);

bool fault_io_ocp_latched(void);   /* PB12 level */
bool fault_io_power_good(void);    /* PB14 level */

/* CLEAR_FAULT_REQUEST level, driven from sm_out_t.clear_request. */
void fault_io_set_clear(bool high);

/*
 * The only way the core task turns the output ON: MCU_ENABLE goes HIGH only
 * if no fault event is pending. Returns false if one was (output stays OFF,
 * the event reaches the state machine next cycle).
 */
bool fault_io_enable_output(void);

#endif /* FAULT_IO_H */
