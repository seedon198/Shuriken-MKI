/*
 * SHURIKEN Mk.I - board / hardware-abstraction seam.
 *
 * Decision #2: UI + app logic sit ABOVE this interface. Two implementations:
 *   - board/esp32/  the real ESP32-S3 board (ESP-IDF drivers)   [added during bring-up]
 *   - board/sim/    a desktop "mock board" that serves fixtures  [used by the emulator]
 *
 * App code includes only this header and never touches a chip directly, so the same
 * app sources compile for both targets. Keep this interface free of ESP-IDF and LVGL types.
 */
#ifndef SHURIKEN_BOARD_H
#define SHURIKEN_BOARD_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Directional / action inputs. On hardware these come from the 5-way stick + OK on the
 * TCA9555 expander and BACK on IO0; in the sim they come from the keyboard. */
typedef enum {
    BOARD_KEY_NONE = 0,
    BOARD_KEY_UP,
    BOARD_KEY_DOWN,
    BOARD_KEY_LEFT,
    BOARD_KEY_RIGHT,
    BOARD_KEY_OK,     /* joystick centre / OK button */
    BOARD_KEY_BACK,
} board_key_t;

/* Power / charge state, read from the MAX17048 fuel gauge and BQ24074 on hardware. */
typedef struct {
    uint8_t battery_pct;   /* 0..100, state of charge */
    float   battery_volts; /* cell voltage */
    bool    usb_present;    /* PGOOD_N low on hardware */
    bool    charging;       /* CHG_N low on hardware */
} board_power_t;

/* One board instance. The sim and the real board each fill this in. */
typedef struct board board_t;

/* Lifecycle. */
board_t    *board_init(void);
void        board_deinit(board_t *b);

/* Input: returns the key currently asserted, or BOARD_KEY_NONE. Edge detection and
 * long-press handling live in the app's input layer, above this seam. */
board_key_t board_poll_key(board_t *b);

/* Power telemetry. */
board_power_t board_power(board_t *b);

/* Milliseconds since board_init(). Apps use this instead of a platform clock. */
uint32_t    board_millis(board_t *b);

/* Identity string for the about screen / logs, e.g. "sim" or "esp32-s3". */
const char *board_name(board_t *b);

#ifdef __cplusplus
}
#endif
#endif /* SHURIKEN_BOARD_H */
