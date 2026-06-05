/**
 * @file ghostModel.c
 * @brief Ghost simulation: movement primitives, the scatter/chase cycle, per-ghost
 *        targeting AI, the human-driven Blinky and eaten-ghost return-to-house logic.
 *
 * The four ghosts share one greedy one-step mover (ghost_move) and a descriptor table
 * (ghost_table) that holds each ghost's release delay, spawn/scatter tiles and chase
 * function. ghost_update_all() runs the whole flock on the host/single-player/local-2P;
 * the serial client instead drives only Blinky via blinky_drive().
 */
#include "model.h"

/* ====================================================================== */
/*  Movement primitives                                                   */
/* ====================================================================== */

/**
 * @brief Whether a ghost is currently within the ghost-house interior.
 * @param ghost The ghost to test.
 * @return true if inside the house.
 */
static bool ghost_is_inside_house(const Entity *ghost) {
    int col = entity_col(ghost);
    int row = entity_row(ghost);
    return (row >= 14 && row <= 18 && col >= 10 && col <= 17);
}

/**
 * @brief Greedy one-step move toward a target tile (or away from it when fleeing).
 *
 * At a decision point it picks the legal, non-reversing direction with the best squared
 * distance to the target, only reversing when boxed in; otherwise it just advances.
 * @param ghost The ghost to move.
 * @param target_row Target tile row.
 * @param target_col Target tile column.
 * @param allow_ghost_door Whether the '=' house gate is passable this move.
 * @param flee If true, maximise distance to the target instead of minimising it.
 */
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

/**
 * @brief Scared wandering: flee a point jittered around Pacman.
 *
 * The per-ghost noise term spreads the ghosts apart instead of clumping them onto the
 * same escape route.
 * @param ghost The ghost to move.
 * @param allow_ghost_door Whether the house gate is passable this move.
 */
static void ghost_move_scared(Entity *ghost, bool allow_ghost_door) {
    int noise = (ghost->x * 7 + ghost->y * 13 + effect_timer(EFF_SCARED)) % 5;
    ghost_move(ghost, entity_row(&model.pacman) + noise,
                      entity_col(&model.pacman) + noise, allow_ghost_door, true);
}

/* ====================================================================== */
/*  Player-controlled Blinky (local 2P + serial client)                   */
/* ====================================================================== */

/* Frozen still, half speed while scared.  Shared by local 2P (via
 * ghost_update_all) and the serial client.  (API documented in ghost.h.) */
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

/**
 * @brief Advance the scatter/chase phase cycle for the flock.
 *
 * Scared is a timed effect (counted in effects_tick), so it isn't handled here; while
 * INVIS is active the ghosts are pinned in scatter.
 */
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

/**
 * @brief Pacman's current tile — the basis for every chase target.
 * @param pr Out: Pacman's row.
 * @param pc Out: Pacman's column.
 */
static void pacman_tile(int *pr, int *pc) {
    *pr = entity_row(&model.pacman);
    *pc = entity_col(&model.pacman);
}

/**
 * @brief BLINKY (red) chase target: straight at Pacman's tile.
 * @param tr Out: target row.
 * @param tc Out: target column.
 */
static void blinky_chase(int *tr, int *tc) {
    pacman_tile(tr, tc);
}

/**
 * @brief PINKY (pink) chase target: 4 tiles ahead of Pacman.
 * @param tr Out: target row.
 * @param tc Out: target column.
 */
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

/**
 * @brief INKY (cyan) chase target: the point 2 tiles ahead of Pacman, mirrored through Blinky.
 * @param tr Out: target row.
 * @param tc Out: target column.
 */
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

/**
 * @brief CLYDE (orange) chase target: chases up close, but flees to his corner within 8 tiles.
 * @param tr Out: target row.
 * @param tc Out: target column.
 */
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

/** @brief A ghost's chase-target function: writes the target tile via the out-params. */
typedef void (*ChaseFn)(int *tr, int *tc);

