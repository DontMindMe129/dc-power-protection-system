/*
 * board_cal: measured ADC calibration of each board, selected by the MCU's
 * unique ID. One firmware image fits every board, and a board can never run
 * with another board's values.
 */
#ifndef BOARD_CAL_H
#define BOARD_CAL_H

#include "measure.h"

/* Loads this board's values, or the datasheet defaults if it is not in the
 * table. Task context: logs which one, with the unique ID. */
void board_cal_load(measure_cal_t *cal);

#endif /* BOARD_CAL_H */
