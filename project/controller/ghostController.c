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

/* Scatter/Chase alternation plus the scared countdown. */
static void update_ghost_modes(void) {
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

    if (model.ghosts_scared) {
        model.scared_timer++;
        if (model.scared_timer >= SCARED_DURATION) {
            model.ghosts_scared = false;
            model.scared_timer = 0;
        }
    }
}

/* While scared the ghosts wander randomly at half speed (every other frame). */
static void update_scared_movement(void) {
    if (model.scared_timer % 2 != 0)
        return;

    if (model.multiplayer || model_is_serial_client())
        blinky_update();
    else if (!model.serial_multiplayer)
        ghost_move_random(&model.blinky, ghost_is_inside_house(&model.blinky));
    /* serial host: Blinky comes from the Ghost machine over serial */

    if (!model_is_serial_client()) {
        ghost_move_random(&model.pinky, ghost_is_inside_house(&model.pinky));
        ghost_move_random(&model.inky,  ghost_is_inside_house(&model.inky));
        ghost_move_random(&model.clyde, ghost_is_inside_house(&model.clyde));
    }
}

/* Blinky: player-controlled in local/serial-client play, classic AI in single
 * player; on the serial host his position arrives over serial, so leave him. */
static void update_blinky_ai(void) {
    if (model.multiplayer || model_is_serial_client()) {
        blinky_update();
        return;
    }
    if (model.serial_multiplayer)
        return;

    if (ghost_is_inside_house(&model.blinky)) {
        ghost_move_towards(&model.blinky, 13, 13, true);
    } else if (model.scatter_mode) {
        ghost_move_towards(&model.blinky, 0, 27, false);
    } else {
        ghost_move_towards(&model.blinky,
            pixel_to_row(model.pacman.y + 8),
            pixel_to_col(model.pacman.x + 8), false);
    }
}

/* --- PINKY (rosa): aims 4 tiles ahead of Pacman --- */
static void update_pinky(void) {
    if (model.ghost_release_timer < 180) {
        ghost_move_towards(&model.pinky, 16, 13, ghost_is_inside_house(&model.pinky));
        return;
    }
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
}

/* --- INKY (ciano): aims at the point mirrored through Blinky --- */
static void update_inky(void) {
    if (model.ghost_release_timer < 360) {
        ghost_move_towards(&model.inky, 16, 11, ghost_is_inside_house(&model.inky));
        return;
    }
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
}

/* --- CLYDE (laranja): chases up close, scatters when within 8 tiles --- */
static void update_clyde(void) {
    if (model.ghost_release_timer < 540) {
        ghost_move_towards(&model.clyde, 16, 15, ghost_is_inside_house(&model.clyde));
        return;
    }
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
}

void ghost_update_all(void) {
    if (model.freeze_active)
        return;

    update_ghost_modes();

    if (model.ghosts_scared) {
        update_scared_movement();
        return;
    }

    update_blinky_ai();

    /* The serial client has no AI authority over Pinky/Inky/Clyde — their
     * positions arrive from the host over serial, so there is nothing to do. */
    if (model_is_serial_client())
        return;

    update_pinky();
    update_inky();
    update_clyde();
}
