#include "controller.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"

bool exit_game = false;

void controller_handle_kbd(uint8_t scancode) {
    switch (model.state) {
        case STATE_PLAYING:
            switch (scancode) {
                case W_MAKE:   model.pacman.dir = DIR_UP;    break;
                case A_MAKE:   model.pacman.dir = DIR_LEFT;  break;
                case S_MAKE:   model.pacman.dir = DIR_DOWN;  break;
                case D_MAKE:   model.pacman.dir = DIR_RIGHT; break;
                case ESC_MAKE: exit_game = true;             break;
                default: break;
            }
            break;
        case STATE_MENU:
        case STATE_WIN:
        case STATE_LOSE:
            if (scancode == ESC_MAKE) {
                exit_game = true;
            }
            break;
    }
}

void controller_update_game(void) {
    int16_t next_x, next_y;
    int pac_col, pac_row;

    switch (model.state) {
        case STATE_PLAYING:
            next_x = model.pacman.x;
            next_y = model.pacman.y;

            // Increment chomp animation tick if moving
            if (model.pacman.dir != DIR_NONE) {
                model.animation_tick++;
            }

            switch (model.pacman.dir) {
                case DIR_UP:    next_y--; break;
                case DIR_DOWN:  next_y++; break;
                case DIR_LEFT:  next_x--; break;
                case DIR_RIGHT: next_x++; break;
                default: break;
            }

            // Reject movement if it would hit a wall
            if (!model_collides_with_wall(next_x, next_y)) {
                model.pacman.x = next_x;
                model.pacman.y = next_y;
            }

            // Map-boundaries safety clamps
            if (model.pacman.x < 0) model.pacman.x = 0;
            if (model.pacman.y < 0) model.pacman.y = 0;
            if (model.pacman.x > SCREEN_W - PAC_SIZE) model.pacman.x = SCREEN_W - PAC_SIZE;
            if (model.pacman.y > SCREEN_H - PAC_SIZE) model.pacman.y = SCREEN_H - PAC_SIZE;

            // Pellet eating logic
            pac_col = (model.pacman.x - 176 + 8) / 16;
            pac_row = (model.pacman.y - 12 + 8) / 16;

            if (pac_col >= 0 && pac_col < 28 && pac_row >= 0 && pac_row < 36) {
                char cell = model.map[pac_row][pac_col];
                if (cell == '.' || cell == 'o') {
                    model.map[pac_row][pac_col] = ' ';
                }
            }
            break;

        case STATE_MENU:
        case STATE_WIN:
        case STATE_LOSE:
            break;
    }
}
