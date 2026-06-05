/**
 * @file menuController.c
 * @brief Main-menu input: navigate the option list and activate the selected entry.
 */
#include "controllerInternal.h"
#include "controller.h"
#include "model/model.h"
#include "keys.h"

/** @brief Act on the highlighted menu option (start a game, open a sub-screen, or exit). */
static void activate_menu_option(void) {
    switch (model.ui.menu_selected) {
        case MENU_SINGLEPLAYER:
            model.mode = MODE_SINGLE;
            model_start_game();
            break;
        case MENU_MULTIPLAYER:
            model.mode = MODE_LOCAL_2P;
            ui_enter_mp_setup();
            break;
        case MENU_SERIAL:
            serial_state_init();
            model.mode = MODE_SERIAL;
            ui_enter_mp_setup();
            break;
        case MENU_SETTINGS:
            ui_enter_settings();
            break;
        case MENU_LEADERBOARD:
            ui_enter_leaderboard();
            break;
        case MENU_EXIT:
            exit_game = true;
            break;
        default:                                               
            break;
    }
}

void menu_handle_kbd(uint8_t scancode) {
    switch (scancode) {
        case W_MAKE:
        case UP_MAKE:
            model.ui.menu_selected = (MenuOption) ui_nav(model.ui.menu_selected, -1, MENU_OPTION_COUNT);
            break;
        case S_MAKE:
        case DOWN_MAKE:
            model.ui.menu_selected = (MenuOption) ui_nav(model.ui.menu_selected, +1, MENU_OPTION_COUNT);
            break;
        case ENTER_MAKE:
            activate_menu_option();
            break;
        case ESC_MAKE:
            exit_game = true;
            break;
        default: break;
    }
}

void menu_handle_mouse(struct packet *pp) {
    int hit = ui_list_hit(MENU_OPT_X, MENU_OPT_W, MENU_OPT_Y0, MENU_OPT_GAP, MENU_OPT_H, MENU_OPTION_COUNT);
    if (hit >= 0) model.ui.menu_selected = (MenuOption) hit;
    if (ui_clicked(pp)) activate_menu_option();
}
