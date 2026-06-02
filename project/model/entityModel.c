#include "model.h"

bool entity_is_at_decision_point(const Entity *entity) {
    if (entity->dir == DIR_NONE) return true;
    if (entity->dir == DIR_LEFT || entity->dir == DIR_RIGHT)
        return ((entity->x - MAP_X_OFFSET) % TILE_SIZE == 0);
    if (entity->dir == DIR_UP || entity->dir == DIR_DOWN)
        return ((entity->y - MAP_Y_OFFSET) % TILE_SIZE == 0);
    return false;
}

bool entity_can_move(const Entity *entity, Direction dir, bool allow_ghost_door) {
    int col = pixel_to_col(entity->x + 8);
    int row = pixel_to_row(entity->y + 8);
    switch (dir) {
        case DIR_UP:    row--; break;
        case DIR_DOWN:  row++; break;
        case DIR_LEFT:  col--; break;
        case DIR_RIGHT: col++; break;
        default: return false;
    }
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
        bool is_opposite =
            (entity->dir == DIR_UP    && entity->next_dir == DIR_DOWN)  ||
            (entity->dir == DIR_DOWN  && entity->next_dir == DIR_UP)    ||
            (entity->dir == DIR_LEFT  && entity->next_dir == DIR_RIGHT) ||
            (entity->dir == DIR_RIGHT && entity->next_dir == DIR_LEFT);
        if (is_opposite)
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
        switch (entity->dir) {
            case DIR_UP:    entity->y--; break;
            case DIR_DOWN:  entity->y++; break;
            case DIR_LEFT:  entity->x--; break;
            case DIR_RIGHT: entity->x++; break;
            default: break;
        }
    }

    /* Horizontal tunnel wrap: triggered when leading edge exits the map */
    if (entity->x < MAP_X_OFFSET)
        entity->x = (int16_t)(MAP_X_OFFSET + 27 * TILE_SIZE);
    else if (entity->x + PAC_SIZE > MAP_X_OFFSET + MAP_COLS * TILE_SIZE)
        entity->x = MAP_X_OFFSET;
}
