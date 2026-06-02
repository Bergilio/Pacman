#include "controllerInternal.h"

void ui_enter_menu(void) {
    model.ui.state         = STATE_MENU;
    model.ui.menu_selected = MENU_SINGLEPLAYER;
    model.ui.mouse_x       = MENU_OPT_X + MENU_OPT_W / 2;
    model.ui.mouse_y       = MENU_OPT_Y0 + MENU_OPT_H / 2;
}

void ui_enter_paused(void) {
    model.ui.state          = STATE_PAUSED;
    model.ui.pause_selected = PAUSE_MENU_OPTION_RESUME;
    model.ui.mouse_x        = PAUSE_OPT_X + PAUSE_OPT_W / 2;
    model.ui.mouse_y        = PAUSE_OPT_Y0 + PAUSE_OPT_H / 2;
}

void ui_enter_playing(void) {
    model.ui.state = STATE_PLAYING;
}

void ui_enter_settings(void) {
    model.ui.state = STATE_SETTINGS;
}

void ui_enter_mp_setup(void) {
    model.ui.state          = STATE_MP_SETUP;
    model.ui.mp_setup_cursor = 0;
}

void ui_enter_wait_rematch(void) {
    model.ui.state = STATE_WAIT_REMATCH;
}
