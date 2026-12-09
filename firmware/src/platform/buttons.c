#include "buttons.h"

#include "debounce.h" /* btn_id_t */
#include "main.h"     /* pin names (CubeMX) */

uint8_t buttons_read_raw(void)
{
    /* All four are on GPIOA: one IDR read gives a consistent snapshot. */
    const uint32_t idr = GPIOA->IDR;
    uint8_t pressed = 0;

    if (!(idr & BTN_ON_OFF_Pin))  pressed |= 1u << BTN_ONOFF;
    if (!(idr & BTN_MENU_OK_Pin)) pressed |= 1u << BTN_OK;
    if (!(idr & BTN_UP_Pin))      pressed |= 1u << BTN_UP;
    if (!(idr & BTN_DOWN_Pin))    pressed |= 1u << BTN_DOWN;

    return pressed;
}
