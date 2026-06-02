#include "controllerInternal.h"
#include "controller.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"
#include "serial/serial.h"
#include "serial/uart.h"

static void activate_pause_option(void) {
    switch (model.ui.pause_selected) {
        case PAUSE_MENU_OPTION_RESUME:
            if (model.serial.multiplayer) serial_send(SERIAL_RESUME);
            ui_enter_playing();
            break;
        case PAUSE_MENU_OPTION_RESTART:
            if (model.serial.multiplayer) serial_send(SERIAL_RESTART);
            model_start_game();
            break;
        case PAUSE_MENU_OPTION_EXIT:
            if (model.serial.multiplayer)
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
            if (model.serial.multiplayer) serial_send(SERIAL_RESUME);
            ui_enter_playing();
            break;
        case W_MAKE:
        case UP_MAKE:
            model.ui.pause_selected = (PauseMenuOption)((model.ui.pause_selected - 1 + PAUSE_MENU_OPTION_COUNT) % PAUSE_MENU_OPTION_COUNT);
            break;
        case S_MAKE:
        case DOWN_MAKE:
            model.ui.pause_selected = (PauseMenuOption)((model.ui.pause_selected + 1) % PAUSE_MENU_OPTION_COUNT);
            break;
        case ENTER_MAKE:
            activate_pause_option();
            break;
        default: break;
    }
}

void pause_handle_mouse(struct packet *pp) {
    /* confinar cursor ao painel */
    if (model.ui.mouse_x < PAUSE_PANEL_X)                     model.ui.mouse_x = PAUSE_PANEL_X;
    if (model.ui.mouse_x > PAUSE_PANEL_X + PAUSE_PANEL_W - 1) model.ui.mouse_x = PAUSE_PANEL_X + PAUSE_PANEL_W - 1;
    if (model.ui.mouse_y < PAUSE_PANEL_Y)                     model.ui.mouse_y = PAUSE_PANEL_Y;
    if (model.ui.mouse_y > PAUSE_PANEL_Y + PAUSE_PANEL_H - 1) model.ui.mouse_y = PAUSE_PANEL_Y + PAUSE_PANEL_H - 1;

    if (model.ui.mouse_x >= PAUSE_OPT_X && model.ui.mouse_x < PAUSE_OPT_X + PAUSE_OPT_W) {
        for (int i = 0; i < PAUSE_MENU_OPTION_COUNT; i++) {
            int y = PAUSE_OPT_Y0 + i * PAUSE_OPT_GAP;
            if (model.ui.mouse_y >= y && model.ui.mouse_y < y + PAUSE_OPT_H) {
                model.ui.pause_selected = (PauseMenuOption) i;
                break;
            }
        }
    }
    if (pp->lb && !model.ui.mouse_lb_prev)
        activate_pause_option();
}
