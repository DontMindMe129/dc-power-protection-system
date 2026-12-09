/*
 * Fixed-point number to text. Everything else uses snprintf directly
 * (newlib-nano has no %f, so values in thousandths go through this helper).
 */
#ifndef FMT_H
#define FMT_H

#include <stddef.h>
#include <stdint.h>

/*
 * Value in thousandths (mV, mA) printed with `decimals` digits (0..3),
 * rounded half away from zero: 12034, 2 -> "12.03"; -4, 2 -> "0.00".
 * Same return value as snprintf. Pad for columns with "%6s" at the caller.
 */
int fmt_milli(char *dst, size_t size, int32_t milli, unsigned decimals);

#endif /* FMT_H */
