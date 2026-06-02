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

bool entity_can_move(const Entity *entity, Direction dir, bool allow_ghost_door) {
    if (dir == DIR_NONE) return false;
    int col = pixel_to_col(entity->x + 8);
    int row = pixel_to_row(entity->y + 8);
    row += DROW[dir];
    col += DCOL[dir];
    if (row < 0 || row >= MAP_ROWS) return false;
    if (col < 0)         col = MAP_COLS - 1;
    if (col >= MAP_COLS) col = 0;
    char cell = model.map[row][col];
    if (cell == '#') {
        if (effect_on(EFF_WALL_BREAK) && entity == &model.pacman) {
            if (row == 3 || row == 32 || col == 0 || col == 27) return false;
            if (row >= 14 && row <= 19 && col >= 9 && col <= 18) return false;
            if (row >= 12 && row <= 22 && col <= 5) return false;
            if (row >= 12 && row <= 22 && col >= 22) return false;
            return true;
        }
        return false;
    }
    if (cell == '=') return allow_ghost_door;
    return true;
}

/* One frame of movement for a player-controlled entity (Pacman, or Blinky in 2P):
 * apply a queued reversal immediately, otherwise commit the queued turn at a
 * decision point, advance one pixel, and clamp to the screen.  The caller owns
 * any extra per-entity bookkeeping (e.g. Pacman's animation/release counters). */
void entity_step_controlled(Entity *entity) {
    /* 1. Immediate reversal: a 180° turn can be taken anywhere, not just at a tile. */
    if (entity->next_dir != DIR_NONE && entity->dir != DIR_NONE) {
        if (entity->next_dir == dir_opposite(entity->dir))
            entity->dir = entity->next_dir;
    }

    /* 2. At a decision point, commit the queued turn if possible; stop if walled. */
    if (entity_is_at_decision_point(entity)) {
        if (entity->next_dir != DIR_NONE) {
            if (entity_can_move(entity, entity->next_dir, false)) {
                entity->dir = entity->next_dir;
            } else if (entity->dir == DIR_NONE) {
                entity->last_dir = entity->next_dir;
            }
        }
        if (entity->dir != DIR_NONE && !entity_can_move(entity, entity->dir, false))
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