/** @brief Per-ghost constant descriptor: release timing, spawn/scatter tiles and chase AI. */
typedef struct {
    uint32_t  release_delay;        /**< Frames to wait in the house before leaving. */
    int       spawn_row, spawn_col; /**< Start-of-life and sent-home-when-eaten tile. */
    Direction spawn_dir;            /**< Facing on (re)spawn; Blinky's is overridden by mode. */
    int       exit_row, exit_col;   /**< Target while still waiting to be released. */
    int       scatter_row, scatter_col; /**< Scatter-mode corner target. */
    ChaseFn   chase;                /**< Where this ghost heads in chase mode. */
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

/* ====================================================================== */
/*  Eaten-ghost ("eyes") return: BFS shortest path back to the house       */
/* ====================================================================== */

/* The eyes' destination tile (bottom of the house interior). */
#define EYE_HOME_ROW 18
#define EYE_HOME_COL 13

/* Distance, in tiles, from every walkable tile to EYE_HOME, filled by a BFS
 * flood-fill from the house. Unlike the greedy Euclidean mover the AI ghosts use, a
 * BFS distance field has no local minima except the goal: descending it always
 * yields the true shortest path home, with none of the back-and-forth jitter the
 * eyes showed near the gate. (Greedy is kept for the chase AI on purpose — its
 * imperfection is the authentic Pac-Man behaviour that gives each ghost its
 * personality; the eyes are a non-gameplay return transition, so there only a clean
 * path matters.) Built lazily from the live map and rebuilt via eyes_path_invalidate
 * whenever a wall is broken ('#'->'*'), so it never goes stale. */
static int  eye_dist[MAP_ROWS][MAP_COLS];
static bool eye_dist_ready = false;

static const Direction dirs4[4] = { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT };

void eyes_path_invalidate(void) {
    eye_dist_ready = false;
}

/**
 * @brief (Re)build the eyes' distance field by a BFS flood-fill from the house tile.
 *
 * Fills eye_dist with each reachable tile's tile-distance to EYE_HOME over the live
 * map (walls block; the '=' gate and broken '*' walls are passable), wrapping at the
 * side tunnel. Unreachable tiles stay -1. Cheap (~1000 tiles) and run only on first
 * use or after eyes_path_invalidate, so it is never on a hot path.
 */
static void eye_dist_build(void) {
    for (int r = 0; r < MAP_ROWS; r++)
        for (int c = 0; c < MAP_COLS; c++)
            eye_dist[r][c] = -1;

    static int queue[MAP_ROWS * MAP_COLS];   /* FIFO of tile indices r*COLS+c */
    int head = 0, tail = 0;

    eye_dist[EYE_HOME_ROW][EYE_HOME_COL] = 0;
    queue[tail++] = EYE_HOME_ROW * MAP_COLS + EYE_HOME_COL;

    while (head < tail) {
        int cur = queue[head++];
        int r = cur / MAP_COLS, c = cur % MAP_COLS;
        for (int i = 0; i < 4; i++) {
            int nr = r + DROW[dirs4[i]];
            int nc = c + DCOL[dirs4[i]];
            if (nr < 0 || nr >= MAP_ROWS) continue;
            if (nc < 0)          nc = MAP_COLS - 1;  /* tunnel wrap */
            if (nc >= MAP_COLS)  nc = 0;
            if (eye_dist[nr][nc] != -1) continue;    /* already visited */
            if (model.map[nr][nc] == '#') continue;  /* wall ('=' gate stays passable) */
            eye_dist[nr][nc] = eye_dist[r][c] + 1;
            queue[tail++] = nr * MAP_COLS + nc;
        }
    }
    eye_dist_ready = true;
}

/**
 * @brief Advance one eaten ghost a step along the shortest path back to the house.
 *
 * Between tiles it just keeps moving; at a decision point it turns toward the legal
 * neighbour with the smallest home-distance, descending the BFS field (built lazily
 * on first use). The field has no local minima, so the eyes head straight home with
 * none of the jitter the greedy Euclidean mover showed near the gate.
 * @param ghost The eaten ghost ("eyes") to move.
 */
static void eye_step(Entity *ghost) {
    if (!eye_dist_ready) eye_dist_build();

    if (!entity_is_at_decision_point(ghost)) {
        entity_update_position(ghost);
        return;
    }

    int r = entity_row(ghost), c = entity_col(ghost);
    Direction best = DIR_NONE;
    int best_d = MAP_ROWS * MAP_COLS + 1;   /* larger than any real distance */

    for (int i = 0; i < 4; i++) {
        if (!entity_can_move(ghost, dirs4[i], true)) continue;
        int nr = r + DROW[dirs4[i]];
        int nc = c + DCOL[dirs4[i]];
        if (nc < 0)         nc = MAP_COLS - 1;
        if (nc >= MAP_COLS) nc = 0;
        int d = eye_dist[nr][nc];
        if (d >= 0 && d < best_d) { best_d = d; best = dirs4[i]; }
    }

    if (best != DIR_NONE)
        ghost->dir = best;
    entity_update_position(ghost);
}

/* Eaten ghost: navigate back into the house at double speed (the caller steps it
 * twice per frame), revive at the bottom of the interior (row 18).  Freeze halts the
 * eyes too: the host already early-returns in ghost_update_all, and this guard also
 * covers the serial client, which steps Blinky's eyes here directly. */
void update_eaten_ghost(GhostId id) {
    if (effect_on(EFF_FREEZE)) return;

    Entity *ghost = &model.ghosts[id];
    int row = entity_row(ghost);
    int col = entity_col(ghost);
    if (row >= 18 && row <= 19 && col >= 10 && col <= 17) {
        ghost->eaten = false;
        ghost->dir   = DIR_UP;
        return;
    }
    eye_step(ghost);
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

/**
 * @brief Advance one AI ghost for this frame: wait → regroup → scatter → chase.
 * @param id The ghost to step; eaten ghosts are skipped (handled separately).
 */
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
