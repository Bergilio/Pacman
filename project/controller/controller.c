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
    int pac_col, pac_row;

    switch (model.state) {
        case STATE_PLAYING:
            // 1. Immediate reverse direction check
            if (model.pacman.next_dir != DIR_NONE && model.pacman.dir != DIR_NONE) {
                bool is_opposite = false;
                if (model.pacman.dir == DIR_UP && model.pacman.next_dir == DIR_DOWN) is_opposite = true;
                if (model.pacman.dir == DIR_DOWN && model.pacman.next_dir == DIR_UP) is_opposite = true;
                if (model.pacman.dir == DIR_LEFT && model.pacman.next_dir == DIR_RIGHT) is_opposite = true;
                if (model.pacman.dir == DIR_RIGHT && model.pacman.next_dir == DIR_LEFT) is_opposite = true;
                
                if (is_opposite) {
                    model.pacman.dir = model.pacman.next_dir;
                }
            }

            // 2. Determine if Pac-Man is at a decision point (grid alignment)
            bool is_decision_point = false;
            if (model.pacman.dir == DIR_NONE) {
                is_decision_point = true;
            } else if (model.pacman.dir == DIR_LEFT || model.pacman.dir == DIR_RIGHT) {
                is_decision_point = ((model.pacman.x - MAP_X_OFFSET) % TILE_SIZE == 0);
            } else if (model.pacman.dir == DIR_UP || model.pacman.dir == DIR_DOWN) {
                is_decision_point = ((model.pacman.y - MAP_Y_OFFSET) % TILE_SIZE == 0);
            }

            if (is_decision_point) {
                int col = pixel_to_col(model.pacman.x + 8);
                int row = pixel_to_row(model.pacman.y + 8);

                // Try to turn in the requested next_dir
                if (model.pacman.next_dir != DIR_NONE) {
                    int next_col = col;
                    int next_row = row;
                    switch (model.pacman.next_dir) {
                        case DIR_UP:    next_row--; break;
                        case DIR_DOWN:  next_row++; break;
                        case DIR_LEFT:  next_col--; break;
                        case DIR_RIGHT: next_col++; break;
                        default: break;
                    }
                    if (!model_is_wall_tile(next_row, next_col)) {
                        model.pacman.dir = model.pacman.next_dir;
                    } else if (model.pacman.dir == DIR_NONE) {
                        model.pacman.last_dir = model.pacman.next_dir;
                    }
                }

                // Check if path in current dir is open, otherwise stop
                if (model.pacman.dir != DIR_NONE) {
                    int next_col = col;
                    int next_row = row;
                    switch (model.pacman.dir) {
                        case DIR_UP:    next_row--; break;
                        case DIR_DOWN:  next_row++; break;
                        case DIR_LEFT:  next_col--; break;
                        case DIR_RIGHT: next_col++; break;
                        default: break;
                    }
                    if (model_is_wall_tile(next_row, next_col)) {
                        model.pacman.dir = DIR_NONE;
                    }
                }
            }

            // 3. Update position if moving
            if (model.pacman.dir != DIR_NONE) {
                model.pacman.last_dir = model.pacman.dir;
                switch (model.pacman.dir) {
                    case DIR_UP:    model.pacman.y--; break;
                    case DIR_DOWN:  model.pacman.y++; break;
                    case DIR_LEFT:  model.pacman.x--; break;
                    case DIR_RIGHT: model.pacman.x++; break;
                    default: break;
                }
            }
            model.animation_tick++;

            // Map-boundaries safety clamps
            if (model.pacman.x < 0) model.pacman.x = 0;
            if (model.pacman.y < 0) model.pacman.y = 0;
            if (model.pacman.x > SCREEN_W - PAC_SIZE) model.pacman.x = SCREEN_W - PAC_SIZE;
            if (model.pacman.y > SCREEN_H - PAC_SIZE) model.pacman.y = SCREEN_H - PAC_SIZE;

            // Pellet eating logic
            pac_col = pixel_to_col(model.pacman.x + 8);
            pac_row = pixel_to_row(model.pacman.y + 8);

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
