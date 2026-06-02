#include "controllerInternal.h"
#include "model/model.h"

/* Drive the player-controlled Blinky: frozen still, half speed while scared.
 * Shared by local 2P (via ghost_update_all) and the serial client. */
void blinky_drive(void) {
    if (effect_on(EFF_FREEZE)) return;
    if (effect_on(EFF_SCARED) && effect_timer(EFF_SCARED) % 2 != 0) return;
    entity_step_controlled(&model.blinky);
}

/* Scatter/Chase alternation for the AI.  Scared is a timed effect now (counted
 * in effects_tick), so it isn't handled here. */
static void update_scatter_chase(void) {
    if (effect_on(EFF_SCARED))
        return;

    if (effect_on(EFF_INVIS)) {
        model.ghost_ai.scatter_mode = true;
        model.ghost_ai.mode_timer = 0;
    } else {
        model.ghost_ai.mode_timer++;
        if (model.ghost_ai.scatter_mode && model.ghost_ai.mode_timer >= 180) {
            model.ghost_ai.scatter_mode = false;
            model.ghost_ai.mode_timer = 0;
        } else if (!model.ghost_ai.scatter_mode && model.ghost_ai.mode_timer >= 1200) {
            model.ghost_ai.scatter_mode = true;
            model.ghost_ai.mode_timer = 0;
        }
    }
}

/*
 * AI ghost behaviour.  Every ghost shares the same phase machine — wait in the
 * house, regroup at the door, head to a scatter corner, then chase — and differs
 * only in (a) the data below and (b) where it chases.  Each ghost's chase target
 * is its own small function; the descriptor table pairs it with the shared data,
 * so ghost_ai_step() dispatches with no per-ghost branching.
 */
/* Pacman's current tile — the basis for every chase target. */
static void pacman_tile(int *pr, int *pc) {
    *pr = pixel_to_row(model.pacman.y + 8);
    *pc = pixel_to_col(model.pacman.x + 8);
}

/* --- BLINKY (vermelho): straight at Pacman. --- */
static void blinky_chase(int *tr, int *tc) {
    pacman_tile(tr, tc);
}

/* --- PINKY (rosa): 4 tiles ahead of Pacman. --- */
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

/* --- INKY (ciano): the point 2 tiles ahead of Pacman, mirrored through Blinky. --- */
static void inky_chase(int *tr, int *tc) {
    int pr, pc; pacman_tile(&pr, &pc);
    switch (model.pacman.dir) {
        case DIR_UP:    pr -= 2; break;
        case DIR_DOWN:  pr += 2; break;
        case DIR_LEFT:  pc -= 2; break;
        case DIR_RIGHT: pc += 2; break;
        default: break;
    }
    int br = pixel_to_row(model.blinky.y + 8);
    int bc = pixel_to_col(model.blinky.x + 8);
    *tr = pr + (pr - br);
    *tc = pc + (pc - bc);
}

/* --- CLYDE (laranja): chases up close, flees to his corner within 8 tiles. --- */
static void clyde_chase(int *tr, int *tc) {
    int pr, pc; pacman_tile(&pr, &pc);
    int dr = pr - pixel_to_row(model.clyde.y + 8);
    int dc = pc - pixel_to_col(model.clyde.x + 8);
    if (dr*dr + dc*dc > 64) {
        *tr = pr; *tc = pc;
    } else {
        *tr = 35; *tc = 0;   /* his scatter corner */
    }
}

typedef enum { GHOST_BLINKY, GHOST_PINKY, GHOST_INKY, GHOST_CLYDE, GHOST_COUNT } GhostId;

typedef void (*ChaseFn)(int *tr, int *tc);

typedef struct {
    Entity  *e;
    uint32_t release_delay;        /* frames to wait in the house before leaving */
    int      exit_row, exit_col;   /* target while still waiting to be released */
    int      scatter_row, scatter_col;
    ChaseFn  chase;                /* where this ghost heads in chase mode */
} GhostDesc;

static const GhostDesc ghost_table[GHOST_COUNT] = {
    /* Blinky leaves immediately (delay 0), so its exit cell is never used. */
    [GHOST_BLINKY] = { &model.blinky,   0, 16, 13,  0, 27, blinky_chase },
    [GHOST_PINKY]  = { &model.pinky,  180, 16, 13,  0,  0, pinky_chase  },
    [GHOST_INKY]   = { &model.inky,   360, 16, 11, 35, 27, inky_chase   },
    [GHOST_CLYDE]  = { &model.clyde,  540, 16, 15, 35,  0, clyde_chase  },
};

/* One AI ghost's move for this frame: wait → regroup → scatter → chase. */
static void ghost_ai_step(GhostId id) {
    const GhostDesc *d = &ghost_table[id];

    if (model.ghost_ai.release_timer < d->release_delay) {
        ghost_move_towards(d->e, d->exit_row, d->exit_col, ghost_is_inside_house(d->e));
        return;
    }
    if (ghost_is_inside_house(d->e)) {
        ghost_move_towards(d->e, GHOST_HOUSE_ROW, GHOST_HOUSE_COL, true);
    } else if (model.ghost_ai.scatter_mode) {
        ghost_move_towards(d->e, d->scatter_row, d->scatter_col, false);
    } else {
        int tr, tc;
        d->chase(&tr, &tc);
        ghost_move_towards(d->e, tr, tc, false);
    }
}

/*
 * AI ghost update — runs on the host / single-player / local 2P.  The serial
 * client drives only Blinky (blinky_drive) and never calls this.
 */
void ghost_update_all(void) {
    if (effect_on(EFF_FREEZE))
        return;

    update_scatter_chase();

    /* Blinky: player-driven in local 2P; AI in single-player; in serial the host
     * receives it from the Ghost machine, so it isn't moved here. */
    if (model.multiplayer)
        blinky_drive();

    if (effect_on(EFF_SCARED)) {
        /* Scared: everyone wanders randomly at half speed. */
        if (effect_timer(EFF_SCARED) % 2 == 0) {
            for (int i = 0; i < GHOST_COUNT; i++) {
                /* Blinky is player-controlled in 2P/serial — skip AI movement. */
                if (i == GHOST_BLINKY && (model.multiplayer || model.serial.multiplayer))
                    continue;
                const GhostDesc *d = &ghost_table[i];
                ghost_move_random(d->e, ghost_is_inside_house(d->e));
            }
        }
        return;
    }

    if (!model.multiplayer && !model.serial.multiplayer)
        ghost_ai_step(GHOST_BLINKY);   /* single-player Blinky */

    ghost_ai_step(GHOST_PINKY);
    ghost_ai_step(GHOST_INKY);
    ghost_ai_step(GHOST_CLYDE);
}
