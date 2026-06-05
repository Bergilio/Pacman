/**
 * @file entityModel.c
 * @brief Grid movement core: decision points, wall collision (incl. wall-break rules)
 *        and the player-controlled step with tunnel wrap and screen clamping.
 */
#include "model.h"

const int DROW[5] = { 0, -1, +1,  0,  0 };  /* DIR_NONE, UP, DOWN, LEFT, RIGHT */
const int DCOL[5] = { 0,  0,  0, -1, +1 };

bool entity_is_at_decision_point(const Entity *entity) {
    if (entity->dir == DIR_NONE) return true;
    if (entity->dir == DIR_LEFT || entity->dir == DIR_RIGHT)
        return ((entity->x - MAP_X_OFFSET) % TILE_SIZE == 0);
    if (entity->dir == DIR_UP || entity->dir == DIR_DOWN)
        return ((entity->y - MAP_Y_OFFSET) % TILE_SIZE == 0);
    return false;
}

/* With WALL_BREAK active Pacman phases through interior maze walls, but a handful
 * of structural walls must stay solid — otherwise he could leave the playfield or
 * walk into the ghost house.  These regions aren't encoded in the map data, so
 * they're described here as tile rectangles. */
#define MAZE_TOP_ROW      3
#define MAZE_BOTTOM_ROW  32
#define HOUSE_ROW_MIN    14
#define HOUSE_ROW_MAX    19
#define HOUSE_COL_MIN     9
#define HOUSE_COL_MAX    18
#define TUNNEL_ROW_MIN   12
#define TUNNEL_ROW_MAX   22
#define TUNNEL_LEFT_COL   5    /* solid cols 0..5   flanking the left tunnel  */
#define TUNNEL_RIGHT_COL 22    /* solid cols 22..27 flanking the right tunnel */

/**
 * @brief Whether a wall tile must stay solid even while WALL_BREAK is active.
 *
 * Guards the structural walls (outer border, ghost-house shell, side-tunnel flanks)
 * that aren't marked in the map data, so Pacman can't phase out of the playfield.
 * @param row Tile row of the wall.
 * @param col Tile column of the wall.
 * @return true if the wall is unbreakable.
 */
static bool wall_is_unbreakable(int row, int col) {
    if (row == MAZE_TOP_ROW || row == MAZE_BOTTOM_ROW || col == 0 || col == MAP_COLS - 1)
        return true;                                        /* outer maze border */
    if (row >= HOUSE_ROW_MIN && row <= HOUSE_ROW_MAX &&
        col >= HOUSE_COL_MIN && col <= HOUSE_COL_MAX)
        return true;                                        /* ghost house shell */
    if (row >= TUNNEL_ROW_MIN && row <= TUNNEL_ROW_MAX &&
        (col <= TUNNEL_LEFT_COL || col >= TUNNEL_RIGHT_COL))
        return true;                                        /* side-tunnel walls */
    return false;
}

bool entity_can_move(const Entity *entity, Direction dir, bool allow_ghost_door) {
    if (dir == DIR_NONE) return false;
    int col = entity_col(entity);
    int row = entity_row(entity);
    row += DROW[dir];
    col += DCOL[dir];
    if (row < 0 || row >= MAP_ROWS) return false;
    if (col < 0)         col = MAP_COLS - 1;
    if (col >= MAP_COLS) col = 0;
    char cell = model.map[row][col];
    if (cell == '#') {
        if (effect_on(EFF_WALL_BREAK) && entity == &model.pacman)
            return !wall_is_unbreakable(row, col);
        return false;
    }
    if (cell == '=') return allow_ghost_door;
    return true;
}

/* One frame of movement for a player-controlled entity (Pacman, or Blinky in 2P):
 * apply a queued reversal immediately, otherwise commit the queued turn at a
 * decision point, advance one pixel, and clamp to the screen.  The caller owns
 * any extra per-entity bookkeeping (e.g. Pacman's animation/release counters).
 * allow_ghost_door lets the entity cross the '=' house gate (Pacman never may;
 * a player-driven Blinky may, but only to leave the house — see blinky_drive). */
void entity_step_controlled(Entity *entity, bool allow_ghost_door) {
    /* 1. Immediate reversal: a 180° turn can be taken anywhere, not just at a tile. */
    if (entity->next_dir != DIR_NONE && entity->dir != DIR_NONE) {
        if (entity->next_dir == dir_opposite(entity->dir))
            entity->dir = entity->next_dir;
    }

    /* 2. At a decision point, commit the queued turn if possible; stop if walled. */
    if (entity_is_at_decision_point(entity)) {
        if (entity->next_dir != DIR_NONE) {
            if (entity_can_move(entity, entity->next_dir, allow_ghost_door)) {
                entity->dir = entity->next_dir;
            } else if (entity->dir == DIR_NONE) {
                entity->last_dir = entity->next_dir;
            }
        }
        if (entity->dir != DIR_NONE && !entity_can_move(entity, entity->dir, allow_ghost_door))
            entity->dir = DIR_NONE;
    }

    /* 3. Advance and clamp to the screen. */
    entity_update_position(entity);
    if (entity->x < 0)                   entity->x = 0;
    if (entity->y < 0)                   entity->y = 0;
    if (entity->x > SCREEN_W - PAC_SIZE) entity->x = SCREEN_W - PAC_SIZE;
    if (entity->y > SCREEN_H - PAC_SIZE) entity->y = SCREEN_H - PAC_SIZE;
}

void entity_update_position(Entity *entity) {
    if (entity->dir != DIR_NONE) {
        entity->last_dir = entity->dir;
        entity->y += (int16_t) DROW[entity->dir];
        entity->x += (int16_t) DCOL[entity->dir];
    }

    /* Horizontal tunnel wrap: triggered when leading edge exits the map */
    if (entity->x < MAP_X_OFFSET)
        entity->x = (int16_t)(MAP_X_OFFSET + 27 * TILE_SIZE);
    else if (entity->x + PAC_SIZE > MAP_X_OFFSET + MAP_COLS * TILE_SIZE)
        entity->x = MAP_X_OFFSET;
}
