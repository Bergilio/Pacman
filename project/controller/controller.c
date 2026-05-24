#include "controller.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"

bool exit_game = false;

void controller_handle_kbd(uint8_t scancode) {
    switch (model.state) {
        case STATE_PLAYING:
            switch (scancode) {
                case W_MAKE:   model.pacman.next_dir = DIR_UP;    break;
                case A_MAKE:   model.pacman.next_dir = DIR_LEFT;  break;
                case S_MAKE:   model.pacman.next_dir = DIR_DOWN;  break;
                case D_MAKE:   model.pacman.next_dir = DIR_RIGHT; break;
                case ESC_MAKE: exit_game = true;                  break;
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
    int pac_col, pac_row;

    switch (model.state) {
        case STATE_PLAYING:
            // 1. Immediate reverse direction check
            if (model.pacman.next_dir != DIR_NONE && model.pacman.dir != DIR_NONE) {
                bool is_opposite = false;
                if (model.pacman.dir == DIR_UP    && model.pacman.next_dir == DIR_DOWN)  is_opposite = true;
                if (model.pacman.dir == DIR_DOWN  && model.pacman.next_dir == DIR_UP)    is_opposite = true;
                if (model.pacman.dir == DIR_LEFT  && model.pacman.next_dir == DIR_RIGHT) is_opposite = true;
                if (model.pacman.dir == DIR_RIGHT && model.pacman.next_dir == DIR_LEFT)  is_opposite = true;

                if (is_opposite) {
                    model.pacman.dir = model.pacman.next_dir;
                }
            }

            // 2. Determine if Pac-Man is at a decision point (grid alignment)
            if (entity_is_at_decision_point(&model.pacman)) {
                // Try to turn in the requested next_dir
                if (model.pacman.next_dir != DIR_NONE) {
                    if (entity_can_move(&model.pacman, model.pacman.next_dir, false)) {
                        model.pacman.dir = model.pacman.next_dir;
                    } else if (model.pacman.dir == DIR_NONE) {
                        model.pacman.last_dir = model.pacman.next_dir;
                    }
                }

                // Check if path in current dir is open, otherwise stop
                if (model.pacman.dir != DIR_NONE) {
                    if (!entity_can_move(&model.pacman, model.pacman.dir, false)) {
                        model.pacman.dir = DIR_NONE;
                    }
                }
            }

            // 3. Update position
            entity_update_position(&model.pacman);
            model.animation_tick++;

            // 4. Boundary clamps
            if (model.pacman.x < 0)                    model.pacman.x = 0;
            if (model.pacman.y < 0)                    model.pacman.y = 0;
            if (model.pacman.x > SCREEN_W - PAC_SIZE)  model.pacman.x = SCREEN_W - PAC_SIZE;
            if (model.pacman.y > SCREEN_H - PAC_SIZE)  model.pacman.y = SCREEN_H - PAC_SIZE;

            // 5. Ghost collision (only when still alive)
            if (model.lives > 0) {
                if (model_pacman_ghost_collision(&model.blinky) ||
                    model_pacman_ghost_collision(&model.pinky)  ||
                    model_pacman_ghost_collision(&model.inky)   ||
                    model_pacman_ghost_collision(&model.clyde)) {

                    model.lives--;
                    if (model.lives <= 0) {
                        model.state = STATE_LOSE;
                    } else {
                        model_reset_positions();
                    }
                }
            }

            // 6. Pellet eating
            pac_col = pixel_to_col(model.pacman.x + 8);
            pac_row = pixel_to_row(model.pacman.y + 8);

            char cell = model_get_tile(pac_row, pac_col);
            if (cell == '.') {
                model_set_tile(pac_row, pac_col, ' ');
                model.score += 10;
            } else if (cell == 'o') {
                model_set_tile(pac_row, pac_col, ' ');
                model.score += 50;
}

        case STATE_MENU:
        case STATE_WIN:
        case STATE_LOSE:
            break;
    }
}
