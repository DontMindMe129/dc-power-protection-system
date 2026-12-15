/*
 * oled_ssd1315: 0.96" 128x64 OLED (SSD1315, SSD1306-compatible) on I2C1
 * (PB6 SCL, PB7 SDA, 400 kHz), 7-bit address 0x3C.
 *
 * Drawing goes to a 1 KB RAM framebuffer; oled_flush() sends it in one DMA
 * transfer (~23 ms at 400 kHz) while the calling task sleeps.
 * Text grid: 6x8 px cells (5x7 glyph + 1 px gap) = 21 columns x 8 rows.
 *
 * One task only (the display task): the framebuffer and the I2C bus are
 * not shared.
 */
#ifndef OLED_SSD1315_H
#define OLED_SSD1315_H

#include <stdbool.h>
#include <stdint.h>

#define OLED_COLS  21u
#define OLED_ROWS  8u

/* Task context, ~20 ms + one flush. Frees the I2C bus, then sends the init
 * sequence. false: no ACK (not connected?). Call again after any failure. */
bool oled_init(void);

void oled_clear(void);

/* Writes s at text cell (col, row); stops at the right edge. Characters
 * outside 0x20..0x7E print as '?'. inverted: white background row style. */
void oled_text(uint8_t col, uint8_t row, const char *s, bool inverted);

/* Task context. Sends the framebuffer; false on I2C error or timeout. */
bool oled_flush(void);

#endif /* OLED_SSD1315_H */
