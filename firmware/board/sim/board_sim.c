/*
 * SHURIKEN Mk.I - desktop "mock board" (emulator target).
 *
 * Implements board.h against fixtures instead of real chips. Input is injected by the
 * SDL main loop (keyboard -> board_sim_push_key); power values mirror fixtures/board_sim.json.
 * Radio ops will be added here, reading their own fixtures, as each app ticket lands.
 */
#include "board.h"

#include <stdlib.h>
#include <sys/time.h>

struct board {
    board_key_t key;
    uint64_t    t0_ms;
    board_pin_mode_t gpio_mode[4];
    bool             gpio_level[4];
    bool             five_v;
};

static uint64_t now_ms(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000u + tv.tv_usec / 1000u;
}

board_t *board_init(void)
{
    board_t *b = calloc(1, sizeof(*b));
    if (!b) return NULL;
    b->key = BOARD_KEY_NONE;
    b->t0_ms = now_ms();
    return b;
}

void board_deinit(board_t *b) { free(b); }

board_key_t board_poll_key(board_t *b) { return b ? b->key : BOARD_KEY_NONE; }

board_power_t board_power(board_t *b)
{
    (void)b;
    /* Mirrors fixtures/board_sim.json. */
    board_power_t p = { .battery_pct = 72, .battery_volts = 3.91f,
                        .usb_present = true, .charging = true };
    return p;
}

uint32_t board_millis(board_t *b) { return b ? (uint32_t)(now_ms() - b->t0_ms) : 0; }

const char *board_name(board_t *b) { (void)b; return "sim"; }

/* Sim-only hook, called by the SDL main loop to inject keyboard input. Not part of board.h. */
void board_sim_push_key(board_t *b, board_key_t key)
{
    if (b) b->key = key;
}

/* ---- Storage: a small mock SD tree under /shuriken ------------------------- */
#include <string.h>

typedef struct { const char *path; board_file_t entries[6]; int n; } mock_dir_t;
static const mock_dir_t MOCK_FS[] = {
    { "/shuriken", {
        { "subghz", 0, true }, { "nfc", 0, true }, { "ir", 0, true },
        { "readme.txt", 142, false } }, 4 },
    { "/shuriken/subghz", {
        { "garage_01.sub", 2310, false }, { "doorbell.sub", 1870, false } }, 2 },
    { "/shuriken/nfc", { { "ntag215_dump.bin", 540, false } }, 1 },
    { "/shuriken/ir", { { "tv_samsung.ir", 980, false }, { "ac_daikin.ir", 1240, false } }, 2 },
};

int board_fs_list(board_t *b, const char *path, board_file_t *out, int max)
{
    (void)b;
    for (unsigned i = 0; i < sizeof(MOCK_FS) / sizeof(MOCK_FS[0]); i++) {
        if (strcmp(MOCK_FS[i].path, path) == 0) {
            int n = MOCK_FS[i].n < max ? MOCK_FS[i].n : max;
            for (int j = 0; j < n; j++) out[j] = MOCK_FS[i].entries[j];
            return n;
        }
    }
    return -1;
}

/* ---- GPIO header tools ---------------------------------------------------- */
board_pin_mode_t board_gpio_mode(board_t *b, int idx)
{
    return (b && idx >= 0 && idx < 4) ? b->gpio_mode[idx] : BOARD_PIN_IN;
}
void board_gpio_set_mode(board_t *b, int idx, board_pin_mode_t m)
{
    if (b && idx >= 0 && idx < 4) b->gpio_mode[idx] = m;
}
bool board_gpio_level(board_t *b, int idx)
{
    return (b && idx >= 0 && idx < 4) ? b->gpio_level[idx] : false;
}
void board_gpio_set_level(board_t *b, int idx, bool high)
{
    if (b && idx >= 0 && idx < 4) b->gpio_level[idx] = high;
}

bool board_5v_enabled(board_t *b) { return b ? b->five_v : false; }
void board_5v_set(board_t *b, bool on) { if (b) b->five_v = on; }

int board_i2c_scan(board_t *b, uint8_t *out, int max)
{
    (void)b;
    /* The known on-board I2C devices (TCA9555, MAX17048). */
    static const uint8_t found[] = { 0x20, 0x36 };
    int n = (int)(sizeof(found)) < max ? (int)sizeof(found) : max;
    for (int i = 0; i < n; i++) out[i] = found[i];
    return n;
}

/* ---- Sub-GHz synthetic spectrum ------------------------------------------- */
/* 433 path: base 433.05 MHz, 50 kHz/bin. 868 path: base 868.0 MHz, 150 kHz/bin. */
uint32_t board_subghz_bin_khz(subghz_band_t band, int n)
{
    (void)n;
    return band == SUBGHZ_BAND_433 ? 50 : 150;
}

uint32_t board_subghz_sweep(board_t *b, subghz_band_t band, int8_t *out, int n)
{
    uint32_t t = board_millis(b) / 120; /* slow drift so the view looks live */
    /* A drifting "signal" peak, plus a fixed one, over a ~-96 dBm noise floor. */
    int peak_a = (band == SUBGHZ_BAND_433) ? 8  : 20;
    int peak_b = (int)(t % (uint32_t)n);
    for (int i = 0; i < n; i++) {
        int v = -96 + (int)((i * 2654435761u + t * 40503u) % 7) - 3; /* -99..-93 noise */
        int da = i - peak_a; if (da < 0) da = -da;
        int db = i - peak_b; if (db < 0) db = -db;
        if (da <= 2) v += (3 - da) * 16;  /* strong fixed peak */
        if (db <= 1) v += (2 - db) * 10;  /* weaker roaming peak */
        if (v > -20) v = -20;
        out[i] = (int8_t)v;
    }
    return band == SUBGHZ_BAND_433 ? 433050u : 868000u;
}
