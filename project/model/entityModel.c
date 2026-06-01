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
    if (row < 0 || row >= 36) return false;
    if (col < 0)   col = 27;
    if (col >= 28) col = 0;
    char cell = model.map[row][col];
    if (cell == '#') {
        if (model.wall_break && entity == &model.pacman) {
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
    else if (entity->x + PAC_SIZE > MAP_X_OFFSET + 28 * TILE_SIZE)
        entity->x = MAP_X_OFFSET;
}
