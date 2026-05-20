#include "model.h"
#include "sprites/map.h"
#include <string.h>

GameModel model;

void model_init(void) {
    // Reset core states
    model.state = STATE_PLAYING;
    model.animation_tick = 0;
    model.score = 0;
    model.lives = 3;

    // Center Pac-Man on the bottom corridor (row 25, col 13.5)
    model.pacman.x = 176 + 13 * 16 + 8; // 392
    model.pacman.y = 12 + 25 * 16;      // 412
    model.pacman.dir = DIR_NONE;

    // Ghost default starting positions
    model.blinky.x = 176 + 13 * 16 + 8; // 392 (above ghost house, open corridor)
    model.blinky.y = 12 + 13 * 16;      // 220
    model.blinky.dir = DIR_LEFT;
    
    model.pinky.x = 176 + 13 * 16 + 8;  // 392 (inside ghost house)
    model.pinky.y = 12 + 16 * 16;       // 268
    model.pinky.dir = DIR_UP;
    
    model.inky.x = 176 + 11 * 16 + 8;   // 360 (inside ghost house, left)
    model.inky.y = 12 + 16 * 16;        // 268
    model.inky.dir = DIR_UP;
    
    model.clyde.x = 176 + 15 * 16 + 8;  // 424 (inside ghost house, right)
    model.clyde.y = 12 + 16 * 16;       // 268
    model.clyde.dir = DIR_UP;

    // Copy initial map layout
    memcpy(model.map, initial_map, sizeof(initial_map));
}

bool model_is_wall(int16_t px, int16_t py) {
    int col, row;
    // Map is drawn at pixel (176, 12). Each tile is 16x16.
    col = (px - 176) / 16;
    row = (py - 12)  / 16;
    if (col < 0 || col >= 28 || row < 0 || row >= 36) return true; // out of bounds = wall
    
    // Check initial_map from sprites/map.h
    char cell = initial_map[row][col];
    return (cell == '#' || cell == '=');
}

bool model_collides_with_wall(int16_t nx, int16_t ny) {
    int16_t margin = 1;
    return model_is_wall(nx + margin,                 ny + margin)                 ||
           model_is_wall(nx + PAC_SIZE - 1 - margin, ny + margin)                 ||
           model_is_wall(nx + margin,                 ny + PAC_SIZE - 1 - margin) ||
           model_is_wall(nx + PAC_SIZE - 1 - margin, ny + PAC_SIZE - 1 - margin);
}
