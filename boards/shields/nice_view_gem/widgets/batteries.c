#include <zephyr/kernel.h>
#include <stdio.h>
#include "batteries.h"

// Bottom section: left and right half batteries side by side, level underneath

#define HALF_WIDTH (SCREEN_WIDTH / 2)

#define BATTERY_X 4 // within its half
#define BATTERY_Y 130
#define BATTERY_WIDTH 23
#define BATTERY_HEIGHT 11
#define BATTERY_NUB_WIDTH 2
#define BATTERY_NUB_HEIGHT 5

#define BATTERY_CELLS 5
#define BATTERY_CELL_X 2 // relative to the battery outline
#define BATTERY_CELL_Y 2
#define BATTERY_CELL_WIDTH 3
#define BATTERY_CELL_HEIGHT 7
#define BATTERY_CELL_STEP 4

#define BOLT_X 10 // relative to the battery outline
#define BOLT_Y 3

// Charging bolt, 'X' is a lit pixel
static const char *const bolt_rows[] = {
    "..X",
    ".X.",
    "XXX",
    ".X.",
    "X..",
};

#define LEVEL_Y 146

static int filled_cells(uint8_t level) { return MIN(BATTERY_CELLS, (level + 19) / 20); }

static bool cell_covers(int dx, int dy, int cells) {
    int cx = dx - BATTERY_CELL_X;
    int cy = dy - BATTERY_CELL_Y;

    if (cx < 0 || cy < 0 || cy >= BATTERY_CELL_HEIGHT) {
        return false;
    }

    return cx / BATTERY_CELL_STEP < cells && cx % BATTERY_CELL_STEP < BATTERY_CELL_WIDTH;
}

static void draw_outline(lv_obj_t *canvas, int x, int y, bool dotted) {
    if (dotted) {
        for (int i = 0; i < BATTERY_WIDTH; i += 2) {
            lv_canvas_set_px_color(canvas, x + i, y, LVGL_FOREGROUND);
            lv_canvas_set_px_color(canvas, x + i, y + BATTERY_HEIGHT - 1, LVGL_FOREGROUND);
        }
        for (int i = 0; i < BATTERY_HEIGHT; i += 2) {
            lv_canvas_set_px_color(canvas, x, y + i, LVGL_FOREGROUND);
            lv_canvas_set_px_color(canvas, x + BATTERY_WIDTH - 1, y + i, LVGL_FOREGROUND);
        }
    } else {
        fill_rect(canvas, x, y, BATTERY_WIDTH, 1, LVGL_FOREGROUND);
        fill_rect(canvas, x, y + BATTERY_HEIGHT - 1, BATTERY_WIDTH, 1, LVGL_FOREGROUND);
        fill_rect(canvas, x, y, 1, BATTERY_HEIGHT, LVGL_FOREGROUND);
        fill_rect(canvas, x + BATTERY_WIDTH - 1, y, 1, BATTERY_HEIGHT, LVGL_FOREGROUND);
    }

    fill_rect(canvas, x + BATTERY_WIDTH, y + (BATTERY_HEIGHT - BATTERY_NUB_HEIGHT) / 2,
              BATTERY_NUB_WIDTH, BATTERY_NUB_HEIGHT, LVGL_FOREGROUND);
}

static void draw_bolt(lv_obj_t *canvas, int x, int y, int cells) {
    // Inverted over filled cells, lit over empty space, so it is always visible
    lv_color_t lit = LVGL_FOREGROUND;
    lv_color_t unlit = LVGL_BACKGROUND;

    for (int row = 0; row < (int)ARRAY_SIZE(bolt_rows); row++) {
        const char *pixels = bolt_rows[row];
        for (int col = 0; pixels[col] != '\0'; col++) {
            if (pixels[col] != 'X') {
                continue;
            }
            int dx = BOLT_X + col;
            int dy = BOLT_Y + row;
            lv_canvas_set_px_color(canvas, x + dx, y + dy, cell_covers(dx, dy, cells) ? unlit : lit);
        }
    }
}

static void draw_battery(lv_obj_t *canvas, int half_x, uint8_t level, bool known, bool charging) {
    int x = half_x + BATTERY_X;
    int y = BATTERY_Y + BUFFER_OFFSET_BOTTOM;

    draw_outline(canvas, x, y, !known);

    char text[5] = "--";
    if (known) {
        int cells = filled_cells(level);
        for (int i = 0; i < cells; i++) {
            fill_rect(canvas, x + BATTERY_CELL_X + i * BATTERY_CELL_STEP, y + BATTERY_CELL_Y,
                      BATTERY_CELL_WIDTH, BATTERY_CELL_HEIGHT, LVGL_FOREGROUND);
        }
        if (charging) {
            draw_bolt(canvas, x, y, cells);
        }
        snprintf(text, sizeof(text), "%d", MIN(level, 100));
    }

    lv_draw_label_dsc_t label_dsc;
    init_label_dsc(&label_dsc, LVGL_FOREGROUND, &lv_font_unscii_8, LV_TEXT_ALIGN_CENTER);
    lv_canvas_draw_text(canvas, half_x, LEVEL_Y + BUFFER_OFFSET_BOTTOM, HALF_WIDTH, &label_dsc,
                        text);
}

void draw_batteries_status(lv_obj_t *canvas, const struct status_state *state) {
#if IS_ENABLED(CONFIG_ZMK_SPLIT)
    draw_battery(canvas, 0, state->battery, true, state->charging);
    // The right half only reports its level; 0 is what ZMK reports while it is disconnected
    draw_battery(canvas, HALF_WIDTH, state->battery_peripheral, state->battery_peripheral > 0,
                 false);
#else
    draw_battery(canvas, HALF_WIDTH / 2, state->battery, true, state->charging);
#endif
}
