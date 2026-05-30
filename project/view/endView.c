#include "viewInternal.h"

static void draw_cursor(void) {
    vg_draw_rectangle(model.mouse_x - 1, model.mouse_y - 4, 3, 9, 0xFFFFFF);
    vg_draw_rectangle(model.mouse_x - 4, model.mouse_y - 1, 9, 3, 0xFFFFFF);
}

/* Shared win/lose layout: panel, big title, final score, two buttons, cursor. */
static void render_end_screen(const char *title, int title_len, uint32_t bg,
                              uint32_t border, const uint32_t col[END_OPT_COUNT],
                              const uint32_t col_sel[END_OPT_COUNT]) {
    static const char *labels[END_OPT_COUNT] = { "PLAY AGAIN", "MENU" };

    vg_clear();
    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, bg);

    vg_draw_rectangle(END_PANEL_X - 3, END_PANEL_Y - 3, END_PANEL_W + 6, END_PANEL_H + 6, border);
    vg_draw_rectangle(END_PANEL_X, END_PANEL_Y, END_PANEL_W, END_PANEL_H, 0x000011);

    draw_string_scaled(title, (uint16_t)((SCREEN_W - title_len * 27) / 2), END_PANEL_Y + 30, 3);
    vg_draw_rectangle((SCREEN_W - 260) / 2, END_PANEL_Y + 30 + 24 + 10, 260, 3, border);

    draw_string("SCORE", (SCREEN_W - 5 * 9) / 2, END_PANEL_Y + 100);
    draw_number(model.score, (uint16_t)(SCREEN_W / 2 - 25), END_PANEL_Y + 120);

    for (int i = 0; i < END_OPT_COUNT; i++) {
        int oy = END_OPT_Y0 + i * END_OPT_GAP;
        int len = 0;
        while (labels[i][len]) len++;
        uint16_t tx = (uint16_t)(END_OPT_X + (END_OPT_W - len * 9) / 2);
        uint16_t ty = (uint16_t)(oy + (END_OPT_H - 8) / 2);

        if (i == model.end_selected) {
            vg_draw_rectangle(END_OPT_X - 4, oy - 4, END_OPT_W + 8, END_OPT_H + 8, 0xFFFFFF);
            vg_draw_rectangle(END_OPT_X, oy, END_OPT_W, END_OPT_H, col_sel[i]);
        } else {
            vg_draw_rectangle(END_OPT_X, oy, END_OPT_W, END_OPT_H, col[i]);
        }
        draw_string(labels[i], tx, ty);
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
    vg_clear();
    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000011);

    vg_draw_rectangle(END_PANEL_X - 3, END_PANEL_Y - 3, END_PANEL_W + 6, END_PANEL_H + 6, 0xFFCC00);
    vg_draw_rectangle(END_PANEL_X, END_PANEL_Y, END_PANEL_W, END_PANEL_H, 0x000011);

    draw_string("WAITING FOR", (SCREEN_W - 11 * 9) / 2, END_PANEL_Y + 80);
    draw_string("OPPONENT",    (SCREEN_W - 8  * 9) / 2, END_PANEL_Y + 105);

    int oy = END_OPT_Y0 + END_OPT_GAP;
    const char *label = "CANCEL";
    int len = 6;
    uint16_t tx = (uint16_t)(END_OPT_X + (END_OPT_W - len * 9) / 2);
    uint16_t ty = (uint16_t)(oy + (END_OPT_H - 8) / 2);
    vg_draw_rectangle(END_OPT_X - 4, oy - 4, END_OPT_W + 8, END_OPT_H + 8, 0xFFFFFF);
    vg_draw_rectangle(END_OPT_X, oy, END_OPT_W, END_OPT_H, 0xAA0000);
    draw_string(label, tx, ty);

    draw_cursor();
}
