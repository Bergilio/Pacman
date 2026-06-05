/**
 * @file mpSetupView.c
 * @brief Renders the multiplayer setup screen: serial role/handshake or local 2P controls.
 */
#include "viewInternal.h"

/** @brief Render the serial branch: role buttons and the live connection/handshake status. */
static void render_serial_setup(void) {
    draw_string_scaled("SERIAL", (SCREEN_W - 6 * 27) / 2, 60, 3);
    vg_draw_rectangle((SCREEN_W - 180) / 2, 60 + 24 + 6, 180, 3, 0x00AAAA);

    /* botões de role */
    int btn_w = 160, btn_h = GRID_BTN_H, btn_gap = 40;
    int left_x  = (SCREEN_W - 2 * btn_w - btn_gap) / 2;
    int right_x = left_x + btn_w + btn_gap;
    int btn_y   = GRID_START_Y;

    bool pac_sel = model.serial.is_pacman;
    draw_button(left_x,  btn_y, btn_w, btn_h, "PACMAN", pac_sel ? 0x00AA00 : 0x005500, pac_sel);
    draw_button(right_x, btn_y, btn_w, btn_h, "GHOST",  pac_sel ? 0x005500 : 0x00AA00, !pac_sel);

    /* estado da ligação — só o WAITING pisca, o resto é estático */
    if (!model.serial.connected) {
        if (anim_blink(model.animation_tick, 30))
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
    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000011);  /* full-screen fill = implicit clear */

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

        if (model.settings.mp_pacman_input == model.settings.mp_blinky_input) {
            draw_string_scaled("CONFLICT", (SCREEN_W - 8 * 18) / 2, 420, 2);
            draw_string("SAME INPUT - CHANGE ONE", (SCREEN_W - 23 * 9) / 2, 470);
        } else {
            draw_string_scaled("ENTER-START", (SCREEN_W - 11 * 18) / 2, 440, 2);
        }
        draw_string("ESC-BACK", (SCREEN_W - 8 * 9) / 2, 530);
    }

    draw_cursor();
}
