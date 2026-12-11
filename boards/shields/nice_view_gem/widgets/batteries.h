#pragma once

#include <lvgl.h>
#include "util.h"

struct batteries_status_state {
    uint8_t central;
    uint8_t peripheral;
    bool charging;
};

void draw_batteries_status(lv_obj_t *canvas, const struct status_state *state);
