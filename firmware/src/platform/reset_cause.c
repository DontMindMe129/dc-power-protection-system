#include "reset_cause.h"

#include "main.h" /* HAL RCC macros */

static reset_cause_t s_cause = RESET_UNKNOWN;

reset_cause_t reset_cause_init(void)
{
    /*
     * On the F1 every internal reset also pulls the NRST pin low, so PINRST
     * is set together with IWDG/SFT/POR. Check it last: alone it really
     * means an external reset.
     */
    if (__HAL_RCC_GET_FLAG(RCC_FLAG_LPWRRST))
        s_cause = RESET_LOW_POWER;
    else if (__HAL_RCC_GET_FLAG(RCC_FLAG_WWDGRST))
        s_cause = RESET_WWDG;
    else if (__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST))
        s_cause = RESET_IWDG;
    else if (__HAL_RCC_GET_FLAG(RCC_FLAG_SFTRST))
        s_cause = RESET_SOFTWARE;
    else if (__HAL_RCC_GET_FLAG(RCC_FLAG_PORRST))
        s_cause = RESET_POWER_ON;
    else if (__HAL_RCC_GET_FLAG(RCC_FLAG_PINRST))
        s_cause = RESET_PIN;
    else
        s_cause = RESET_UNKNOWN;

    __HAL_RCC_CLEAR_RESET_FLAGS();   /* RMVF */
    return s_cause;
}

reset_cause_t reset_cause_get(void)
{
    return s_cause;
}

const char *reset_cause_name(reset_cause_t cause)
{
    switch (cause) {
    case RESET_LOW_POWER: return "LOW_POWER";
    case RESET_WWDG:      return "WWDG";
    case RESET_IWDG:      return "IWDG";
    case RESET_SOFTWARE:  return "SOFTWARE";
    case RESET_POWER_ON:  return "POWER_ON";
    case RESET_PIN:       return "PIN";
    default:              return "UNKNOWN";
    }
}
