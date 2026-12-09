#include "check.h"
#include "config.h"

int main(void)
{
    protection_config_t c;

    /* Every built-in profile must pass its own validation. */
    for (int p = 0; p < 3; p++) {
        config_load_profile(&c, (profile_t)p);
        CHECK(config_validate(&c) == CFG_OK);
    }

    /* Warning current above the 950 mA continuous limit. */
    config_default(&c);
    c.i_warn_ma = 1000;
    CHECK(config_validate(&c) == CFG_ERR_I_RANGE);

    /* OV trip at/above hardware OVP is rejected. */
    config_default(&c);
    c.vin_ov_trip_mv = 16000;
    CHECK(config_validate(&c) == CFG_ERR_VIN_RANGE);

    /* V_drop warn/trip gap below 200 mV. */
    config_default(&c);
    c.vdrop_warn_mv = 300;
    c.vdrop_trip_mv = 450;
    CHECK(config_validate(&c) == CFG_ERR_VDROP_ORDER);

    return failures;
}
