#include "viewInternal.h"

static void render_serial_setup(void) {
    draw_string_scaled("SERIAL", (SCREEN_W - 6 * 27) / 2, 60, 3);
    vg_draw_rectangle((SCREEN_W - 180) / 2, 60 + 24 + 6, 180, 3, 0x00AAAA);

    /* botões de role */
    int btn_w = 160, btn_h = GRID_BTN_H, btn_gap = 40;
    int left_x  = (SCREEN_W - 2 * btn_w - btn_gap) / 2;
    int right_x = left_x + btn_w + btn_gap;
    int btn_y   = GRID_START_Y;

    /* PACMAN */
    uint32_t pac_color = model.serial.is_pacman ? 0x00AA00 : 0x005500;
    if (model.serial.is_pacman)
        vg_draw_rectangle(left_x - 3, btn_y - 3, btn_w + 6, btn_h + 6, 0xFFFFFF);
    vg_draw_rectangle(left_x, btn_y, btn_w, btn_h, pac_color);
    draw_string("PACMAN", left_x + (btn_w - 6 * 9) / 2, btn_y + (btn_h - 8) / 2);

    /* GHOST */
    uint32_t ghost_color = !model.serial.is_pacman ? 0x00AA00 : 0x005500;
    if (!model.serial.is_pacman)
        vg_draw_rectangle(right_x - 3, btn_y - 3, btn_w + 6, btn_h + 6, 0xFFFFFF);
    vg_draw_rectangle(right_x, btn_y, btn_w, btn_h, ghost_color);
    draw_string("GHOST", right_x + (btn_w - 5 * 9) / 2, btn_y + (btn_h - 8) / 2);

    /* estado da ligação — só o WAITING pisca, o resto é estático */
    if (!model.serial.connected) {
        if ((model.animation_tick / 30) % 2 == 0)
            draw_string_scaled("WAITING", (SCREEN_W - 7 * 18) / 2, 340, 2);
    } else {
        bool conflict = (model.serial.is_pacman == model.serial.remote_is_pacman);
        if (conflict) {
            draw_string_scaled("CONFLICT", (SCREEN_W - 8 * 18) / 2, 310, 2);
            draw_string("SAME ROLE - PRESS A-D TO CHANGE", (SCREEN_W - 31 * 9) / 2, 380);
        } else if (model.serial.local_ready) {
            draw_string_scaled("YOU ARE READY", (SCREEN_W - 13 * 18) / 2, 310, 2);
            if (model.serial.remote_ready) {
                draw_string_scaled("STARTING", (SCREEN_W - 8 * 18) / 2, 390, 2);
            } else {
                draw_string_scaled("WAITING FOR PEER", (SCREEN_W - 16 * 18) / 2, 390, 2);
                draw_string_scaled("ENTER-CANCEL", (SCREEN_W - 12 * 18) / 2, 460, 2);
            }
        } else {
            draw_string_scaled("CONNECTED", (SCREEN_W - 9 * 18) / 2, 310, 2);
            if (model.serial.remote_ready) {
                draw_string_scaled("PEER READY", (SCREEN_W - 10 * 18) / 2, 390, 2);
                draw_string_scaled("ENTER-START", (SCREEN_W - 11 * 18) / 2, 460, 2);
            } else {
                draw_string_scaled("ENTER-READY", (SCREEN_W - 11 * 18) / 2, 390, 2);
            }
        }
    }

    draw_string("ESC-BACK", (SCREEN_W - 8 * 9) / 2, 530);
}

void render_mp_setup(void) {
    vg_clear();
    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000011);

    if (mode_is_serial()) {
        render_serial_setup();
    } else {
        draw_string_scaled("MULTIPLAYER", (SCREEN_W - 11 * 27) / 2, 60, 3);
        vg_draw_rectangle((SCREEN_W - 300) / 2, 60 + 24 + 6, 300, 3, 0xFFCC00);

        draw_string("CONTROLS", (SCREEN_W - 8 * 9) / 2, 165);
        draw_input_row("PACMAN", 6, model.settings.mp_pacman_input, model.settings.mp_blinky_input,
                       GRID_START_Y, model.ui.mp_setup_cursor == 0);
        draw_input_row("GHOST",  5, model.settings.mp_blinky_input, model.settings.mp_pacman_input,
                       GRID_START_Y + GRID_ROW_STEP, model.ui.mp_setup_cursor == 1);

        draw_string_scaled("ENTER-START", (SCREEN_W - 11 * 18) / 2, 440, 2);
        draw_string("ESC-BACK", (SCREEN_W - 8 * 9) / 2, 530);
    }

    draw_cursor();
}
