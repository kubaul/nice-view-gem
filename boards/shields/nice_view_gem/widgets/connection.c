#include <zephyr/kernel.h>
#include <stdio.h>
#include "connection.h"
#include "output.h"
#include "../assets/custom_fonts.h"

// Top row: BLE profile number on the left, the gem connection badge on the right

#define PROFILE_X 0
#define PROFILE_Y 1
#define PROFILE_WIDTH 24

void draw_connection_status(lv_obj_t *canvas, const struct status_state *state) {
    if (state->selected_endpoint.transport != ZMK_TRANSPORT_USB) {
        char text[4] = {};
        snprintf(text, sizeof(text), "%d", (state->active_profile_index + 1) % 100);

        lv_draw_label_dsc_t label_dsc;
        init_label_dsc(&label_dsc, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_LEFT);
        lv_canvas_draw_text(canvas, PROFILE_X, PROFILE_Y, PROFILE_WIDTH, &label_dsc, text);
    }

    draw_output_symbol(canvas, state);
}
