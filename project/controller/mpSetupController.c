/**
 * @file mpSetupController.c
 * @brief Multiplayer-setup input for both branches: serial role/ready handshake and
 *        local 2P control assignment.
 */
#include "controllerInternal.h"
#include "model/model.h"
#include "keys.h"
#include "serial/serial.h"
#include "serial/uart.h"

/**
 * @brief Announce our serial role immediately (on top of the 1 s heartbeat).
 *
 * Lets the other machine see a role change without waiting for the next beat.
 */
static void serial_send_role(void) {
    serial_send(model.serial.is_pacman ? SERIAL_ROLE_PACMAN : SERIAL_ROLE_GHOST);
}

/* --- Local multiplayer helpers --- */

/**
 * @brief Cycle the focused local-2P player's input scheme.
 *
 * Duplicates are allowed; an equal pick is flagged as a conflict that blocks START (see
 * render_mp_setup) instead of silently swapping the other player.
 * @param dir Direction to cycle (+1 / -1).
 */
static void mp_cycle(int dir) {
    InputScheme *focused = (model.ui.mp_setup_cursor == 0) ? &model.settings.mp_pacman_input : &model.settings.mp_blinky_input;
    *focused = (InputScheme)(((int)*focused + dir + INPUT_SCHEME_COUNT) % INPUT_SCHEME_COUNT);
}

/* --- Mouse handler --- */

void mp_setup_handle_mouse(struct packet *pp) {
    if (!ui_clicked(pp)) return;

    if (mode_is_serial()) {
        /* click on the PACMAN or GHOST button */
        int btn_w = 160, btn_gap = 40;
        int left_x  = (SCREEN_W - 2 * btn_w - btn_gap) / 2;
        int right_x = left_x + btn_w + btn_gap;
        if (model.ui.mouse_y >= GRID_START_Y && model.ui.mouse_y < GRID_START_Y + GRID_BTN_H) {
            bool old = model.serial.is_pacman;
            if (model.ui.mouse_x >= left_x  && model.ui.mouse_x < left_x  + btn_w) model.serial.is_pacman = true;
            if (model.ui.mouse_x >= right_x && model.ui.mouse_x < right_x + btn_w) model.serial.is_pacman = false;
            if (model.serial.is_pacman != old) {
                if (model.serial.local_ready) {
                    model.serial.local_ready = false;
                    serial_send(SERIAL_UNREADY);
                }
                serial_send_role();
            }
        }
        return;
    }

    /* local multiplayer — comportamento existente */
    for (int row = 0; row < 2; row++) {
        int row_y = GRID_START_Y + row * GRID_ROW_STEP;
        if (model.ui.mouse_y < row_y || model.ui.mouse_y >= row_y + GRID_BTN_H) continue;
        model.ui.mp_setup_cursor = row;
        for (int s = 0; s < INPUT_SCHEME_COUNT; s++) {
            int bx = GRID_BTNS_X + s * (GRID_BTN_W + GRID_BTN_GAP);
            if (model.ui.mouse_x >= bx && model.ui.mouse_x < bx + GRID_BTN_W) {
                InputScheme *focused = (row == 0) ? &model.settings.mp_pacman_input : &model.settings.mp_blinky_input;
                *focused = (InputScheme)s;   /* duplicates allowed; conflict blocks START */
            }
        }
    }
}

/* --- Keyboard handler --- */

void mp_setup_handle_kbd(uint8_t scancode) {
    if (mode_is_serial()) {
        switch (scancode) {
            case LEFT_MAKE:
            case A_MAKE:
            case RIGHT_MAKE:
            case D_MAKE:
                model.serial.is_pacman = !model.serial.is_pacman;
                /* Changing role while ready implicitly cancels ready. */
                if (model.serial.local_ready) {
                    model.serial.local_ready = false;
                    serial_send(SERIAL_UNREADY);
                }
                serial_send_role();
                break;
            case ENTER_MAKE: {
                bool conflict = model.serial.connected &&
                                (model.serial.is_pacman == model.serial.remote_is_pacman);
                if (!model.serial.connected || conflict) break;
                if (model.serial.local_ready) {
                    model.serial.local_ready = false;
                    serial_send(SERIAL_UNREADY);
                } else {
                    model.serial.local_ready = true;
                    serial_send(SERIAL_READY);
                    if (model.serial.remote_ready) {
                        serial_send(SERIAL_START);
                        model_start_game();
                    }
                }
                break;
            }
            case ESC_MAKE:
                serial_send(SERIAL_MENU);   /* tell the peer we're leaving */
                serial_state_disconnect();
                ui_enter_menu();
                break;
            default: break;
        }
        return;
    }

    /* local multiplayer — comportamento existente */
    switch (scancode) {
        case W_MAKE:
        case UP_MAKE:    model.ui.mp_setup_cursor = 0; break;
        case S_MAKE:
        case DOWN_MAKE:  model.ui.mp_setup_cursor = 1; break;
        case LEFT_MAKE:
        case A_MAKE:     mp_cycle(-1); break;
        case RIGHT_MAKE:
        case D_MAKE:     mp_cycle(+1); break;
        case ENTER_MAKE:
            if (model.settings.mp_pacman_input != model.settings.mp_blinky_input)
                model_start_game();
            break;
        case ESC_MAKE:
            model.mode = MODE_SINGLE;
            model.settings.mp_pacman_input = INPUT_WASD;
            model.settings.mp_blinky_input = INPUT_ARROWS;
            ui_enter_menu();
            break;
        default: break;
    }
}
