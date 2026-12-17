#include "board_cal.h"

#include <stddef.h>

#include "main.h" /* HAL_GetUIDwx */
#include "uart_log.h"

/*
 * How to calibrate a board (SW Spec 3): run verification/calibration/calibrate.py,
 * which guides the measurements and prints the table row, then flash once.
 *
 * The same by hand: work on the 1 Hz "meas" log line,
 * average about 10 lines per point, DMM as reference. Each formula expects
 * readings taken while that channel still has gain 1000000 and offset 0.
 *
 *  1. Boot: the log says "cal: DEFAULT uid ...". Add a table row with that
 *     UID and the default numbers of the template row.
 *  2. vrefint_mv = 1200 * (3V3 rail on the DMM) / (logged vdd). Rebuild, flash.
 *  3. V_in, output OFF, 6 V and 14 V at the input connector:
 *        gain_ppm  = 1000000 * (ref2 - ref1) / (log2 - log1)
 *        offset_mv = ref1 - log1 * gain_ppm / 1000000
 *     Rebuild, flash.
 *  4. V_load, output ON, light load, same formula, DMM at the load connector.
 *     If it trips on VDROP, use the ELECTRONIC profile (700 mV) for this step.
 *  5. I_load, output ON, 0.2 A and 0.8 A (ammeter in series). Never use 0 A:
 *     the INA180 output cannot reach 0 V. 0.8 A stays below the 0.95 A
 *     warning even with the uncalibrated error.
 *  6. Rebuild, flash, then check points in between against PR-PERF-04..07.
 */
typedef struct {
    uint32_t      uid[3];
    const char   *name;
    measure_cal_t cal;
} board_t;

static const board_t boards[] = {
    /* Template, matches no MCU: copy it for each board. */
    { { 0x00000000u, 0x00000000u, 0x00000000u }, "template",
      { .vrefint_mv     = 1200,
        .vin_gain_ppm   = 1000000, .vin_offset_mv   = 0,
        .vload_gain_ppm = 1000000, .vload_offset_mv = 0,
        .i_gain_ppm     = 1000000, .i_offset_ma     = 0 } },
};

void board_cal_load(measure_cal_t *cal)
{
    const uint32_t uid[3] = { HAL_GetUIDw0(), HAL_GetUIDw1(), HAL_GetUIDw2() };

    for (size_t i = 0; i < sizeof boards / sizeof boards[0]; i++) {
        const board_t *b = &boards[i];
        if (b->uid[0] == uid[0] && b->uid[1] == uid[1] && b->uid[2] == uid[2]) {
            *cal = b->cal;
            uart_log_printf("cal: %s", b->name);
            return;
        }
    }
    measure_cal_default(cal);
    uart_log_printf("cal: DEFAULT uid 0x%08lx 0x%08lx 0x%08lx", (unsigned long)uid[0],
                    (unsigned long)uid[1], (unsigned long)uid[2]);
}
