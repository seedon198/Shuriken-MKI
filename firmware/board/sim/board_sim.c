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
