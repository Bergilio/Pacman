#include "controller.h"
#include "model/model.h"
#include "view/menu.h"
#include "mouse&keyboard/i8042.h"

int pause_selected = 0;

bool exit_game = false;

static void controller_activate_pause_option(void) {
    switch (pause_selected) {
        case PAUSE_MENU_OPTION_RESUME:
            model.state = STATE_PLAYING;
            break;
        case PAUSE_MENU_OPTION_RESTART:
            pause_selected = 0;
            model_start_game();
            break;
        case PAUSE_MENU_OPTION_EXIT:
            pause_selected = 0;
            model.state = STATE_MENU;
            model.menu_selected = MENU_SINGLEPLAYER;
            /* bug 4: reposicionar rato no centro de SINGLEPLAYER para não contaminar hover */
            model.mouse_x = MENU_OPT_X + MENU_OPT_W / 2;
            model.mouse_y = MENU_OPT_Y0 + MENU_OPT_H / 2;
            break;
        default:
            break;
    }
}

static void controller_activate_menu_option(void) {
    switch (model.menu_selected) {
        case MENU_SINGLEPLAYER: model_start_game(); break;
        case MENU_MULTIPLAYER:                      break;
        case MENU_SETTINGS: model.state = STATE_SETTINGS; break;
        case MENU_EXIT:         exit_game = true;   break;
        default:                                    break;
    }
}

void controller_handle_kbd(uint8_t scancode) {
    switch (model.state) {
        case STATE_PLAYING:
            if (model.use_arrows) {
                switch (scancode) {
                    case UP_MAKE:    model.pacman.next_dir = DIR_UP;    break;
                    case LEFT_MAKE:  model.pacman.next_dir = DIR_LEFT;  break;
                    case DOWN_MAKE:  model.pacman.next_dir = DIR_DOWN;  break;
                    case RIGHT_MAKE: model.pacman.next_dir = DIR_RIGHT; break;
                    default: break;
                }
            } else {
                switch (scancode) {
                    case W_MAKE: model.pacman.next_dir = DIR_UP;    break;
                    case A_MAKE: model.pacman.next_dir = DIR_LEFT;  break;
                    case S_MAKE: model.pacman.next_dir = DIR_DOWN;  break;
                    case D_MAKE: model.pacman.next_dir = DIR_RIGHT; break;
                    default: break;
                }
            }
            if (scancode == ESC_MAKE) {
                model.state = STATE_PAUSED;
                pause_selected = 0;
                model.mouse_x = PAUSE_OPT_X + PAUSE_OPT_W / 2;
                model.mouse_y = PAUSE_OPT_Y0 + PAUSE_OPT_H / 2;
            }
            break;

        case STATE_PAUSED:
            switch (scancode) {
                case ESC_MAKE: model.state = STATE_PLAYING; break;
                case W_MAKE:
                case UP_MAKE:
                    pause_selected = (pause_selected - 1 + PAUSE_MENU_OPTION_COUNT) % PAUSE_MENU_OPTION_COUNT; break;
                case S_MAKE:
                case DOWN_MAKE:
                    pause_selected = (pause_selected + 1) % PAUSE_MENU_OPTION_COUNT; break;
                case ENTER_MAKE:
                    controller_activate_pause_option();
                    break;
                default: break;
            }
            break;
        case STATE_MENU:
            switch (scancode) {
                case W_MAKE:
                case UP_MAKE:
                    if (model.menu_selected > 0) model.menu_selected--;
                    break;
                case S_MAKE:
                case DOWN_MAKE:
                    if (model.menu_selected < MENU_OPTION_COUNT - 1) model.menu_selected++;
                    break;
                case ENTER_MAKE:
                    controller_activate_menu_option();
                    break;
                case ESC_MAKE:
                    exit_game = true;
                    break;
                default: break;
            }
            break;
        case STATE_SETTINGS:
            switch (scancode) {
                case LEFT_MAKE:
                case A_MAKE:    model.use_arrows = false; break;
                case RIGHT_MAKE:
                case D_MAKE:    model.use_arrows = true;  break;
                case ESC_MAKE:
                case ENTER_MAKE: model.state = STATE_MENU; break;
                default: break;
            }
            break;
        case STATE_WIN:
        case STATE_LOSE:
            if (scancode == ENTER_MAKE || scancode == ESC_MAKE) {
                model.state = STATE_MENU;
                model.menu_selected = MENU_SINGLEPLAYER;
            }
            break;
    }
}

