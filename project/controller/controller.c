#include "controller.h"
#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"
#include "serial/uart.h"

bool exit_game = false;

void controller_handle_kbd(uint8_t scancode) {
    switch (model.state) {
        case STATE_PLAYING:  game_handle_kbd(scancode);     break;
        case STATE_MENU:     menu_handle_kbd(scancode);      break;
        case STATE_PAUSED:   pause_handle_kbd(scancode);     break;
        case STATE_SETTINGS: settings_handle_kbd(scancode);  break;
        case STATE_WIN:
        case STATE_LOSE:     endscreen_handle_kbd(scancode); break;
        case STATE_MP_SETUP: mp_setup_handle_kbd(scancode);  break;
    }
}

void controller_handle_serial(uint8_t byte) {
    if (model.state == STATE_MP_SETUP && model.serial_multiplayer) {
        if (byte == SERIAL_ROLE_PACMAN) {
            model.serial_connected = true;
            model.serial_remote_is_pacman = true;
        } else if (byte == SERIAL_ROLE_GHOST) {
            model.serial_connected = true;
            model.serial_remote_is_pacman = false;
        } else if (byte == SERIAL_START) {
            model_start_game();
        }
    }
    else if (model.serial_multiplayer) {
        switch (byte) {
            case SERIAL_PAUSE:
                if (model.state == STATE_PLAYING) {
                    model.state = STATE_PAUSED;
                    model.pause_selected = 0;
                    model.mouse_x = PAUSE_OPT_X + PAUSE_OPT_W / 2;
                    model.mouse_y = PAUSE_OPT_Y0 + PAUSE_OPT_H / 2;
                }
                break;
            case SERIAL_RESUME:
                if (model.state == STATE_PAUSED) model.state = STATE_PLAYING;
                break;
            case SERIAL_RESTART:
                model_start_game();
                break;
            case SERIAL_MENU:
                model.serial_multiplayer = false;
                model.serial_connected   = false;
                model.state = STATE_MENU;
                break;
            case SERIAL_WIN:  model.state = STATE_WIN;  break;
            case SERIAL_LOSE: model.state = STATE_LOSE; break;
            default:
                if (model.state == STATE_PLAYING && byte <= DIR_RIGHT) {
                    Direction dir = (Direction) byte;
                    if (model.serial_is_pacman) model.blinky.next_dir = dir;
                    else                        model.pacman.next_dir  = dir;
                }
                break;
        }
    }
}

void controller_handle_mouse(struct packet *pp) {
    model.mouse_x += pp->delta_x;
    model.mouse_y -= pp->delta_y;

    if (model.mouse_x < 0)         model.mouse_x = 0;
    if (model.mouse_x >= SCREEN_W) model.mouse_x = SCREEN_W - 1;
    if (model.mouse_y < 0)         model.mouse_y = 0;
    if (model.mouse_y >= SCREEN_H) model.mouse_y = SCREEN_H - 1;

    switch (model.state) {
        case STATE_MENU:     menu_handle_mouse(pp);     break;
        case STATE_PAUSED:   pause_handle_mouse(pp);    break;
        case STATE_SETTINGS: settings_handle_mouse(pp);  break;
        case STATE_MP_SETUP: mp_setup_handle_mouse(pp);  break;
        default: break;
    }

    model.mouse_lb_prev = pp->lb;
}
