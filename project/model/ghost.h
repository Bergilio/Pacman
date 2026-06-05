#ifndef GHOST_H
#define GHOST_H

#include "entityModel.h"

/**
 * @file ghost.h
 * @brief Ghost identifiers, AI state and the ghost-simulation API.
 *
 * Ghosts are stored in GameModel.ghosts[], indexed by GhostId in lockstep with the
 * descriptor table (ghost_table) in ghostModel.c. Tuning constants for the
 * scatter/chase cycle, house-release stagger and eat score live here.
 */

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

/** @brief The four ghosts, in release order; GHOST_COUNT bounds the descriptor table. */
typedef enum { GHOST_BLINKY, GHOST_PINKY, GHOST_INKY, GHOST_CLYDE, GHOST_COUNT } GhostId;

/** @brief Shared ghost AI state — the scatter/chase cycle and house-release timer. */
typedef struct {
    bool     scatter_mode;   /**< true = scatter (flee to corners), false = chase. */
    uint32_t mode_timer;     /**< Frames in the current scatter/chase phase. */
    uint32_t release_timer;  /**< Frames since game start, gating staggered house release. */
} GhostAIState;

/** @brief Per-frame ghost simulation (AI movement, mode cycle) — host / single-player / local 2P. */
void ghost_update_all(void);

/** @brief Advance the human-controlled Blinky one step (local 2P + serial client). */
void blinky_drive(void);

/**
 * @brief Navigate one eaten ghost a single step toward the house (call twice for double speed).
 *
 * Follows the shortest path home (BFS field) and revives the ghost once it reaches the
 * house interior. A no-op while FREEZE is active, so the eyes freeze with everything else.
 * @param id The ghost to move.
 */
void update_eaten_ghost(GhostId id);

/**
 * @brief Mark the eyes' BFS path field stale so it rebuilds on next use.
 *
 * Called when the walkable map changes (a wall broken into '*'); pellet edits don't
 * affect walkability and need not invalidate.
 */
void eyes_path_invalidate(void);

/** @brief Reset every ghost to its spawn tile and facing (new game / life lost). */
void ghosts_reset_positions(void);

/**
 * @brief Teleport one ghost back to its spawn tile (position only, no state change).
 * @param id The ghost to send home.
 */
void ghost_send_home(GhostId id);

#endif
