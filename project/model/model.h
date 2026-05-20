#ifndef MODEL_H
#define MODEL_H

#include <lcom/lcf.h>

typedef enum {
    STATE_MENU,
    STATE_PLAYING,
    STATE_WIN,
    STATE_LOSE
} GameState;

typedef enum {
    DIR_NONE,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef struct {
    int16_t x, y;
    Direction dir;
} Entity;

typedef struct {
    Entity pacman;
    Entity blinky;
    Entity pinky;
    Entity inky;
    Entity clyde;
    char map[36][29];
    GameState state;
    uint32_t animation_tick;
    int score;
    int lives;
} GameModel;

#define SCREEN_W  800
#define SCREEN_H  600
#define PAC_SIZE  16

extern GameModel model;

void model_init(void);
bool model_is_wall(int16_t px, int16_t py);
bool model_collides_with_wall(int16_t nx, int16_t ny);

#endif
