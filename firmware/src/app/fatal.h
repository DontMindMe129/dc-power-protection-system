/*
 * fatal: the one way every unrecoverable error ends.
 *
 * Policy (decided 2026-12-08): output OFF, then let the IWDG reset the board.
 * After the reset: output OFF, Startup Checks run again, reset_cause = IWDG.
 *
 * Callers: FreeRTOS assert / stack overflow / malloc hooks, HardFault and the
 * other fault handlers, CubeMX Error_Handler (a HAL init or clock failure).
 */
#ifndef FATAL_H
#define FATAL_H

/* where: file name, task name or handler name; line: line or a negative code.
 * Kept in RAM for the debugger until the reset. */
void fatal_error(const char *where, int line) __attribute__((noreturn));

#endif /* FATAL_H */
