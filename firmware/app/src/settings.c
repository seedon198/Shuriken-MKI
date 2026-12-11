#include "app/settings.h"

static settings_t s = {
    .tx_unlocked   = false,
    .backlight_pct = 50,
    .led_pct       = 30,
    .region        = REGION_IN865,
};

settings_t *settings(void) { return &s; }

void settings_init(void)
{
    /* Persistent fields would load from NVS on hardware here. tx_unlocked always starts off. */
    s.tx_unlocked = false;
}

const char *settings_region_name(region_t r)
{
    switch (r) {
        case REGION_IN865: return "IN865";
        case REGION_EU868: return "EU868";
        case REGION_US915: return "US915";
        default:           return "?";
    }
}
