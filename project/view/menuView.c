#include "viewInternal.h"

void render_menu(void) {
    static const char *labels[MENU_OPTION_COUNT] = {
        "SINGLEPLAYER", "MULTIPLAYER", "SERIAL", "SETTINGS", "EXIT"
    };
    static const uint32_t COLOR[MENU_OPTION_COUNT]     = { 0x005500, 0x000055, 0x005555, 0x555500, 0x550000 };
    static const uint32_t COLOR_SEL[MENU_OPTION_COUNT] = { 0x00AA00, 0x0000AA, 0x00AAAA, 0xAAAA00, 0xAA0000 };

    vg_clear();
    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000011);

    draw_string_scaled("PAC-MAN", (SCREEN_W - 7 * 27) / 2, 70, 3);
    vg_draw_rectangle((SCREEN_W - 220) / 2, 70 + 24 + 6, 220, 3, 0xFFCC00);

    for (int i = 0; i < MENU_OPTION_COUNT; i++) {
        int oy = MENU_OPT_Y0 + i * MENU_OPT_GAP;
        int len = 0;
        while (labels[i][len]) len++;
        uint16_t tx = (uint16_t)(MENU_OPT_X + (MENU_OPT_W - len * 9) / 2);
        uint16_t ty = (uint16_t)(oy + (MENU_OPT_H - 8) / 2);

        if (i == (int) model.menu_selected) {
            vg_draw_rectangle(MENU_OPT_X - 4, oy - 4, MENU_OPT_W + 8, MENU_OPT_H + 8, 0xFFFFFF);
            vg_draw_rectangle(MENU_OPT_X, oy, MENU_OPT_W, MENU_OPT_H, COLOR_SEL[i]);
        } else {
            vg_draw_rectangle(MENU_OPT_X, oy, MENU_OPT_W, MENU_OPT_H, COLOR[i]);
        }
        draw_string(labels[i], tx, ty);
    }

    vg_draw_rectangle(model.mouse_x - 1, model.mouse_y - 4, 3, 9, 0xFFFFFF);
    vg_draw_rectangle(model.mouse_x - 4, model.mouse_y - 1, 9, 3, 0xFFFFFF);
}
