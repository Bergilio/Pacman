#include "model.h"

/* ====================================================================== */
/*  Movement primitives                                                   */
/* ====================================================================== */

static bool ghost_is_inside_house(const Entity *ghost) {
    int col = entity_col(ghost);
    int row = entity_row(ghost);
    return (row >= 14 && row <= 18 && col >= 10 && col <= 17);
}

/* Greedy one-step move toward a target tile (or away from it when fleeing):
 * pick the legal, non-reversing direction with the best squared distance, and
 * only reverse when boxed in. */
static void ghost_move(Entity *ghost, int target_row, int target_col,
                       bool allow_ghost_door, bool flee) {
    static const Direction dirs[4] = { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT };

    if (!entity_is_at_decision_point(ghost)) {
        entity_update_position(ghost);
        return;
    }

    Direction best_dir = DIR_NONE;
    int best_dist = flee ? -1 : 999999;

    for (int i = 0; i < 4; i++) {
        if (dirs[i] == dir_opposite(ghost->dir)) continue;
        if (!entity_can_move(ghost, dirs[i], allow_ghost_door)) continue;

        int dr = entity_row(ghost) + DROW[dirs[i]] - target_row;
        int dc = entity_col(ghost) + DCOL[dirs[i]] - target_col;
        int dist = dr * dr + dc * dc;

        if (flee ? dist > best_dist : dist < best_dist) {
            best_dist = dist;
            best_dir  = dirs[i];
        }
    }

    if (best_dir != DIR_NONE)
        ghost->dir = best_dir;
    else if (entity_can_move(ghost, dir_opposite(ghost->dir), allow_ghost_door))
        ghost->dir = dir_opposite(ghost->dir);

    entity_update_position(ghost);
}

/* Scared wandering: flee a point jittered around Pacman, so the ghosts scatter
 * apart instead of clumping onto the same escape route. */
static void ghost_move_scared(Entity *ghost, bool allow_ghost_door) {
    int noise = (ghost->x * 7 + ghost->y * 13 + effect_timer(EFF_SCARED)) % 5;
    ghost_move(ghost, entity_row(&model.pacman) + noise,
                      entity_col(&model.pacman) + noise, allow_ghost_door, true);
}

/* ====================================================================== */
/*  Player-controlled Blinky (local 2P + serial client)                   */
/* ====================================================================== */

/* Frozen still, half speed while scared.  Shared by local 2P (via
 * ghost_update_all) and the serial client. */
void blinky_drive(void) {
    Entity *b = &model.ghosts[GHOST_BLINKY];
    if (b->eaten) return;
    if (effect_on(EFF_FREEZE)) return;
    if (effect_on(EFF_SCARED) && effect_timer(EFF_SCARED) % 2 != 0) return;
    /* Player Blinky may cross the house gate only while inside — enough to climb
     * out after being eaten, but he can't duck back in to hide or be farmed. */
    entity_step_controlled(b, ghost_is_inside_house(b));
}

/* ====================================================================== */
/*  AI: scatter/chase cycle + per-ghost targeting                         */
/* ====================================================================== */

/* Scatter/Chase alternation.  Scared is a timed effect (counted in
 * effects_tick), so it isn't handled here. */
static void update_scatter_chase(void) {
    if (effect_on(EFF_SCARED))
        return;

    if (effect_on(EFF_INVIS)) {
        model.ghost_ai.scatter_mode = true;
        model.ghost_ai.mode_timer = 0;
    } else {
        model.ghost_ai.mode_timer++;
        if (model.ghost_ai.scatter_mode && model.ghost_ai.mode_timer >= GHOST_SCATTER_FRAMES) {
            model.ghost_ai.scatter_mode = false;
            model.ghost_ai.mode_timer = 0;
        } else if (!model.ghost_ai.scatter_mode && model.ghost_ai.mode_timer >= GHOST_CHASE_FRAMES) {
            model.ghost_ai.scatter_mode = true;
            model.ghost_ai.mode_timer = 0;
        }
    }
}

