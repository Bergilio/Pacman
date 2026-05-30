#include "controller.h"
#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"

void game_handle_kbd(uint8_t scancode) {
    if (model.use_arrows && !model.multiplayer) {
        switch (scancode) {
            case UP_MAKE:    model.pacman.next_dir = DIR_UP;    break;
            case LEFT_MAKE:  model.pacman.next_dir = DIR_LEFT;  break;
            case DOWN_MAKE:  model.pacman.next_dir = DIR_DOWN;  break;
            case RIGHT_MAKE: model.pacman.next_dir = DIR_RIGHT; break;
            default: break;
        }
    } else if (!model.use_arrows && !model.multiplayer) {
        switch (scancode) {
            case W_MAKE: model.pacman.next_dir = DIR_UP;    break;
            case A_MAKE: model.pacman.next_dir = DIR_LEFT;  break;
            case S_MAKE: model.pacman.next_dir = DIR_DOWN;  break;
            case D_MAKE: model.pacman.next_dir = DIR_RIGHT; break;
            default: break;
        }
    } else if (model.multiplayer) {
        switch (scancode) {
            case W_MAKE: model.pacman.next_dir = DIR_UP;    break;
            case A_MAKE: model.pacman.next_dir = DIR_LEFT;  break;
            case S_MAKE: model.pacman.next_dir = DIR_DOWN;  break;
            case D_MAKE: model.pacman.next_dir = DIR_RIGHT; break;
            case UP_MAKE:    model.blinky.next_dir = DIR_UP;    break;
            case LEFT_MAKE:  model.blinky.next_dir = DIR_LEFT;  break;
            case DOWN_MAKE:  model.blinky.next_dir = DIR_DOWN;  break;
            case RIGHT_MAKE: model.blinky.next_dir = DIR_RIGHT; break;
            default: break;
        }
    }
    if (scancode == ESC_MAKE) {
        model.state = STATE_PAUSED;
        model.pause_selected = 0;
        model.mouse_x = PAUSE_OPT_X + PAUSE_OPT_W / 2;
        model.mouse_y = PAUSE_OPT_Y0 + PAUSE_OPT_H / 2;
    }
}

void controller_update_game(void) {
    if (model.state != STATE_PLAYING) return;

    pacman_update();
    if (model.speed_boost){
        pacman_update();
    }
    ghost_update_all();
    model_game_update();
}
