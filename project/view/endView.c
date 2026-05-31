#include "viewInternal.h"

void render_win(void) {
    vg_clear();
    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x001100);
    draw_string("YOU WIN",     (SCREEN_W - 7  * 9) / 2, SCREEN_H / 2 - 20);
    draw_string("PRESS ENTER", (SCREEN_W - 11 * 9) / 2, SCREEN_H / 2 + 10);
}

void render_lose(void) {
    vg_clear();
    vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x110000);
    draw_string("GAME OVER",   (SCREEN_W - 9  * 9) / 2, SCREEN_H / 2 - 20);
    draw_string("PRESS ENTER", (SCREEN_W - 11 * 9) / 2, SCREEN_H / 2 + 10);
}
