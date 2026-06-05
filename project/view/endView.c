/**
 * @file endView.c
 * @brief Renders the win / lose / waiting-for-rematch end screens.
 */
#include "viewInternal.h"

/**
 * @brief Shared win/lose layout: panel, big title, final score, two buttons, cursor.
 * @param title Screen title text.
 * @param title_len Title length in characters (for centring).
 * @param bg Full-screen background colour.
 * @param border Panel border / underline colour.
 * @param col Per-option button colours when unselected.
 * @param col_sel Per-option button colours when selected.
 */
static void render_end_screen(const char *title, int title_len, uint32_t bg,
                              uint32_t border, const uint32_t col[END_OPT_COUNT],
                              const uint32_t col_sel[END_OPT_COUNT]) {
    static const char *labels[END_OPT_COUNT] = { "PLAY AGAIN", "MENU" };

    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, bg);  /* full-screen fill = implicit clear */

    vg_draw_rectangle(END_PANEL_X - 3, END_PANEL_Y - 3, END_PANEL_W + 6, END_PANEL_H + 6, border);
    vg_draw_rectangle(END_PANEL_X, END_PANEL_Y, END_PANEL_W, END_PANEL_H, 0x000011);

    draw_string_scaled(title, (uint16_t)((SCREEN_W - title_len * 27) / 2), END_PANEL_Y + 30, 3);
    vg_draw_rectangle((SCREEN_W - 260) / 2, END_PANEL_Y + 30 + 24 + 10, 260, 3, border);

    draw_string("SCORE", (SCREEN_W - 5 * 9) / 2, END_PANEL_Y + 100);

    /* centre the score on screen by its digit count (draw_number steps 10px/digit) */
    int digits = 1, tmp = model.score;
    while (tmp >= 10) { digits++; tmp /= 10; }
    draw_number(model.score, (uint16_t)(SCREEN_W / 2 - digits * 10 / 2), END_PANEL_Y + 120);

    for (int i = 0; i < END_OPT_COUNT; i++) {
        int oy = END_OPT_Y0 + i * END_OPT_GAP;
        bool sel = (i == model.ui.end_selected);
        draw_button(END_OPT_X, oy, END_OPT_W, END_OPT_H, labels[i],
                    sel ? col_sel[i] : col[i], sel);
    }

    draw_cursor();
}

void render_win(void) {
    static const uint32_t col[END_OPT_COUNT]     = { 0x005500, 0x000055 };
    static const uint32_t col_sel[END_OPT_COUNT] = { 0x00AA00, 0x0000AA };
    render_end_screen("YOU WIN", 7, 0x001100, 0x00FF66, col, col_sel);
}

void render_lose(void) {
    static const uint32_t col[END_OPT_COUNT]     = { 0x005500, 0x550000 };
    static const uint32_t col_sel[END_OPT_COUNT] = { 0x00AA00, 0xAA0000 };
    render_end_screen("GAME OVER", 9, 0x110000, 0xFF3333, col, col_sel);
}

/* Serial rematch: we asked to play again and wait for the opponent to agree or
 * leave.  A single CANCEL button drops back to the menu (and takes them too). */
void render_wait_rematch(void) {
    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000011);  /* full-screen fill = implicit clear */

    vg_draw_rectangle(END_PANEL_X - 3, END_PANEL_Y - 3, END_PANEL_W + 6, END_PANEL_H + 6, 0xFFCC00);
    vg_draw_rectangle(END_PANEL_X, END_PANEL_Y, END_PANEL_W, END_PANEL_H, 0x000011);

    draw_string("WAITING FOR", (SCREEN_W - 11 * 9) / 2, END_PANEL_Y + 80);
    draw_string("OPPONENT",    (SCREEN_W - 8  * 9) / 2, END_PANEL_Y + 105);

    int oy = END_OPT_Y0 + END_OPT_GAP;
    draw_button(END_OPT_X, oy, END_OPT_W, END_OPT_H, "CANCEL", 0xAA0000, true);

    draw_cursor();
}
