#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"
#include "serial/serial.h"
#include "serial/uart.h"

/* Announce our serial role immediately (on top of the 1s heartbeat) so the
 * other machine sees a role change without waiting for the next beat. */
static void serial_send_role(void) {
    serial_send(model.serial_is_pacman ? SERIAL_ROLE_PACMAN : SERIAL_ROLE_GHOST);
}

/* --- Local multiplayer helpers --- */

static void mp_cycle(int dir) {
    InputScheme *focused = (model.mp_setup_cursor == 0) ? &model.mp_pacman_input : &model.mp_blinky_input;
    InputScheme *other   = (model.mp_setup_cursor == 0) ? &model.mp_blinky_input : &model.mp_pacman_input;
    InputScheme  new_val = (InputScheme)(((int)*focused + dir + INPUT_SCHEME_COUNT) % INPUT_SCHEME_COUNT);
    if (new_val == *other)
        *other = *focused;
    *focused = new_val;
}

/* --- Mouse handler --- */

void mp_setup_handle_mouse(struct packet *pp) {
    if (!(pp->lb && !model.mouse_lb_prev)) return;

    if (model.serial_multiplayer) {
        /* clica no botão PACMAN ou GHOST */
        int btn_w = 160, btn_gap = 40;
        int left_x  = (SCREEN_W - 2 * btn_w - btn_gap) / 2;
        int right_x = left_x + btn_w + btn_gap;
        if (model.mouse_y >= GRID_START_Y && model.mouse_y < GRID_START_Y + GRID_BTN_H) {
            bool old = model.serial_is_pacman;
            if (model.mouse_x >= left_x  && model.mouse_x < left_x  + btn_w) model.serial_is_pacman = true;
            if (model.mouse_x >= right_x && model.mouse_x < right_x + btn_w) model.serial_is_pacman = false;
            if (model.serial_is_pacman != old) serial_send_role();
        }
        return;
    }

    /* local multiplayer — comportamento existente */
    for (int row = 0; row < 2; row++) {
        int row_y = GRID_START_Y + row * GRID_ROW_STEP;
        if (model.mouse_y < row_y || model.mouse_y >= row_y + GRID_BTN_H) continue;
        model.mp_setup_cursor = row;
        for (int s = 0; s < INPUT_SCHEME_COUNT; s++) {
            int bx = GRID_BTNS_X + s * (GRID_BTN_W + GRID_BTN_GAP);
            if (model.mouse_x >= bx && model.mouse_x < bx + GRID_BTN_W) {
                InputScheme *focused = (row == 0) ? &model.mp_pacman_input : &model.mp_blinky_input;
                InputScheme *other   = (row == 0) ? &model.mp_blinky_input : &model.mp_pacman_input;
                if ((InputScheme)s == *other) *other = *focused;
                *focused = (InputScheme)s;
            }
        }
    }
}

/* --- Keyboard handler --- */

void mp_setup_handle_kbd(uint8_t scancode) {
    if (model.serial_multiplayer) {
        switch (scancode) {
            case LEFT_MAKE:
            case A_MAKE:
            case RIGHT_MAKE:
            case D_MAKE:
                model.serial_is_pacman = !model.serial_is_pacman;
                serial_send_role();
                break;
            case ENTER_MAKE: {
                bool conflict = model.serial_connected &&
                                (model.serial_is_pacman == model.serial_remote_is_pacman);
                if (model.serial_connected && !conflict) {
                    serial_send(SERIAL_START);
                    model_start_game();
                }
                break;
            }
            case ESC_MAKE:
                model.serial_multiplayer = false;
                model.serial_connected   = false;
                model.state = STATE_MENU;
                break;
            default: break;
        }
        return;
    }

    /* local multiplayer — comportamento existente */
    switch (scancode) {
        case W_MAKE:
        case UP_MAKE:    model.mp_setup_cursor = 0; break;
        case S_MAKE:
        case DOWN_MAKE:  model.mp_setup_cursor = 1; break;
        case LEFT_MAKE:
        case A_MAKE:     mp_cycle(-1); break;
        case RIGHT_MAKE:
        case D_MAKE:     mp_cycle(+1); break;
        case ENTER_MAKE: model_start_game(); break;
        case ESC_MAKE:
            model.multiplayer = false;
            model.mp_pacman_input = INPUT_WASD;
            model.mp_blinky_input = INPUT_ARROWS;
            model.mp_setup_cursor = 0;
            model.state = STATE_MENU;
            break;
        default: break;
    }
}
