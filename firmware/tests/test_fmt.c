#include "check.h"
#include "fmt.h"
#include <string.h>

static void expect(int32_t milli, unsigned decimals, const char *want)
{
    char buf[24];
    fmt_milli(buf, sizeof buf, milli, decimals);
    if (strcmp(buf, want) != 0)
        printf("fmt_milli(%ld, %u) = \"%s\", want \"%s\"\n",
               (long)milli, decimals, buf, want);
    CHECK(strcmp(buf, want) == 0);
}

int main(void)
{
    expect(12034, 2, "12.03");
    expect(12035, 2, "12.04");          /* rounds half up */
    expect(-4, 2, "0.00");              /* no "-0.00" */
    expect(-5, 2, "-0.01");
    expect(950, 2, "0.95");
    expect(5, 3, "0.005");
    expect(1500, 0, "2");
    expect(-1499, 0, "-1");
    expect(INT32_MIN, 3, "-2147483.648");
    expect(1950, 1, "2.0");

    /* Small buffer: truncated, terminated, returns the full length. */
    char small[4];
    CHECK(fmt_milli(small, sizeof small, 12034, 2) == 5);
    CHECK(strcmp(small, "12.") == 0);

    return failures;
}
