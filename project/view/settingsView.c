#include "viewInternal.h"

void render_settings(void) {
    vg_clear();
    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000011);

    draw_string_scaled("SETTINGS", (SCREEN_W - 8 * 27) / 2, 60, 3);
    vg_draw_rectangle((SCREEN_W - 220) / 2, 60 + 24 + 6, 220, 3, 0xFFCC00);

    draw_string("CONTROLS", (SCREEN_W - 8 * 9) / 2, 165);
    draw_input_row("PLAYER", 6, model.sp_input, INPUT_SCHEME_COUNT, GRID_START_Y, false);

    draw_string("ESC-BACK", (SCREEN_W - 8 * 9) / 2, 530);

    vg_draw_rectangle(model.mouse_x - 1, model.mouse_y - 4, 3, 9, 0xFFFFFF);
    vg_draw_rectangle(model.mouse_x - 4, model.mouse_y - 1, 9, 3, 0xFFFFFF);
}
