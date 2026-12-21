/*
 * load_pulse: program for the SPARE Blue Pill, not for the protection board.
 * Each press of RESET switches the test load on once, through the D4184 module:
 *
 *   PB0: 20 ms pulse, for HW_OCP and the firmware level trips
 *   PB1: 2 s pulse, for the firmware timed trips (never at 3 A)
 *
 * Connect one of them to the module's PWM pin, and GND to the module's
 * signal GND. Nothing happens at power-up or after flashing; the LED is on
 * during the 2 s pulse. PB0 and PB1 are unused on the protection board, so
 * flashing this there by mistake drives nothing.
 *
 * Build and flash: see README.md in this folder.
 */
#include "stm32f1xx.h"

#define START_DELAY_MS 1000u   /* lets the RESET button settle */
#define SHORT_MS       20u
#define LONG_MS        2000u

/* Called by the startup code. The 8 MHz internal clock is accurate enough. */
void SystemInit(void)
{
}

static void wait_ms(uint32_t ms)
{
    while (ms > 0u) {
        if ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) != 0u)
            ms--;
    }
}

int main(void)
{
    /* Only the RESET button fires. Power-up and debugger resets do not. */
    uint32_t cause = RCC->CSR;
    RCC->CSR |= RCC_CSR_RMVF;

    if ((cause & (RCC_CSR_PORRSTF | RCC_CSR_SFTRSTF)) == 0u) {
        RCC->APB2ENR |= RCC_APB2ENR_IOPBEN | RCC_APB2ENR_IOPCEN;
        (void)RCC->APB2ENR;                          /* clock needs two cycles */

        GPIOB->BSRR = GPIO_BSRR_BR0 | GPIO_BSRR_BR1;
        GPIOC->BSRR = GPIO_BSRR_BS13;                /* LED is active low */
        GPIOB->CRL = (GPIOB->CRL & ~0xFFu) | 0x22u;  /* push-pull, 2 MHz */
        GPIOC->CRH = (GPIOC->CRH & ~(0xFu << 20)) | (0x2u << 20);

        SysTick->LOAD = 8000u - 1u;                  /* 1 ms at 8 MHz */
        SysTick->VAL = 0u;
        SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

        wait_ms(START_DELAY_MS);
        GPIOC->BSRR = GPIO_BSRR_BR13;
        GPIOB->BSRR = GPIO_BSRR_BS0 | GPIO_BSRR_BS1;
        wait_ms(SHORT_MS);
        GPIOB->BSRR = GPIO_BSRR_BR0;
        wait_ms(LONG_MS - SHORT_MS);
        GPIOB->BSRR = GPIO_BSRR_BR1;
        GPIOC->BSRR = GPIO_BSRR_BS13;
    }

    for (;;)
        __WFI();
}
