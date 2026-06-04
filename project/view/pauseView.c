#include "viewInternal.h"

void render_pause(void) {
    static const char *labels[PAUSE_MENU_OPTION_COUNT] = {
        "RESUME", "RESTART", "EXIT"
    };
    static const uint32_t COLOR[PAUSE_MENU_OPTION_COUNT]     = { 0x005500, 0x000055, 0x550000 };
    static const uint32_t COLOR_SEL[PAUSE_MENU_OPTION_COUNT] = { 0x00AA00, 0x0000AA, 0xAA0000 };

    /* Pause is an overlay on the frozen game.  With page flipping each page must
     * be a self-contained frame, so redraw the (frozen) game first, then the
     * panel on top — otherwise the two pages hold two different pre-pause frames
     * and the scene behind the panel shimmers between them at 60Hz. */
    render_playing();

    vg_draw_rectangle(PAUSE_PANEL_X - 3, PAUSE_PANEL_Y - 3, PAUSE_PANEL_W + 6, PAUSE_PANEL_H + 6, 0xFFCC00);
    vg_draw_rectangle(PAUSE_PANEL_X, PAUSE_PANEL_Y, PAUSE_PANEL_W, PAUSE_PANEL_H, 0x000011);

    draw_string_scaled("PAUSED", (SCREEN_W - 6 * 27) / 2, PAUSE_PANEL_Y + 20, 3);
    vg_draw_rectangle((SCREEN_W - 220) / 2, PAUSE_PANEL_Y + 20 + 24 + 6, 220, 3, 0xFFCC00);

    for (int i = 0; i < PAUSE_MENU_OPTION_COUNT; i++) {
        int oy = PAUSE_OPT_Y0 + i * PAUSE_OPT_GAP;
        int len = 0;
        while (labels[i][len]) len++;
        uint16_t tx = (uint16_t)(PAUSE_OPT_X + (PAUSE_OPT_W - len * 9) / 2);
        uint16_t ty = (uint16_t)(oy + (PAUSE_OPT_H - 8) / 2);

        if (i == model.ui.pause_selected) {
            vg_draw_rectangle(PAUSE_OPT_X - 4, oy - 4, PAUSE_OPT_W + 8, PAUSE_OPT_H + 8, 0xFFFFFF);
            vg_draw_rectangle(PAUSE_OPT_X, oy, PAUSE_OPT_W, PAUSE_OPT_H, COLOR_SEL[i]);
        } else {
            vg_draw_rectangle(PAUSE_OPT_X, oy, PAUSE_OPT_W, PAUSE_OPT_H, COLOR[i]);
        }
        draw_string(labels[i], tx, ty);
    }

    draw_cursor();
}
