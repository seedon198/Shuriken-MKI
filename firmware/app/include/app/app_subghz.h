/*
 * SHURIKEN Mk.I - Sub-GHz app (ticket #13). Live RSSI spectrum across the 433 / 868 bands.
 * Template for the radio apps: UI + flow against the board HAL, which serves mocked data in the
 * emulator and the real CC1101 on hardware.
 */
#ifndef SHURIKEN_APP_SUBGHZ_H
#define SHURIKEN_APP_SUBGHZ_H

#include "board.h"
#include "lvgl.h"

void app_subghz_open(lv_obj_t *body, board_t *board);
bool app_subghz_handle_key(board_key_t k);
void app_subghz_tick(void);
const char *app_subghz_footer(void);

#endif
