#include <zephyr/kernel.h>
#include <stdio.h>
#include <string.h>
#include "layer.h"
#include "../assets/custom_fonts.h"

// Middle section: bold layer name with one small mark per layer underneath

#define LAYER_NAME_Y 61
// 7 bold characters (9 px each) still fit the 68 px wide screen
#define LAYER_NAME_MAX_CHARS 7

#define LAYER_MARKS_Y 80
#define LAYER_MARK_WIDTH 6
#define LAYER_MARK_STEP 9
#define LAYER_MARKS_MAX 7

static void draw_layer_name(lv_obj_t *canvas, const struct status_state *state) {
    char text[16] = {};

    if (state->layer_label == NULL || state->layer_label[0] == '\0') {
        snprintf(text, sizeof(text), "LAYER %d", (int)state->layer_index);
    } else {
        strncpy(text, state->layer_label, sizeof(text) - 1);
    }
    text[LAYER_NAME_MAX_CHARS] = '\0';
    to_uppercase(text);

    lv_draw_label_dsc_t label_dsc;
    init_label_dsc(&label_dsc, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_CENTER);
    label_dsc.letter_space = 1;

    // Faux bold: the same text twice, one pixel apart. The 67 px box keeps it centered.
    int y = LAYER_NAME_Y + BUFFER_OFFSET_MIDDLE;
    lv_canvas_draw_text(canvas, 0, y, SCREEN_WIDTH - 1, &label_dsc, text);
    lv_canvas_draw_text(canvas, 1, y, SCREEN_WIDTH - 1, &label_dsc, text);
}

static void draw_layer_marks(lv_obj_t *canvas, const struct status_state *state) {
    int count = MIN(state->layer_count, LAYER_MARKS_MAX);
    if (count < 2) {
        return;
    }

    int total_width = count * LAYER_MARK_WIDTH + (count - 1) * (LAYER_MARK_STEP - LAYER_MARK_WIDTH);
    int x = (SCREEN_WIDTH - total_width) / 2;
    int y = LAYER_MARKS_Y + BUFFER_OFFSET_MIDDLE;

    for (int i = 0; i < count; i++) {
        if (i == state->layer_index) {
            fill_rect(canvas, x, y, LAYER_MARK_WIDTH, 2, LVGL_FOREGROUND);
        } else {
            fill_rect(canvas, x, y + 1, LAYER_MARK_WIDTH, 1, LVGL_FOREGROUND);
        }
        x += LAYER_MARK_STEP;
    }
}

void draw_layer_status(lv_obj_t *canvas, const struct status_state *state) {
    draw_layer_name(canvas, state);
    draw_layer_marks(canvas, state);
}
