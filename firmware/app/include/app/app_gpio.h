/*
 * SHURIKEN Mk.I - GPIO tools app (ticket #20). Header pads H1-H4, 5 V pad, I2C scan.
 */
#ifndef SHURIKEN_APP_GPIO_H
#define SHURIKEN_APP_GPIO_H

#include "board.h"
#include "lvgl.h"

void app_gpio_open(lv_obj_t *body, board_t *board);
bool app_gpio_handle_key(board_key_t k);  /* true = consumed; false lets ui go home */
const char *app_gpio_footer(void);

#endif
