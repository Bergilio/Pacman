/**
 * @file controller.c
 * @brief Top-level input routing plus the shared menu-list widget helpers.
 *
 * controller_handle_kbd/mouse dispatch to the per-screen handlers by UI state; the
 * ui_* helpers (hit-testing, cursor clamping, click-edge detection, selection nav) are
 * reused by every menu-style screen.
 */
#include "controller.h"
#include "controllerInternal.h"
#include "model/model.h"

/** @brief Set true to request the main loop exit. */
bool exit_game = false;

/* ---- Shared menu-list widget helpers (menu / pause / end screens) ---- */

/* Index of the vertical list option under the cursor, or -1.  Options are a
 * column of opt_w x opt_h boxes starting at (opt_x, base_y), spaced by gap. */
int ui_list_hit(int opt_x, int opt_w, int base_y, int gap, int opt_h, int count) {
    if (model.ui.mouse_x < opt_x || model.ui.mouse_x >= opt_x + opt_w)
        return -1;
    for (int i = 0; i < count; i++) {
        int y = base_y + i * gap;
        if (model.ui.mouse_y >= y && model.ui.mouse_y < y + opt_h)
            return i;
    }
    return -1;
}

/* Confine the cursor to a panel rectangle (the modal screens). */
void ui_clamp_panel(int x, int y, int w, int h) {
    if (model.ui.mouse_x < x)         model.ui.mouse_x = x;
    if (model.ui.mouse_x > x + w - 1) model.ui.mouse_x = x + w - 1;
    if (model.ui.mouse_y < y)         model.ui.mouse_y = y;
    if (model.ui.mouse_y > y + h - 1) model.ui.mouse_y = y + h - 1;
}

/* True on the frame the left button goes down (press edge, not hold). */
bool ui_clicked(const struct packet *pp) {
    return pp->lb && !model.ui.mouse_lb_prev;
}

/* Step a selection index by delta with wraparound. */
int ui_nav(int sel, int delta, int count) {
    return (sel + delta + count) % count;
}

void controller_handle_kbd(uint8_t scancode) {
    switch (model.ui.state) {
        case STATE_PLAYING:  game_handle_kbd(scancode);     break;
        case STATE_MENU:     menu_handle_kbd(scancode);      break;
        case STATE_PAUSED:   pause_handle_kbd(scancode);     break;
        case STATE_SETTINGS: settings_handle_kbd(scancode);  break;
        case STATE_WIN:
        case STATE_LOSE:     endscreen_handle_kbd(scancode); break;
        case STATE_MP_SETUP: mp_setup_handle_kbd(scancode);  break;
        case STATE_WAIT_REMATCH: wait_rematch_handle_kbd(scancode); break;
        case STATE_LEADERBOARD: leaderboard_handle_kbd(scancode); break;
    }
}

void controller_handle_mouse(struct packet *pp) {
    model.ui.mouse_x += pp->delta_x;
    model.ui.mouse_y -= pp->delta_y;

    if (model.ui.mouse_x < 0)         model.ui.mouse_x = 0;
    if (model.ui.mouse_x >= SCREEN_W) model.ui.mouse_x = SCREEN_W - 1;
    if (model.ui.mouse_y < 0)         model.ui.mouse_y = 0;
    if (model.ui.mouse_y >= SCREEN_H) model.ui.mouse_y = SCREEN_H - 1;

    switch (model.ui.state) {
        case STATE_MENU:     menu_handle_mouse(pp);     break;
        case STATE_PAUSED:   pause_handle_mouse(pp);    break;
        case STATE_SETTINGS: settings_handle_mouse(pp);  break;
        case STATE_MP_SETUP: mp_setup_handle_mouse(pp);  break;
        case STATE_WIN:
        case STATE_LOSE:     endscreen_handle_mouse(pp); break;
        case STATE_PLAYING:  game_handle_mouse(pp);           break;
        case STATE_WAIT_REMATCH: wait_rematch_handle_mouse(pp); break;
        case STATE_LEADERBOARD: leaderboard_handle_mouse(pp); break;
        default: break;
    }

    model.ui.mouse_lb_prev = pp->lb;
}
