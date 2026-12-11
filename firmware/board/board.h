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

/* ---- Storage (Files app) -------------------------------------------------- */
typedef struct {
    char     name[32];
    uint32_t size;    /* bytes; 0 for a directory */
    bool     is_dir;
} board_file_t;

/* List one directory. Returns the entry count (<= max), or -1 if the path is unknown. */
int board_fs_list(board_t *b, const char *path, board_file_t *out, int max);

/* ---- GPIO header tools (GPIO app) ----------------------------------------- */
/* idx 0..3 -> header pads H1..H4 (board IO40/41/42/47). */
typedef enum { BOARD_PIN_IN, BOARD_PIN_OUT } board_pin_mode_t;

board_pin_mode_t board_gpio_mode(board_t *b, int idx);
void             board_gpio_set_mode(board_t *b, int idx, board_pin_mode_t m);
bool             board_gpio_level(board_t *b, int idx);        /* read (IN) or latched (OUT) */
void             board_gpio_set_level(board_t *b, int idx, bool high);

bool board_5v_enabled(board_t *b);         /* the switchable 5 V boost pad */
void board_5v_set(board_t *b, bool on);

/* Scan the user-pad I2C bus. Writes found 7-bit addresses to out; returns the count. */
int  board_i2c_scan(board_t *b, uint8_t *out, int max);

/* ---- Sub-GHz (CC1101) spectrum (Sub-GHz app) ------------------------------ */
typedef enum { SUBGHZ_BAND_433, SUBGHZ_BAND_868 } subghz_band_t;

/* Fill out[n] with RSSI (dBm, negative) across an n-bin sweep of the band. On hardware this
 * sets the PE4259 band switch, then steps the CC1101 frequency reading RSSI; in the sim it
 * returns a synthetic spectrum. Returns the band's base frequency in kHz (bin 0). */
uint32_t board_subghz_sweep(board_t *b, subghz_band_t band, int8_t *out, int n);

/* kHz per bin, for labelling the peak frequency. */
uint32_t board_subghz_bin_khz(subghz_band_t band, int n);

/* ---- 2.4 GHz (nRF24) channel scanner (2.4 GHz app) ------------------------ */
/* Fill occ[n] with per-bin occupancy 0..100 (hit density) across 2400..2525 MHz. Returns n. */
int board_nrf_scan(board_t *b, uint8_t *occ, int n);

/* ---- NFC (ST25R3916) poll (NFC app) --------------------------------------- */
typedef struct {
    bool     present;
    char     type[8];   /* "NFC-A" etc. */
    char     uid[30];   /* hex, colon-separated */
    uint16_t atqa;
    uint8_t  sak;
    uint8_t  amp;       /* field-on amplitude (diagnostics), arbitrary units */
    uint8_t  phase;     /* field-on phase */
} board_nfc_tag_t;
void board_nfc_poll(board_t *b, board_nfc_tag_t *out);

/* ---- LoRa (SX1262) link (LoRa app) ---------------------------------------- */
typedef struct {
    int16_t  last_rssi; /* dBm */
    int8_t   last_snr;  /* dB */
    uint32_t rx_count;
    uint32_t tx_count;
} board_lora_t;
void board_lora_status(board_t *b, board_lora_t *out);
void board_lora_tx_test(board_t *b);   /* send one test packet (increments tx_count) */

/* ---- IR (IR app) ---------------------------------------------------------- */
typedef struct { char proto[8]; uint16_t addr; uint16_t cmd; } board_ir_code_t;
int board_ir_captures(board_t *b, board_ir_code_t *out, int max);

/* ---- Wi-Fi (deauth app) --------------------------------------------------- */
typedef struct { char ssid[24]; uint8_t ch; int8_t rssi; } board_ap_t;
int board_wifi_scan(board_t *b, board_ap_t *out, int max);

#ifdef __cplusplus
}
#endif
#endif /* SHURIKEN_BOARD_H */
