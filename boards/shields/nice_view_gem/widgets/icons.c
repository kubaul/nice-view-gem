#include <zephyr/kernel.h>
#include "icons.h"

#define MINI_ICON(name, ...)                                                                       \
    static const char *const name##_rows[] = {__VA_ARGS__};                                        \
    const struct mini_icon name = {.height = ARRAY_SIZE(name##_rows), .rows = name##_rows}

MINI_ICON(icon_bt,
          "..X..",
          "..XX.",
          "X.X.X",
          ".XXX.",
          "..X..",
          ".XXX.",
          "X.X.X",
          "..XX.",
          "..X..");

MINI_ICON(icon_usb,
          ".XXX.",
          ".X.X.",
          "XXXXX",
          "XXXXX",
          "XXXXX",
          ".XXX.",
          "..X..",
          "..X..",
          "..X..");

// Host link: joined rings = connected, apart = searching, dot between = pairing
MINI_ICON(icon_link_on,
          ".XXX.....XXX.",
          "X...X...X...X",
          "X...XXXXX...X",
          "X...X...X...X",
          ".XXX.....XXX.");

MINI_ICON(icon_link_off,
          ".XXX.....XXX.",
          "X...X...X...X",
          "X...X...X...X",
          "X...X...X...X",
          ".XXX.....XXX.");

MINI_ICON(icon_link_pairing,
          ".XXX.....XXX.",
          "X...X...X...X",
          "X...X.X.X...X",
          "X...X...X...X",
          ".XXX.....XXX.");

MINI_ICON(icon_bolt,
          "..X",
          ".X.",
          "XXX",
          ".X.",
          "X..");

void draw_mini_icon(lv_obj_t *canvas, int x, int y, const struct mini_icon *icon,
                    lv_color_t color) {
    for (int row = 0; row < icon->height; row++) {
        const char *pixels = icon->rows[row];
        for (int col = 0; pixels[col] != '\0'; col++) {
            if (pixels[col] == 'X') {
                lv_canvas_set_px_color(canvas, x + col, y + row, color);
            }
        }
    }
}
