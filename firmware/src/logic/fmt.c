#include "fmt.h"

#include <stdio.h>

int fmt_milli(char *dst, size_t size, int32_t milli, unsigned decimals)
{
    static const int32_t unit[4] = { 1000, 100, 10, 1 };
    if (decimals > 3u) {
        decimals = 3u;
    }
    int64_t mag = (milli < 0) ? -(int64_t)milli : milli;
    mag = (mag + unit[decimals] / 2) / unit[decimals];   /* in 10^-decimals */
    const char *sign = (milli < 0 && mag != 0) ? "-" : "";

    if (decimals == 0u) {
        return snprintf(dst, size, "%s%ld", sign, (long)mag);
    }
    const int64_t scale = 1000 / unit[decimals];
    return snprintf(dst, size, "%s%ld.%0*ld", sign, (long)(mag / scale),
                    (int)decimals, (long)(mag % scale));
}
