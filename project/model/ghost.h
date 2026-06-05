#ifndef GHOST_H
#define GHOST_H

#include "entityModel.h"

/* Tile coordinates of the ghost house rendezvous point (inside the house). */
#define GHOST_HOUSE_ROW 13
#define GHOST_HOUSE_COL 13

/* Score for eating one scared ghost.  Flat — the classic 200/400/800/1600
 * escalation would be a counter, not a per-ghost value. */
#define GHOST_EAT_SCORE 200

/* Scatter/chase cycle lengths and the per-ghost house-release stagger
 * (frames @ 60 Hz: 3 s scatter, 20 s chase, +3 s per ghost). */
#define GHOST_SCATTER_FRAMES  180
#define GHOST_CHASE_FRAMES   1200
#define GHOST_RELEASE_STEP    180

/* The four ghosts, in release order; GHOST_COUNT bounds the descriptor table. */
typedef enum { GHOST_BLINKY, GHOST_PINKY, GHOST_INKY, GHOST_CLYDE, GHOST_COUNT } GhostId;

/* Ghost AI state — scatter/chase cycle and house release timer. */
typedef struct {
    bool     scatter_mode;
    uint32_t mode_timer;
    uint32_t release_timer;
} GhostAIState;

/* Per-frame ghost simulation — host / single-player / local 2P. */
void ghost_update_all(void);
/* One step of the human-controlled Blinky (local 2P + serial client). */
void blinky_drive(void);
/* Navigate one eaten ghost one step toward its spawn (call twice for double speed). */
void update_eaten_ghost(GhostId id);

/* Reset every ghost to its spawn tile and facing (new game / life lost). */
void ghosts_reset_positions(void);
/* Send one eaten ghost back to its spawn tile (position only). */
void ghost_send_home(GhostId id);

#endif
