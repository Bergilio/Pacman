#ifndef MODEL_H
#define MODEL_H

#include <lcom/lcf.h>
#include "entityModel.h"
#include "ghost.h"
#include "effects.h"
#include "fruits.h"
#include "serialModel.h"
#include "settings.h"
#include "ui.h"

#define SCREEN_W  800
#define SCREEN_H  600
#define PAC_SIZE  16

#define MAP_ROWS     36
#define MAP_COLS     28
#define MAP_X_OFFSET 176
#define MAP_Y_OFFSET 12
#define TILE_SIZE    16

typedef struct {
    Entity pacman;
    Entity blinky;
    Entity pinky;
    Entity inky;
    Entity clyde;
    char map[MAP_ROWS][MAP_COLS + 1];  /* +1 for the string-literal null terminator */
    GameState state;
    uint32_t animation_tick;
    GhostAIState ghost_ai;
    int score;
    int lives;
    Effect effects[EFFECT_COUNT];   /* power-ups + 1UP flash; see effects.h */
    Fruit fruits[FRUIT_COUNT];      /* collectible fruits; see fruits.h */
    bool multiplayer;
    UiState ui;
    SettingsState settings;
    SerialState serial;
} GameModel;

extern GameModel model;

/* True on the Ghost machine: drives only Blinky, receives everything else. */
static inline bool model_is_serial_client(void) {
    return model.serial.multiplayer && !model.serial.is_pacman;
}

/* True on the Pacman machine: game authority, streams state every frame. */
static inline bool model_is_serial_host(void) {
    return model.serial.multiplayer && model.serial.is_pacman;
}


void model_init(void);
void model_start_game(void);
void model_reset_positions(void);
void model_game_update(void);
bool model_pacman_ghost_collision(const Entity *ghost);

char model_get_tile(int row, int col);
void model_set_tile(int row, int col, char val);

int16_t col_to_pixel(int col);
int16_t row_to_pixel(int row);
int pixel_to_col(int16_t x);
int pixel_to_row(int16_t y);

#endif