void controller_handle_mouse(struct packet *pp) {
    model.mouse_x += pp->delta_x;
    model.mouse_y -= pp->delta_y;

    if (model.mouse_x < 0)         model.mouse_x = 0;
    if (model.mouse_x >= SCREEN_W) model.mouse_x = SCREEN_W - 1;
    if (model.mouse_y < 0)         model.mouse_y = 0;
    if (model.mouse_y >= SCREEN_H) model.mouse_y = SCREEN_H - 1;

    /* confinar ao painel */
    if (model.state == STATE_PAUSED) {
        if (model.mouse_x < PAUSE_PANEL_X)                     model.mouse_x = PAUSE_PANEL_X;
        if (model.mouse_x > PAUSE_PANEL_X + PAUSE_PANEL_W - 1) model.mouse_x = PAUSE_PANEL_X + PAUSE_PANEL_W - 1;
        if (model.mouse_y < PAUSE_PANEL_Y)                     model.mouse_y = PAUSE_PANEL_Y;
        if (model.mouse_y > PAUSE_PANEL_Y + PAUSE_PANEL_H - 1) model.mouse_y = PAUSE_PANEL_Y + PAUSE_PANEL_H - 1;
    }

    if (model.state == STATE_MENU) {
        if (model.mouse_x >= MENU_OPT_X && model.mouse_x < MENU_OPT_X + MENU_OPT_W) {
            for (int i = 0; i < MENU_OPTION_COUNT; i++) {
                int y = MENU_OPT_Y0 + i * MENU_OPT_GAP;
                if (model.mouse_y >= y && model.mouse_y < y + MENU_OPT_H) {
                    model.menu_selected = (MenuOption) i;
                    break;
                }
            }
        }
        if (pp->lb && !model.mouse_lb_prev)
            controller_activate_menu_option();
    } else if (model.state == STATE_PAUSED) {
        if (model.mouse_x >= PAUSE_OPT_X && model.mouse_x < PAUSE_OPT_X + PAUSE_OPT_W) {
            for (int i = 0; i < PAUSE_MENU_OPTION_COUNT; i++) {
                int y = PAUSE_OPT_Y0 + i * PAUSE_OPT_GAP;
                if (model.mouse_y >= y && model.mouse_y < y + PAUSE_OPT_H) {
                    pause_selected = i;
                    break;
                }
            }
        }
        if (pp->lb && !model.mouse_lb_prev)
            controller_activate_pause_option();
    } else if (model.state == STATE_SETTINGS) {
        /* hover selecciona */
        if (model.mouse_y >= SETTINGS_BTN_Y && model.mouse_y < SETTINGS_BTN_Y + SETTINGS_BTN_H) {
            if (model.mouse_x >= SETTINGS_WASD_X && model.mouse_x < SETTINGS_WASD_X + SETTINGS_BTN_W)
                model.use_arrows = false;
            else if (model.mouse_x >= SETTINGS_ARR_X && model.mouse_x < SETTINGS_ARR_X + SETTINGS_BTN_W)
                model.use_arrows = true;
        }
    }

    model.mouse_lb_prev = pp->lb;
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
                if (is_opposite)
                    model.pacman.dir = model.pacman.next_dir;
            }

            // 2. Decision point handling
            if (entity_is_at_decision_point(&model.pacman)) {
                if (model.pacman.next_dir != DIR_NONE) {
                    if (entity_can_move(&model.pacman, model.pacman.next_dir, false)) {
                        model.pacman.dir = model.pacman.next_dir;
                    } else if (model.pacman.dir == DIR_NONE) {
                        model.pacman.last_dir = model.pacman.next_dir;
                    }
                }
                if (model.pacman.dir != DIR_NONE) {
                    if (!entity_can_move(&model.pacman, model.pacman.dir, false))
                        model.pacman.dir = DIR_NONE;
                }
            }

            // 3. Timers and Position Updates
            entity_update_position(&model.pacman);
            model.animation_tick++;
            model.ghost_release_timer++;

            // Manage global Scatter/Chase state-machine behavior waves
            if (!model.ghosts_scared) {
                model.mode_timer++;
                if (model.scatter_mode && model.mode_timer >= 180) {        // 3 seconds scatter cap
                    model.scatter_mode = false;
                    model.mode_timer = 0;
                } else if (!model.scatter_mode && model.mode_timer >= 1200) { // 20 seconds chase cap
                    model.scatter_mode = true;
                    model.mode_timer = 0;
                }
            }

            // 4. Scared timer countdown
            if (model.ghosts_scared) {
                model.scared_timer++;
                if (model.scared_timer >= 300) {
                    model.ghosts_scared = false;
                    model.scared_timer = 0;
                }
            }

            // 5. Boundary clamps
            if (model.pacman.x < 0) model.pacman.x = 0;
            if (model.pacman.y < 0) model.pacman.y = 0;
            if (model.pacman.x > SCREEN_W - PAC_SIZE) model.pacman.x = SCREEN_W - PAC_SIZE;
            if (model.pacman.y > SCREEN_H - PAC_SIZE) model.pacman.y = SCREEN_H - PAC_SIZE;

            // 6. Ghost AI movement
            if (model.ghosts_scared && model.animation_tick % 2 == 0) {
                ghost_move_random(&model.blinky, ghost_is_inside_house(&model.blinky));
                ghost_move_random(&model.pinky, ghost_is_inside_house(&model.pinky));
                ghost_move_random(&model.inky, ghost_is_inside_house(&model.inky));
                ghost_move_random(&model.clyde, ghost_is_inside_house(&model.clyde));
            } else if (!model.ghosts_scared) {
                
                // --- BLINKY (Red) ---
                if (ghost_is_inside_house(&model.blinky)) {
                    ghost_move_towards(&model.blinky, 13, 13, true);
                } else if (model.scatter_mode) {
                    ghost_move_towards(&model.blinky, 0, 27, false); // Target Top-Right corner
                } else {
                    ghost_move_towards(&model.blinky, pixel_to_row(model.pacman.y + 8), pixel_to_col(model.pacman.x + 8), false);
                }
                
                // --- PINKY (Pink) ---
                if (model.ghost_release_timer >= 180) {
                    if (ghost_is_inside_house(&model.pinky)) {
                        ghost_move_towards(&model.pinky, 13, 13, true);
                    } else if (model.scatter_mode) {
                        ghost_move_towards(&model.pinky, 0, 0, false); // Target Top-Left corner
                    } else {
                        int tr = pixel_to_row(model.pacman.y + 8);
                        int tc = pixel_to_col(model.pacman.x + 8);
                        switch (model.pacman.dir) {
                            case DIR_UP:    tr -= 4; break;
                            case DIR_DOWN:  tr += 4; break;
                            case DIR_LEFT:  tc -= 4; break;
                            case DIR_RIGHT: tc += 4; break;
                            default: break;
                        }
                        ghost_move_towards(&model.pinky, tr, tc, false);
                    }
                } else {
                    ghost_move_towards(&model.pinky, 16, 13, ghost_is_inside_house(&model.pinky));
                }

                // --- INKY (Cyan) ---
                if (model.ghost_release_timer >= 360) {
                    if (ghost_is_inside_house(&model.inky)) {
                        ghost_move_towards(&model.inky, 13, 13, true);
                    } else if (model.scatter_mode) {
                        ghost_move_towards(&model.inky, 35, 27, false); // Target Bottom-Right corner
                    } else {
                        int pr = pixel_to_row(model.pacman.y + 8);
                        int pc = pixel_to_col(model.pacman.x + 8);
                        switch (model.pacman.dir) {
                            case DIR_UP:    pr -= 2; break;
                            case DIR_DOWN:  pr += 2; break;
                            case DIR_LEFT:  pc -= 2; break;
                            case DIR_RIGHT: pc += 2; break;
                            default: break;
                        }
                        int br = pixel_to_row(model.blinky.y + 8);
                        int bc = pixel_to_col(model.blinky.x + 8);
                        ghost_move_towards(&model.inky, pr + (pr - br), pc + (pc - bc), false);
                    }
                } else {
                    ghost_move_towards(&model.inky, 16, 11, ghost_is_inside_house(&model.inky));
                }

                // --- CLYDE (Orange) ---
                if (model.ghost_release_timer >= 540) {
                    if (ghost_is_inside_house(&model.clyde)) {
                        ghost_move_towards(&model.clyde, 13, 13, true);
                    } else if (model.scatter_mode) {
                        ghost_move_towards(&model.clyde, 35, 0, false); // Target Bottom-Left corner
                    } else {
                        int dx = pixel_to_col(model.pacman.x + 8) - pixel_to_col(model.clyde.x + 8);
                        int dy = pixel_to_row(model.pacman.y + 8) - pixel_to_row(model.clyde.y + 8);
                        int tr, tc;
                        if (dx*dx + dy*dy > 64) {
                            tr = pixel_to_row(model.pacman.y + 8);
                            tc = pixel_to_col(model.pacman.x + 8);
                        } else {
                            tr = 35; tc = 0; // Use actual map layout maximum bottom row
                        }
                        ghost_move_towards(&model.clyde, tr, tc, false);
                    }
                } else {
                    ghost_move_towards(&model.clyde, 16, 15, ghost_is_inside_house(&model.clyde));
                }
            }

            // 7. Ghost collision
            if (model.lives > 0) {
                if (model_pacman_ghost_collision(&model.blinky) ||
                    model_pacman_ghost_collision(&model.pinky) ||
                    model_pacman_ghost_collision(&model.inky) ||
                    model_pacman_ghost_collision(&model.clyde)) {

                    if (model.ghosts_scared) {
                        if (model_pacman_ghost_collision(&model.blinky)) {
                            model.blinky.x = col_to_pixel(13) + 8;
                            model.blinky.y = row_to_pixel(13);
                            model.score += 200;
                        }
                        if (model_pacman_ghost_collision(&model.pinky)) {
                            model.pinky.x = col_to_pixel(13) + 8;
                            model.pinky.y = row_to_pixel(16);
                            model.score += 200;
                        }
                        if (model_pacman_ghost_collision(&model.inky)) {
                            model.inky.x = col_to_pixel(11) + 8;
                            model.inky.y = row_to_pixel(16);
                            model.score += 200;
                        }
                        if (model_pacman_ghost_collision(&model.clyde)) {
                            model.clyde.x = col_to_pixel(15) + 8;
                            model.clyde.y = row_to_pixel(16);
                            model.score += 200;
                        }
                    } else {
                        model.lives--;
                        if (model.lives <= 0)
                            model.state = STATE_LOSE;
                        else
                            model_reset_positions();
                    }
                }
            }

            // 8. Pellet eating
            pac_col = pixel_to_col(model.pacman.x + 8);
            pac_row = pixel_to_row(model.pacman.y + 8);
            {
                char cell = model_get_tile(pac_row, pac_col);
                if (cell == '.') {
                    model_set_tile(pac_row, pac_col, ' ');
                    model.score += 10;
                } else if (cell == 'o') {
                    model_set_tile(pac_row, pac_col, ' ');
                    model.score += 50;
                    model.ghosts_scared = true;
                    model.scared_timer = 0;
                }

                if (cell == '.' || cell == 'o') {
                    bool pellets_remaining = false;
                    for (int r = 0; r < 36 && !pellets_remaining; r++)
                        for (int c = 0; c < 28 && !pellets_remaining; c++)
                            if (model_get_tile(r, c) == '.' || model_get_tile(r, c) == 'o')
                                pellets_remaining = true;
                    if (!pellets_remaining)
                        model.state = STATE_WIN;
                }
            }
            break;

        case STATE_MENU:
        case STATE_PAUSED:
        case STATE_SETTINGS:
            break;
        case STATE_WIN:
        case STATE_LOSE:
            break;
    }
}
