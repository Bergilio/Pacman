#include "model.h"
#include "sprites/map.h"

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
    return model_is_wall(nx + margin, ny + margin) ||
           model_is_wall(nx + PAC_SIZE - 1 - margin, ny + margin) ||
           model_is_wall(nx + margin, ny + PAC_SIZE - 1 - margin) ||
           model_is_wall(nx + PAC_SIZE - 1 - margin, ny + PAC_SIZE - 1 - margin);
}

bool model_pacman_ghost_collision(const Entity *ghost) {
    int margin = 4;
    return !(model.pacman.x + PAC_SIZE - margin <= ghost->x + margin ||
             ghost->x + PAC_SIZE - margin <= model.pacman.x + margin ||
             model.pacman.y + PAC_SIZE - margin <= ghost->y + margin ||
             ghost->y + PAC_SIZE - margin <= model.pacman.y + margin);
}

char model_get_tile(int row, int col) {
    if (col < 0 || col >= 28 || row < 0 || row >= 36) return 0;
    return model.map[row][col];
}

void model_set_tile(int row, int col, char val) {
    if (col >= 0 && col < 28 && row >= 0 && row < 36)
        model.map[row][col] = val;
}
