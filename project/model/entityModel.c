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
    if (col < 0 || col >= 28 || row < 0 || row >= 36) return false;
    char cell = model.map[row][col];
    if (cell == '#'){
        if (model.wall_break && entity == &model.pacman) return true;
        return false;
    }
    if (cell == '=') return allow_ghost_door;
    return true;
}

void entity_update_position(Entity *entity) {
    if (entity->dir != DIR_NONE) {
        entity->last_dir = entity->dir;
        int speed = 1;
        if (model.speed_boost && entity == &model.pacman) {
            if (entity->dir == DIR_LEFT || entity->dir == DIR_RIGHT) {
                if ((entity->x - MAP_X_OFFSET) % TILE_SIZE == 0) speed = 2;
            } else {
                if ((entity->y - MAP_Y_OFFSET) % TILE_SIZE == 0) speed = 2;
            }
        }
        switch (entity->dir) {
            case DIR_UP:    entity->y-=speed; break;
            case DIR_DOWN:  entity->y+=speed; break;
            case DIR_LEFT:  entity->x-=speed; break;
            case DIR_RIGHT: entity->x+=speed; break;
            default: break;
        }
    }
}
