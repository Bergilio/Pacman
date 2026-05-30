#include "controller.h"
#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"

static void apply_input(InputScheme scheme, uint8_t scancode, Entity *entity) {
    if (scheme == INPUT_WASD) {
        switch (scancode) {
            case W_MAKE: entity->next_dir = DIR_UP;    break;
            case A_MAKE: entity->next_dir = DIR_LEFT;  break;
            case S_MAKE: entity->next_dir = DIR_DOWN;  break;
            case D_MAKE: entity->next_dir = DIR_RIGHT; break;
            default: break;
        }
    } else {
        switch (scancode) {
            case UP_MAKE:    entity->next_dir = DIR_UP;    break;
            case LEFT_MAKE:  entity->next_dir = DIR_LEFT;  break;
            case DOWN_MAKE:  entity->next_dir = DIR_DOWN;  break;
            case RIGHT_MAKE: entity->next_dir = DIR_RIGHT; break;
            default: break;
        }
    }
}

void game_handle_kbd(uint8_t scancode) {
    if (model.multiplayer) {
        apply_input(model.mp_pacman_input, scancode, &model.pacman);
        apply_input(model.mp_blinky_input, scancode, &model.blinky);
    } else {
        apply_input(model.sp_input, scancode, &model.pacman);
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
