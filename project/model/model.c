#include "model.h"
#include "sprites/map.h"
#include <string.h>
#include <stdlib.h>

GameModel model;

void model_init(void) {
    model.state = STATE_MENU;
    model.menu_selected = MENU_SINGLEPLAYER;
    model.mouse_x = SCREEN_W / 2;
    model.mouse_y = SCREEN_H / 2;
    model.mouse_lb_prev = false;
    model.use_arrows = false;
    model.animation_tick = 0;
    model.score = 0;
    model.lives = 3;
    model_reset_positions();
    memcpy(model.map, initial_map, sizeof(initial_map));
}

void model_start_game(void) {
    model.state = STATE_PLAYING;
    model.animation_tick = 0;
    model.ghost_release_timer = 0;
    model.scatter_mode = true;  // Game starts in scatter mode
    model.mode_timer = 0;
    model.score = 0;
    model.lives = 3;
    model_reset_positions();
    memcpy(model.map, initial_map, sizeof(initial_map));
}

void model_reset_positions(void) {
    model.pacman.x = col_to_pixel(13) + 8;
    model.pacman.y = row_to_pixel(25);
    model.pacman.dir = DIR_NONE;
    model.pacman.next_dir = DIR_NONE;
    model.pacman.last_dir = DIR_RIGHT;

    model.blinky.x = col_to_pixel(13) + 8;
    model.blinky.y = row_to_pixel(13);
    model.blinky.dir = DIR_LEFT;
    model.blinky.last_dir = DIR_LEFT;

    model.pinky.x = col_to_pixel(13) + 8;
    model.pinky.y = row_to_pixel(16);
    model.pinky.dir = DIR_UP;
    model.pinky.last_dir = DIR_UP;

    model.inky.x = col_to_pixel(11) + 8;
    model.inky.y = row_to_pixel(16);
    model.inky.dir = DIR_UP;
    model.inky.last_dir = DIR_UP;

    model.clyde.x = col_to_pixel(15) + 8;
    model.clyde.y = row_to_pixel(16);
    model.clyde.dir = DIR_UP;
    model.clyde.last_dir = DIR_UP;

    model.ghosts_scared = false;
    model.scared_timer = 0;
    model.ghost_release_timer = 0;
    model.scatter_mode = true;  // Reset to initial wave behavior
    model.mode_timer = 0;
}

int16_t col_to_pixel(int col) {
    return MAP_X_OFFSET + col * TILE_SIZE;
}

int16_t row_to_pixel(int row) {
    return MAP_Y_OFFSET + row * TILE_SIZE;
}

int pixel_to_col(int16_t x) {
    return (x - MAP_X_OFFSET) / TILE_SIZE;
}

int pixel_to_row(int16_t y) {
    return (y - MAP_Y_OFFSET) / TILE_SIZE;
}

bool model_is_wall_tile(int row, int col) {
    if (col < 0 || col >= 28 || row < 0 || row >= 36) return true;
    char cell = initial_map[row][col];
    return (cell == '#' || cell == '=');
}

bool model_is_wall(int16_t px, int16_t py) {
    return model_is_wall_tile(pixel_to_row(py), pixel_to_col(px));
}

bool model_collides_with_wall(int16_t nx, int16_t ny) {
    int16_t margin = 1;
    return model_is_wall(nx + margin, ny + margin) || model_is_wall(nx + PAC_SIZE - 1 - margin, ny + margin) ||
           model_is_wall(nx + margin, ny + PAC_SIZE - 1 - margin) || model_is_wall(nx + PAC_SIZE - 1 - margin, ny + PAC_SIZE - 1 - margin);
}

bool model_pacman_ghost_collision(const Entity *ghost) {
    int margin = 4;
    return !(model.pacman.x + PAC_SIZE - margin <= ghost->x + margin || ghost->x + PAC_SIZE - margin <= model.pacman.x + margin ||
             model.pacman.y + PAC_SIZE - margin <= ghost->y + margin || ghost->y + PAC_SIZE - margin <= model.pacman.y + margin);
}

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

void ghost_move_towards(Entity *ghost, int target_row, int target_col, bool allow_ghost_door) {
    Direction opposite[5] = { DIR_NONE, DIR_DOWN, DIR_UP, DIR_RIGHT, DIR_LEFT };
    Direction dirs[4] = { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT };

    if (!entity_is_at_decision_point(ghost)) {
        entity_update_position(ghost);
        return;
    }

    Direction best_dir = DIR_NONE;
    int best_dist = 999999;

    for (int i = 0; i < 4; i++) {
        if (dirs[i] == opposite[ghost->dir]) continue;
        if (!entity_can_move(ghost, dirs[i], allow_ghost_door)) continue;

        int new_row = pixel_to_row(ghost->y + 8);
        int new_col = pixel_to_col(ghost->x + 8);
        switch (dirs[i]) {
            case DIR_UP:    new_row--; break;
            case DIR_DOWN:  new_row++; break;
            case DIR_LEFT:  new_col--; break;
            case DIR_RIGHT: new_col++; break;
            default: break;
        }

        int dr = new_row - target_row;
        int dc = new_col - target_col;
        int dist = dr*dr + dc*dc;

        if (dist < best_dist) {
            best_dist = dist;
            best_dir = dirs[i];
        }
    }

    if (best_dir != DIR_NONE)
        ghost->dir = best_dir;

    entity_update_position(ghost);
}

void ghost_move_random(Entity *ghost, bool allow_ghost_door) {
    Direction opposite[5] = { DIR_NONE, DIR_DOWN, DIR_UP, DIR_RIGHT, DIR_LEFT };
    Direction dirs[4] = { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT };

    if (!entity_is_at_decision_point(ghost)) {
        entity_update_position(ghost);
        return;
    }

    Direction best_dir = DIR_NONE;
    int best_dist = -1;
    int fake_target_row = pixel_to_row(model.pacman.y + 8);
    int fake_target_col = pixel_to_col(model.pacman.x + 8);

    int noise = (ghost->x * 7 + ghost->y * 13 + model.animation_tick) % 5;
    fake_target_row += noise;
    fake_target_col += noise;

    for (int i = 0; i < 4; i++) {
        if (dirs[i] == opposite[ghost->dir]) continue;
        if (!entity_can_move(ghost, dirs[i], allow_ghost_door)) continue;

        int new_row = pixel_to_row(ghost->y + 8);
        int new_col = pixel_to_col(ghost->x + 8);
        switch (dirs[i]) {
            case DIR_UP:    new_row--; break;
            case DIR_DOWN:  new_row++; break;
            case DIR_LEFT:  new_col--; break;
            case DIR_RIGHT: new_col++; break;
            default: break;
        }

        int dr = new_row - fake_target_row;
        int dc = new_col - fake_target_col;
        int dist = dr*dr + dc*dc;

        if (dist > best_dist) {
            best_dist = dist;
            best_dir = dirs[i];
        }
    }

    if (best_dir != DIR_NONE)
        ghost->dir = best_dir;

    entity_update_position(ghost);
}

void model_set_tile(int row, int col, char val) {
    if (col >= 0 && col < 28 && row >= 0 && row < 36)
        model.map[row][col] = val;
}

char model_get_tile(int row, int col) {
    if (col < 0 || col >= 28 || row < 0 || row >= 36) return 0;
    return model.map[row][col];
}
