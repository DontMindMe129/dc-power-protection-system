/*
 * uart_log: debug/test log on USART1 (PA9 TX, 115200 8N1), SW Spec 10.
 *
 *   any task --uart_log_printf()--> stream buffer --log task--> DMA --> TX
 *
 * uart_log_printf() never waits: it formats into the caller's stack, then
 * copies the whole line into the buffer or drops it if there is no room
 * (counted, reported later). A slow or overloaded log can therefore never
 * delay protection (SW Spec 10: log overload must not delay protection).
 *
 * Task context only, not from ISRs. Callers need ~400 B extra stack for
 * vsnprintf (newlib-nano).
 */
#ifndef UART_LOG_H
#define UART_LOG_H

/* Creates the buffer and the log task. Call from app_start(). */
void uart_log_start(void);

/* One line, "[ticks] text\r\n" is added. Lines longer than ~90 chars are cut. */
void uart_log_printf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

#endif /* UART_LOG_H */
