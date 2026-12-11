#pragma once

#include <lvgl.h>

/*
 * Tiny 1-bit icons described as ASCII art: 'X' is a lit pixel, anything else
 * is left untouched. Kept as strings so the artwork stays readable in code.
 */
struct mini_icon {
    uint8_t height;
    const char *const *rows;
};

extern const struct mini_icon icon_bt;
extern const struct mini_icon icon_usb;
extern const struct mini_icon icon_link_on;
extern const struct mini_icon icon_link_off;
extern const struct mini_icon icon_link_pairing;
extern const struct mini_icon icon_bolt;

void draw_mini_icon(lv_obj_t *canvas, int x, int y, const struct mini_icon *icon, lv_color_t color);
