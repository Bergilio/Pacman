#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"
#include "serial/serial.h"
#include "serial/uart.h"

/* Back to the main menu.  In serial, tell the opponent to leave too. */
static void go_to_menu(void) {
    if (model.serial_multiplayer) {
        serial_send(SERIAL_MENU);
        model.serial_multiplayer = false;
        model.serial_connected   = false;
    }
    model.serial_remote_rematch = false;
    model.multiplayer = false;
    model.menu_selected = MENU_SINGLEPLAYER;
    model.mouse_x = MENU_OPT_X + MENU_OPT_W / 2;
    model.mouse_y = MENU_OPT_Y0 + MENU_OPT_H / 2;
    model.state = STATE_MENU;
}

static void play_again(void) {
    if (model.serial_multiplayer) {
        serial_send(SERIAL_REMATCH);
        if (model.serial_remote_rematch) {
            /* opponent already asked — restart together right away */
            serial_send(SERIAL_START);
            model_start_game();
        } else {
            model.state = STATE_WAIT_REMATCH;
        }
    } else if (model.multiplayer) {
        /* local 2-player: back to the setup screen to reconfigure controls */
        model.mp_setup_cursor = 0;
        model.state = STATE_MP_SETUP;
    } else {
        model_start_game();
    }
}

static void activate_end_option(void) {
    if (model.end_selected == END_OPT_PLAY_AGAIN)
        play_again();
    else
        go_to_menu();
}

void endscreen_handle_kbd(uint8_t scancode) {
    switch (scancode) {
        case W_MAKE:
        case UP_MAKE:
            model.end_selected = (model.end_selected - 1 + END_OPT_COUNT) % END_OPT_COUNT;
            break;
        case S_MAKE:
        case DOWN_MAKE:
            model.end_selected = (model.end_selected + 1) % END_OPT_COUNT;
            break;
        case ENTER_MAKE:
            activate_end_option();
            break;
        case ESC_MAKE:
            go_to_menu();
            break;
        default: break;
    }
}

void endscreen_handle_mouse(struct packet *pp) {
    /* confinar cursor ao painel */
    if (model.mouse_x < END_PANEL_X)                   model.mouse_x = END_PANEL_X;
    if (model.mouse_x > END_PANEL_X + END_PANEL_W - 1) model.mouse_x = END_PANEL_X + END_PANEL_W - 1;
    if (model.mouse_y < END_PANEL_Y)                   model.mouse_y = END_PANEL_Y;
    if (model.mouse_y > END_PANEL_Y + END_PANEL_H - 1) model.mouse_y = END_PANEL_Y + END_PANEL_H - 1;

    if (model.mouse_x >= END_OPT_X && model.mouse_x < END_OPT_X + END_OPT_W) {
        for (int i = 0; i < END_OPT_COUNT; i++) {
            int y = END_OPT_Y0 + i * END_OPT_GAP;
            if (model.mouse_y >= y && model.mouse_y < y + END_OPT_H) {
                model.end_selected = i;
                break;
            }
        }
    }
    if (pp->lb && !model.mouse_lb_prev)
        activate_end_option();
}

/* Waiting for the opponent to accept a rematch: the only action is to cancel,
 * which drops both machines back to the menu. */
void wait_rematch_handle_kbd(uint8_t scancode) {
    if (scancode == ESC_MAKE || scancode == ENTER_MAKE)
        go_to_menu();
}

void wait_rematch_handle_mouse(struct packet *pp) {
    if (pp->lb && !model.mouse_lb_prev)
        go_to_menu();
}
