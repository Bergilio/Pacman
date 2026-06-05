/**
 * @file mapModel.c
 * @brief Grid/pixel coordinate conversions and bounds-checked map tile access.
 */
#include "model.h"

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

char model_get_tile(int row, int col) {
    if (col < 0 || col >= MAP_COLS || row < 0 || row >= MAP_ROWS) return 0;
    return model.map[row][col];
}

void model_set_tile(int row, int col, char val) {
    if (col >= 0 && col < MAP_COLS && row >= 0 && row < MAP_ROWS) {
        /* A wall appearing or disappearing changes walkability, so the eyes' BFS
         * path field must rebuild; pellet/corridor edits don't, so skip those. */
        if (model.map[row][col] == '#' || val == '#')
            eyes_path_invalidate();
        model.map[row][col] = val;
    }
}

void model_count_pellets(void) {
    int count = 0;
    for (int r = 0; r < MAP_ROWS; r++)
        for (int c = 0; c < MAP_COLS; c++)
            if (model.map[r][c] == '.' || model.map[r][c] == 'o')
                count++;
    model.pellets_remaining = count;
}
