#include "viewInternal.h"

void render_mp_setup(void) {
    vg_clear();
    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000011);

    draw_string_scaled("MULTIPLAYER", (SCREEN_W - 11 * 27) / 2, 60, 3);
    vg_draw_rectangle((SCREEN_W - 300) / 2, 60 + 24 + 6, 300, 3, 0xFFCC00);

    draw_string("CONTROLS", (SCREEN_W - 8 * 9) / 2, 165);
    draw_input_row("PACMAN", 6, model.mp_pacman_input, model.mp_blinky_input,
                   GRID_START_Y, model.mp_setup_cursor == 0);
    draw_input_row("GHOST",  5, model.mp_blinky_input, model.mp_pacman_input,
                   GRID_START_Y + GRID_ROW_STEP, model.mp_setup_cursor == 1);

    draw_string_scaled("ENTER-START", (SCREEN_W - 11 * 18) / 2, 440, 2);
    draw_string("ESC-BACK", (SCREEN_W - 8 * 9) / 2, 530);

    vg_draw_rectangle(model.mouse_x - 1, model.mouse_y - 4, 3, 9, 0xFFFFFF);
    vg_draw_rectangle(model.mouse_x - 4, model.mouse_y - 1, 9, 3, 0xFFFFFF);
}
