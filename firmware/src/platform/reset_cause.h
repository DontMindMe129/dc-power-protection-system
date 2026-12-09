/*
 * reset_cause: why the MCU last reset, from the RCC_CSR flags.
 *
 * Diagnostics and log only (SW Spec 6.2): it never decides whether a fault
 * is cleared. The flags survive every reset except power-on, so they are
 * read once at boot and cleared with RMVF; otherwise the next boot would
 * still see this boot's cause.
 */
#ifndef RESET_CAUSE_H
#define RESET_CAUSE_H

typedef enum {
    RESET_UNKNOWN,
    RESET_LOW_POWER,   /* entered Standby/Stop illegally (not used here) */
    RESET_WWDG,
    RESET_IWDG,        /* a task hung, or fatal_stop() */
    RESET_SOFTWARE,    /* NVIC_SystemReset(), also debugger "reset" */
    RESET_POWER_ON,    /* power-on or brown-out */
    RESET_PIN          /* NRST pin only (reset button, ST-LINK) */
} reset_cause_t;

/* Call once, first thing in app_start(): reads, caches and clears. */
reset_cause_t reset_cause_init(void);

/* The cached value; valid after reset_cause_init(). */
reset_cause_t reset_cause_get(void);

const char *reset_cause_name(reset_cause_t cause);

#endif /* RESET_CAUSE_H */
