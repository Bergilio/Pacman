#ifndef ENTITY_MODEL_H
#define ENTITY_MODEL_H

#include <lcom/lcf.h>

/**
 * @file entityModel.h
 * @brief The Entity type (Pacman and ghosts) and grid-based movement primitives.
 */

/** @brief Movement direction. DIR_NONE is the resting/unset value. */
typedef enum {
    DIR_NONE,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

/** @brief A movable actor on the board (Pacman or a ghost). */
typedef struct {
    int16_t x, y;          /**< Top-left pixel position. */
    Direction dir;         /**< Direction currently moving. */
    Direction next_dir;    /**< Queued direction, applied at the next decision point. */
    Direction last_dir;    /**< Previous direction, used for animation and AI. */
    bool eaten;            /**< Ghost only: eaten and returning to the house as eyes. */
} Entity;

/** @brief Row delta for each Direction, indexed by the enum: { 0, -1, +1, 0, 0 }. */
extern const int DROW[5];
/** @brief Column delta for each Direction, indexed by the enum: { 0, 0, 0, -1, +1 }. */
extern const int DCOL[5];

/**
 * @brief The opposite of a direction (e.g. DIR_UP → DIR_DOWN).
 * @param d The direction to invert.
 * @return The reversed direction; DIR_NONE maps to DIR_NONE.
 */
static inline Direction dir_opposite(Direction d) {
    static const Direction opp[] = { DIR_NONE, DIR_DOWN, DIR_UP, DIR_RIGHT, DIR_LEFT };
    return opp[d];
}

/**
 * @brief Whether the entity is centred on a tile (where it may change direction).
 * @param entity The entity to test.
 * @return true if at a tile centre / decision point.
 */
bool entity_is_at_decision_point(const Entity *entity);

/**
 * @brief Whether the entity could move one tile in a direction without hitting a wall.
 * @param entity The entity to test.
 * @param dir Direction to probe.
 * @param allow_ghost_door If true, the ghost-house door is passable.
 * @return true if the move is legal.
 */
bool entity_can_move(const Entity *entity, Direction dir, bool allow_ghost_door);

/**
 * @brief Advance the entity one step along its current direction.
 * @param entity The entity to move.
 */
void entity_update_position(Entity *entity);

/**
 * @brief Step a player-controlled entity: apply next_dir if possible, then move.
 * @param entity The entity to move.
 * @param allow_ghost_door If true, the ghost-house door is passable.
 */
void entity_step_controlled(Entity *entity, bool allow_ghost_door);

#endif
