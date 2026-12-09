#ifndef APP_MAIN_H
#define APP_MAIN_H

/*
 * Application entry point, called once from main() after CubeMX has
 * initialised the clock and peripherals. Creates the RTOS objects and starts
 * the scheduler; never returns.
 */
void app_start(void);

#endif /* APP_MAIN_H */
