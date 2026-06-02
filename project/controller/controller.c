#include "controller.h"
#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"

bool exit_game = false;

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
        case STATE_WAIT_REMATCH: wait_rematch_handle_mouse(pp); break;
        default: break;
    }

    model.ui.mouse_lb_prev = pp->lb;
}
