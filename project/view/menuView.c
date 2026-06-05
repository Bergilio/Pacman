/**
 * @file menuView.c
 * @brief Renders the main menu: title, the option buttons and the cursor.
 */
#include "viewInternal.h"

void render_menu(void) {
    static const char *labels[MENU_OPTION_COUNT] = {
        "SINGLEPLAYER", "MULTIPLAYER", "SERIAL", "SETTINGS", "LEADERBOARD", "EXIT"
    };
    static const uint32_t COLOR[MENU_OPTION_COUNT]     = { 0x005500, 0x000055, 0x005555, 0x555500, 0x550055, 0x550000 };
    static const uint32_t COLOR_SEL[MENU_OPTION_COUNT] = { 0x00AA00, 0x0000AA, 0x00AAAA, 0xAAAA00, 0xAA00AA, 0xAA0000 };

    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000011);  /* full-screen fill = implicit clear */

    draw_string_scaled("PAC-MAN", (SCREEN_W - 7 * 27) / 2, 70, 3);
    vg_draw_rectangle((SCREEN_W - 220) / 2, 70 + 24 + 6, 220, 3, 0xFFCC00);

    for (int i = 0; i < MENU_OPTION_COUNT; i++) {
        int oy = MENU_OPT_Y0 + i * MENU_OPT_GAP;
        bool sel = (i == (int) model.ui.menu_selected);
        draw_button(MENU_OPT_X, oy, MENU_OPT_W, MENU_OPT_H, labels[i],
                    sel ? COLOR_SEL[i] : COLOR[i], sel);
    }

    draw_cursor();
}
