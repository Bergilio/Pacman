/**
 * @file pauseController.c
 * @brief Pause-menu input: resume, restart or exit (mirroring the action over serial).
 */
#include "controllerInternal.h"
#include "controller.h"
#include "model/model.h"
#include "keys.h"
#include "serial/serial.h"
#include "serial/uart.h"

/** @brief Act on the highlighted pause option (resume / restart / exit to menu). */
static void activate_pause_option(void) {
    switch (model.ui.pause_selected) {
        case PAUSE_MENU_OPTION_RESUME:
            if (mode_is_serial()) serial_send(SERIAL_RESUME);
            ui_enter_playing();
            break;
        case PAUSE_MENU_OPTION_RESTART:
            if (mode_is_serial()) serial_send(SERIAL_RESTART);
            model_start_game();
            break;
        case PAUSE_MENU_OPTION_EXIT:
            if (mode_is_serial())
                serial_send(SERIAL_MENU);
            serial_state_disconnect();
            ui_enter_menu();
            break;
        default:
            break;
    }
}

void pause_handle_kbd(uint8_t scancode) {
    switch (scancode) {
        case ESC_MAKE:
            if (mode_is_serial()) serial_send(SERIAL_RESUME);
            ui_enter_playing();
            break;
        case W_MAKE:
        case UP_MAKE:
            model.ui.pause_selected = (PauseMenuOption) ui_nav(model.ui.pause_selected, -1, PAUSE_MENU_OPTION_COUNT);
            break;
        case S_MAKE:
        case DOWN_MAKE:
            model.ui.pause_selected = (PauseMenuOption) ui_nav(model.ui.pause_selected, +1, PAUSE_MENU_OPTION_COUNT);
            break;
        case ENTER_MAKE:
            activate_pause_option();
            break;
        default: break;
    }
}

void pause_handle_mouse(struct packet *pp) {
    ui_clamp_panel(PAUSE_PANEL_X, PAUSE_PANEL_Y, PAUSE_PANEL_W, PAUSE_PANEL_H);

    int hit = ui_list_hit(PAUSE_OPT_X, PAUSE_OPT_W, PAUSE_OPT_Y0, PAUSE_OPT_GAP, PAUSE_OPT_H, PAUSE_MENU_OPTION_COUNT);
    if (hit >= 0) model.ui.pause_selected = (PauseMenuOption) hit;
    if (ui_clicked(pp)) activate_pause_option();
}
