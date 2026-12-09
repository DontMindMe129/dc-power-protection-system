#include "status_led.h"

#include "main.h" /* LED_HEARTBEAT_Pin / LED_HEARTBEAT_GPIO_Port from CubeMX */

void status_led_toggle(void)
{
    HAL_GPIO_TogglePin(LED_HEARTBEAT_GPIO_Port, LED_HEARTBEAT_Pin);
}
