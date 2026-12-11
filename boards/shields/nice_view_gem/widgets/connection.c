#include <zephyr/kernel.h>
#include <stdio.h>
#include "connection.h"
#include "icons.h"
#include "../assets/custom_fonts.h"

// Top row: transport icon, BLE profile number and a host link indicator

#define TRANSPORT_ICON_X 1
#define TRANSPORT_ICON_Y 3
#define PROFILE_X 10
#define PROFILE_Y 1
#define PROFILE_WIDTH 24
#define LINK_ICON_X 55
#define LINK_ICON_Y 5

static const struct mini_icon *link_icon(const struct status_state *state) {
    if (state->selected_endpoint.transport == ZMK_TRANSPORT_USB) {
        return &icon_link_on;
    }

    if (!state->active_profile_bonded) {
        return &icon_link_pairing;
    }

    return state->active_profile_connected ? &icon_link_on : &icon_link_off;
}

void draw_connection_status(lv_obj_t *canvas, const struct status_state *state) {
    bool usb = state->selected_endpoint.transport == ZMK_TRANSPORT_USB;

    draw_mini_icon(canvas, TRANSPORT_ICON_X, TRANSPORT_ICON_Y, usb ? &icon_usb : &icon_bt,
                   LVGL_FOREGROUND);

    if (!usb) {
        char text[4] = {};
        snprintf(text, sizeof(text), "%d", (state->active_profile_index + 1) % 100);

        lv_draw_label_dsc_t label_dsc;
        init_label_dsc(&label_dsc, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_LEFT);
        lv_canvas_draw_text(canvas, PROFILE_X, PROFILE_Y, PROFILE_WIDTH, &label_dsc, text);
    }

    draw_mini_icon(canvas, LINK_ICON_X, LINK_ICON_Y, link_icon(state), LVGL_FOREGROUND);
}
