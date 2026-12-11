/*
 * SHURIKEN Mk.I - settings model (ticket #21).
 *
 * Portable settings state. On hardware the persistent fields are backed by NVS (added with the
 * ESP32 board layer); in the emulator they live in RAM. `tx_unlocked` is DELIBERATELY never
 * persisted and resets to false on every boot (decision in the map Notes): it gates out-of-band
 * sub-GHz TX and Wi-Fi deauth, and must be a conscious per-session choice.
 */
#ifndef SHURIKEN_SETTINGS_H
#define SHURIKEN_SETTINGS_H

#include <stdbool.h>
#include <stdint.h>

typedef enum { REGION_IN865, REGION_EU868, REGION_US915, REGION_COUNT } region_t;

typedef struct {
    bool     tx_unlocked;   /* volatile: out-of-band TX + deauth; resets OFF each boot */
    uint8_t  backlight_pct; /* 10..60 (capped: see board note) */
    uint8_t  led_pct;       /* 0..30 */
    region_t region;
} settings_t;

settings_t *settings(void);         /* the single instance */
void        settings_init(void);    /* set boot defaults; tx_unlocked = false */
const char *settings_region_name(region_t r);

#endif /* SHURIKEN_SETTINGS_H */
