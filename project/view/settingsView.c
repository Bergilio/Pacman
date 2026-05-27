#include "viewInternal.h"

void render_settings(void) {
    vg_clear();
    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000011);

    draw_string_scaled("SETTINGS", (SCREEN_W - 8 * 27) / 2, 70, 3);
    vg_draw_rectangle((SCREEN_W - 220) / 2, 70 + 24 + 6, 220, 3, 0xFFCC00);

    draw_string("CONTROLS", (SCREEN_W - 8 * 9) / 2, 160);

    if (!model.use_arrows) {
        vg_draw_rectangle(SETTINGS_WASD_X - 4, SETTINGS_BTN_Y - 4, SETTINGS_BTN_W + 8, SETTINGS_BTN_H + 8, 0xFFFFFF);
        vg_draw_rectangle(SETTINGS_WASD_X, SETTINGS_BTN_Y, SETTINGS_BTN_W, SETTINGS_BTN_H, 0x00AA00);
    } else {
        vg_draw_rectangle(SETTINGS_WASD_X, SETTINGS_BTN_Y, SETTINGS_BTN_W, SETTINGS_BTN_H, 0x005500);
    }
    draw_string("WASD", SETTINGS_WASD_X + (SETTINGS_BTN_W - 4 * 9) / 2,
                SETTINGS_BTN_Y + (SETTINGS_BTN_H - 8) / 2);

    if (model.use_arrows) {
        vg_draw_rectangle(SETTINGS_ARR_X - 4, SETTINGS_BTN_Y - 4, SETTINGS_BTN_W + 8, SETTINGS_BTN_H + 8, 0xFFFFFF);
        vg_draw_rectangle(SETTINGS_ARR_X, SETTINGS_BTN_Y, SETTINGS_BTN_W, SETTINGS_BTN_H, 0x00AA00);
    } else {
        vg_draw_rectangle(SETTINGS_ARR_X, SETTINGS_BTN_Y, SETTINGS_BTN_W, SETTINGS_BTN_H, 0x005500);
    }
    draw_string("ARROWS", SETTINGS_ARR_X + (SETTINGS_BTN_W - 6 * 9) / 2,
                SETTINGS_BTN_Y + (SETTINGS_BTN_H - 8) / 2);

    draw_string("ESC-BACK", (SCREEN_W - 8 * 9) / 2, 520);

    vg_draw_rectangle(model.mouse_x - 1, model.mouse_y - 4, 3, 9, 0xFFFFFF);
    vg_draw_rectangle(model.mouse_x - 4, model.mouse_y - 1, 9, 3, 0xFFFFFF);
}