/* Pacman's current tile — the basis for every chase target. */
static void pacman_tile(int *pr, int *pc) {
    *pr = entity_row(&model.pacman);
    *pc = entity_col(&model.pacman);
}

/* BLINKY (vermelho): straight at Pacman. */
static void blinky_chase(int *tr, int *tc) {
    pacman_tile(tr, tc);
}

/* PINKY (rosa): 4 tiles ahead of Pacman. */
static void pinky_chase(int *tr, int *tc) {
    int pr, pc; pacman_tile(&pr, &pc);
    switch (model.pacman.dir) {
        case DIR_UP:    pr -= 4; break;
        case DIR_DOWN:  pr += 4; break;
        case DIR_LEFT:  pc -= 4; break;
        case DIR_RIGHT: pc += 4; break;
        default: break;
    }
    *tr = pr; *tc = pc;
}

/* INKY (ciano): the point 2 tiles ahead of Pacman, mirrored through Blinky. */
static void inky_chase(int *tr, int *tc) {
    int pr, pc; pacman_tile(&pr, &pc);
    switch (model.pacman.dir) {
        case DIR_UP:    pr -= 2; break;
        case DIR_DOWN:  pr += 2; break;
        case DIR_LEFT:  pc -= 2; break;
        case DIR_RIGHT: pc += 2; break;
        default: break;
    }
    int br = entity_row(&model.ghosts[GHOST_BLINKY]);
    int bc = entity_col(&model.ghosts[GHOST_BLINKY]);
    *tr = pr + (pr - br);
    *tc = pc + (pc - bc);
}

/* CLYDE (laranja): chases up close, flees to his corner within 8 tiles. */
static void clyde_chase(int *tr, int *tc) {
    int pr, pc; pacman_tile(&pr, &pc);
    int dr = pr - entity_row(&model.ghosts[GHOST_CLYDE]);
    int dc = pc - entity_col(&model.ghosts[GHOST_CLYDE]);
    if (dr * dr + dc * dc > 64) {
        *tr = pr; *tc = pc;
    } else {
        *tr = 35; *tc = 0;   /* his scatter corner */
    }
}

typedef void (*ChaseFn)(int *tr, int *tc);

typedef struct {
    uint32_t  release_delay;        /* frames to wait in the house before leaving */
    int       spawn_row, spawn_col; /* start-of-life + sent-home-when-eaten tile */
    Direction spawn_dir;            /* facing on (re)spawn; Blinky overridden by mode */
    int       exit_row, exit_col;   /* target while still waiting to be released */
    int       scatter_row, scatter_col;
    ChaseFn   chase;                /* where this ghost heads in chase mode */
} GhostDesc;

/* Indexed by GhostId, in lockstep with model.ghosts[]. */
static const GhostDesc ghost_table[GHOST_COUNT] = {
    /* Blinky leaves immediately (delay 0), so its exit cell is never used.  He
     * spawns INSIDE the house: when eaten he returns here, out of Pacman's reach,
     * so a passive player-Blinky can't be farmed for score at the door. */
    [GHOST_BLINKY] = { 0,                     15, 13, DIR_LEFT, 16, 13,  0, 27, blinky_chase },
    [GHOST_PINKY]  = { GHOST_RELEASE_STEP,    16, 13, DIR_UP,   16, 13,  0,  0, pinky_chase  },
    [GHOST_INKY]   = { 2 * GHOST_RELEASE_STEP,16, 11, DIR_UP,   16, 11, 35, 27, inky_chase   },
    [GHOST_CLYDE]  = { 3 * GHOST_RELEASE_STEP,16, 15, DIR_UP,   16, 15, 35,  0, clyde_chase  },
};

void ghost_send_home(GhostId id) {
    const GhostDesc *d = &ghost_table[id];
    model.ghosts[id].x = col_to_pixel(d->spawn_col) + ENTITY_CENTER;
    model.ghosts[id].y = row_to_pixel(d->spawn_row);
}

