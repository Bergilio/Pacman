#include "controllerInternal.h"
#include "controller.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"
#include "serial/serial.h"
#include "serial/uart.h"

static void activate_pause_option(void) {
    switch (model.pause_selected) {
        case PAUSE_MENU_OPTION_RESUME:
            if (model.serial_multiplayer) serial_send(SERIAL_RESUME);
            model.state = STATE_PLAYING;
            break;
        case PAUSE_MENU_OPTION_RESTART:
            if (model.serial_multiplayer) serial_send(SERIAL_RESTART);
            model.pause_selected = 0;
            model_start_game();
            break;
        case PAUSE_MENU_OPTION_EXIT:
            if (model.serial_multiplayer) {
                serial_send(SERIAL_MENU);
                model.serial_multiplayer = false;
                model.serial_connected   = false;
            }
            model.pause_selected = 0;
            model.state = STATE_MENU;
            model.menu_selected = MENU_SINGLEPLAYER;
            model.mouse_x = MENU_OPT_X + MENU_OPT_W / 2;
            model.mouse_y = MENU_OPT_Y0 + MENU_OPT_H / 2;
            break;
        default:
            break;
    }
}

void pause_handle_kbd(uint8_t scancode) {
    switch (scancode) {
        case ESC_MAKE:
            if (model.serial_multiplayer) serial_send(SERIAL_RESUME);
            model.state = STATE_PLAYING;
            break;
        case W_MAKE:
        case UP_MAKE:
            model.pause_selected = (model.pause_selected - 1 + PAUSE_MENU_OPTION_COUNT) % PAUSE_MENU_OPTION_COUNT;
            break;
        case S_MAKE:
        case DOWN_MAKE:
            model.pause_selected = (model.pause_selected + 1) % PAUSE_MENU_OPTION_COUNT;
            break;
        case ENTER_MAKE:
            activate_pause_option();
            break;
        default: break;
    }
}

void pause_handle_mouse(struct packet *pp) {
    /* confinar cursor ao painel */
    if (model.mouse_x < PAUSE_PANEL_X)                     model.mouse_x = PAUSE_PANEL_X;
    if (model.mouse_x > PAUSE_PANEL_X + PAUSE_PANEL_W - 1) model.mouse_x = PAUSE_PANEL_X + PAUSE_PANEL_W - 1;
    if (model.mouse_y < PAUSE_PANEL_Y)                     model.mouse_y = PAUSE_PANEL_Y;
    if (model.mouse_y > PAUSE_PANEL_Y + PAUSE_PANEL_H - 1) model.mouse_y = PAUSE_PANEL_Y + PAUSE_PANEL_H - 1;

    if (model.mouse_x >= PAUSE_OPT_X && model.mouse_x < PAUSE_OPT_X + PAUSE_OPT_W) {
        for (int i = 0; i < PAUSE_MENU_OPTION_COUNT; i++) {
            int y = PAUSE_OPT_Y0 + i * PAUSE_OPT_GAP;
            if (model.mouse_y >= y && model.mouse_y < y + PAUSE_OPT_H) {
                model.pause_selected = i;
                break;
            }
        }
    }
    if (pp->lb && !model.mouse_lb_prev)
        activate_pause_option();
}
