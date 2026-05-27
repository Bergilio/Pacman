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
    if (cell == '#') return false;
    if (cell == '=') return allow_ghost_door;
    return true;
}

bool ghost_is_inside_house(const Entity *ghost) {
    int col = pixel_to_col(ghost->x + 8);
    int row = pixel_to_row(ghost->y + 8);
    return (row >= 14 && row <= 16 && col >= 10 && col <= 17);
}

void model_game_update(void) {
    if (model.lives > 0) {
        bool blinky_hit = model_pacman_ghost_collision(&model.blinky);
        bool pinky_hit  = model_pacman_ghost_collision(&model.pinky);
        bool inky_hit   = model_pacman_ghost_collision(&model.inky);
        bool clyde_hit  = model_pacman_ghost_collision(&model.clyde);

        if (blinky_hit || pinky_hit || inky_hit || clyde_hit) {
            if (model.ghosts_scared) {
                if (blinky_hit) { model.blinky.x = col_to_pixel(13) + 8; model.blinky.y = row_to_pixel(13); model.score += 200; }
                if (pinky_hit)  { model.pinky.x  = col_to_pixel(13) + 8; model.pinky.y  = row_to_pixel(16); model.score += 200; }
                if (inky_hit)   { model.inky.x   = col_to_pixel(11) + 8; model.inky.y   = row_to_pixel(16); model.score += 200; }
                if (clyde_hit)  { model.clyde.x  = col_to_pixel(15) + 8; model.clyde.y  = row_to_pixel(16); model.score += 200; }
            } else {
                model.lives--;
                if (model.lives <= 0)
                    model.state = STATE_LOSE;
                else
                    model_reset_positions();
            }
        }
    }

    int pac_col = pixel_to_col(model.pacman.x + 8);
    int pac_row = pixel_to_row(model.pacman.y + 8);
    char cell   = model_get_tile(pac_row, pac_col);

    if (cell == '.') {
        model_set_tile(pac_row, pac_col, ' ');
        model.score += 10;
    } else if (cell == 'o') {
        model_set_tile(pac_row, pac_col, ' ');
        model.score += 50;
        model.ghosts_scared = true;
        model.scared_timer  = 0;
    }

    if (cell == '.' || cell == 'o') {
        bool pellets_remaining = false;
        for (int r = 0; r < 36 && !pellets_remaining; r++)
            for (int c = 0; c < 28 && !pellets_remaining; c++)
                if (model_get_tile(r, c) == '.' || model_get_tile(r, c) == 'o')
                    pellets_remaining = true;
        if (!pellets_remaining)
            model.state = STATE_WIN;
    }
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
}
