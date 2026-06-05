/**
 * @file uiController.c
 * @brief UI state-transition functions (ui_enter_*): switch screen and do entry setup.
 *
 * Centralising each entry point keeps a locally decided outcome and a serial-received one
 * landing in exactly the same state (selection reset, cursor placed, leaderboard updated).
 */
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

/**
 * @brief Enter the shared win/lose end screen: set the outcome, reset selection, place cursor.
 * @param result STATE_WIN or STATE_LOSE.
 */
static void ui_enter_end(GameState result) {
    model.ui.state        = result;
    model.ui.end_selected = END_OPT_PLAY_AGAIN;
    model.ui.mouse_x      = END_OPT_X + END_OPT_W / 2;
    model.ui.mouse_y      = END_OPT_Y0 + END_OPT_H / 2;
}

void ui_enter_win(void) {
    if (model.mode == MODE_SINGLE) leaderboard_insert(model.score);
    ui_enter_end(STATE_WIN);
}
void ui_enter_lose(void) {
    if (model.mode == MODE_SINGLE) leaderboard_insert(model.score);
    ui_enter_end(STATE_LOSE);
}

void ui_enter_leaderboard(void) { model.ui.state = STATE_LEADERBOARD; }