/* Eaten ghost: navigate back into the house at double speed, revive at the
 * bottom of the interior (row 18). */
void update_eaten_ghost(GhostId id) {
    Entity *ghost = &model.ghosts[id];
    int row = entity_row(ghost);
    int col = entity_col(ghost);
    if (row >= 18 && row <= 19 && col >= 10 && col <= 17) {
        ghost->eaten = false;
        ghost->dir   = DIR_UP;
        return;
    }
    ghost_move(ghost, 18, 13, true, false);
}

void ghosts_reset_positions(void) {
    for (int i = 0; i < GHOST_COUNT; i++) {
        Entity *g = &model.ghosts[i];
        ghost_send_home((GhostId) i);
        g->dir = g->last_dir = ghost_table[i].spawn_dir;
        g->next_dir = DIR_NONE;
        g->eaten = false;
    }
    /* Blinky faces left and starts moving as AI, but stands still when a human
     * drives it (local 2P or serial). */
    if (blinky_is_player_controlled()) {
        Entity *b = &model.ghosts[GHOST_BLINKY];
        b->dir = DIR_NONE;
        b->next_dir = DIR_NONE;
        b->last_dir = DIR_RIGHT;
    }
}

/* One AI ghost's move for this frame: wait -> regroup -> scatter -> chase. */
static void ghost_ai_step(GhostId id) {
    const GhostDesc *d = &ghost_table[id];
    Entity *g = &model.ghosts[id];
    if (g->eaten) return;

    if (model.ghost_ai.release_timer < d->release_delay) {
        ghost_move(g, d->exit_row, d->exit_col, ghost_is_inside_house(g), false);
        return;
    }
    if (ghost_is_inside_house(g)) {
        ghost_move(g, GHOST_HOUSE_ROW, GHOST_HOUSE_COL, true, false);
    } else if (model.ghost_ai.scatter_mode) {
        ghost_move(g, d->scatter_row, d->scatter_col, false, false);
    } else {
        int tr, tc;
        d->chase(&tr, &tc);
        ghost_move(g, tr, tc, false, false);
    }
}

/*
 * AI ghost update — runs on the host / single-player / local 2P.  The serial
 * client drives only Blinky (blinky_drive) and never calls this.
 */
void ghost_update_all(void) {
    if (effect_on(EFF_FREEZE))
        return;

    /* Eaten ghosts navigate back to their spawn at double speed.
     * In serial mode the host does not navigate Blinky — the client owns it. */
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (!model.ghosts[i].eaten) continue;
        if (mode_is_serial() && i == GHOST_BLINKY) continue;
        update_eaten_ghost((GhostId) i);
        update_eaten_ghost((GhostId) i);
    }

    update_scatter_chase();

    /* Blinky: player-driven in local 2P; AI in single-player; in serial the host
     * receives it from the Ghost machine, so it isn't moved here. */
    if (mode_is_local_2p() && !model.ghosts[GHOST_BLINKY].eaten)
        blinky_drive();

    if (effect_on(EFF_SCARED)) {
        /* Scared: everyone wanders at half speed. */
        if (effect_timer(EFF_SCARED) % 2 == 0) {
            for (int i = 0; i < GHOST_COUNT; i++) {
                if (i == GHOST_BLINKY && blinky_is_player_controlled())
                    continue;
                Entity *g = &model.ghosts[i];
                if (g->eaten) continue;
                ghost_move_scared(g, ghost_is_inside_house(g));
            }
        }
        return;
    }

    if (model.mode == MODE_SINGLE)
        ghost_ai_step(GHOST_BLINKY);   /* single-player Blinky */

    ghost_ai_step(GHOST_PINKY);
    ghost_ai_step(GHOST_INKY);
    ghost_ai_step(GHOST_CLYDE);
}
