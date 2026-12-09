/*
 * 5x7 ASCII font, printable characters 0x20..0x7E.
 * One glyph = 5 column bytes, bit 0 = top pixel (matches SSD13xx pages).
 */
#ifndef FONT5X7_H
#define FONT5X7_H

#include <stdint.h>

#define FONT_FIRST   0x20
#define FONT_LAST    0x7E
#define FONT_WIDTH   5

extern const uint8_t font5x7[FONT_LAST - FONT_FIRST + 1][FONT_WIDTH];

#endif /* FONT5X7_H */
