#include "controllerInternal.h"
#include "model/model.h"

void blinky_update(void) {
    /* 1. Inversão imediata de direção */
    if (model.blinky.next_dir != DIR_NONE && model.blinky.dir != DIR_NONE) {
        bool is_opposite = false;
        if (model.blinky.dir == DIR_UP    && model.blinky.next_dir == DIR_DOWN)  is_opposite = true;
        if (model.blinky.dir == DIR_DOWN  && model.blinky.next_dir == DIR_UP)    is_opposite = true;
        if (model.blinky.dir == DIR_LEFT  && model.blinky.next_dir == DIR_RIGHT) is_opposite = true;
        if (model.blinky.dir == DIR_RIGHT && model.blinky.next_dir == DIR_LEFT)  is_opposite = true;
        if (is_opposite)
            model.blinky.dir = model.blinky.next_dir;
    }

    /* 2. Handling de decision point */
    if (entity_is_at_decision_point(&model.blinky)) {
        if (model.blinky.next_dir != DIR_NONE) {
            if (entity_can_move(&model.blinky, model.blinky.next_dir, false)) {
                model.blinky.dir = model.blinky.next_dir;
            } else if (model.blinky.dir == DIR_NONE) {
                model.blinky.last_dir = model.blinky.next_dir;
            }
        }
        if (model.blinky.dir != DIR_NONE) {
            if (!entity_can_move(&model.blinky, model.blinky.dir, false))
                model.blinky.dir = DIR_NONE;
        }
    }

    /* 3. Atualização de posição e timers */
    entity_update_position(&model.blinky);

    /* 4. Clamp aos limites do ecrã */
    if (model.blinky.x < 0)                   model.blinky.x = 0;
    if (model.blinky.y < 0)                   model.blinky.y = 0;
    if (model.blinky.x > SCREEN_W - PAC_SIZE) model.blinky.x = SCREEN_W - PAC_SIZE;
    if (model.blinky.y > SCREEN_H - PAC_SIZE) model.blinky.y = SCREEN_H - PAC_SIZE;
}


void ghost_update_all(void) {
    /* Scatter/Chase state-machine */
    if (model.freeze_active)
        return; 

    if (!model.ghosts_scared) {
        if (model.invisibility_active) {
            model.scatter_mode = true;
            model.mode_timer = 0;
        } else {
            model.mode_timer++;
            if (model.scatter_mode && model.mode_timer >= 180) {
                model.scatter_mode = false;
                model.mode_timer = 0;
            } else if (!model.scatter_mode && model.mode_timer >= 1200) {
                model.scatter_mode = true;
                model.mode_timer = 0;
            }
        }
    }

    /* Scared timer */
    if (model.ghosts_scared) {
        model.scared_timer++;
        if (model.scared_timer >= SCARED_DURATION) {
            model.ghosts_scared = false;
            model.scared_timer = 0;
        }
    }

    if (model.ghosts_scared) {
        if (model.scared_timer % 2 == 0) {
            if (model.multiplayer || model.serial_multiplayer) {
                blinky_update();
            } else {
                ghost_move_random(&model.blinky, ghost_is_inside_house(&model.blinky));
            }
            if (!(model.serial_multiplayer && !model.serial_is_pacman)) {
                ghost_move_random(&model.pinky,  ghost_is_inside_house(&model.pinky));
                ghost_move_random(&model.inky,   ghost_is_inside_house(&model.inky));
                ghost_move_random(&model.clyde,  ghost_is_inside_house(&model.clyde));
            }
        }
        return;
    }

    /* --- BLINKY (vermelho) --- */
    if (model.multiplayer || model.serial_multiplayer){
        blinky_update();
    }
    else if (ghost_is_inside_house(&model.blinky)) {
        ghost_move_towards(&model.blinky, 13, 13, true);
    } 
    else if (model.scatter_mode) {
        ghost_move_towards(&model.blinky, 0, 27, false);
    } 
    else {
        ghost_move_towards(&model.blinky,
            pixel_to_row(model.pacman.y + 8),
            pixel_to_col(model.pacman.x + 8), false);
    }

    /* Ghost machine (serial client) has no AI authority over Pinky/Inky/Clyde.
     * Their positions and directions are set directly from serial data received
     * from the Pacman machine (host).  Nothing to compute here. */
    if (model.serial_multiplayer && !model.serial_is_pacman) return;

    /* --- PINKY (rosa) --- */
    if (model.ghost_release_timer >= 180) {
        if (ghost_is_inside_house(&model.pinky)) {
            ghost_move_towards(&model.pinky, 13, 13, true);
        } else if (model.scatter_mode) {
            ghost_move_towards(&model.pinky, 0, 0, false);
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

    /* --- INKY (ciano) --- */
    if (model.ghost_release_timer >= 360) {
        if (ghost_is_inside_house(&model.inky)) {
            ghost_move_towards(&model.inky, 13, 13, true);
        } else if (model.scatter_mode) {
            ghost_move_towards(&model.inky, 35, 27, false);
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

    /* --- CLYDE (laranja) --- */
    if (model.ghost_release_timer >= 540) {
        if (ghost_is_inside_house(&model.clyde)) {
            ghost_move_towards(&model.clyde, 13, 13, true);
        } else if (model.scatter_mode) {
            ghost_move_towards(&model.clyde, 35, 0, false);
        } else {
            int dx = pixel_to_col(model.pacman.x + 8) - pixel_to_col(model.clyde.x + 8);
            int dy = pixel_to_row(model.pacman.y + 8) - pixel_to_row(model.clyde.y + 8);
            int tr, tc;
            if (dx*dx + dy*dy > 64) {
                tr = pixel_to_row(model.pacman.y + 8);
                tc = pixel_to_col(model.pacman.x + 8);
            } else {
                tr = 35; tc = 0;
            }
            ghost_move_towards(&model.clyde, tr, tc, false);
        }
    } else {
        ghost_move_towards(&model.clyde, 16, 15, ghost_is_inside_house(&model.clyde));
    }
}
