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
    Direction next_dir;
    Direction last_dir;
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
    uint32_t ghost_release_timer;
    bool scatter_mode;
    uint32_t mode_timer;
    int score;
    int lives;
    bool ghosts_scared;
    uint32_t scared_timer;
} GameModel;

#define SCREEN_W  800
#define SCREEN_H  600
#define PAC_SIZE  16

#define MAP_X_OFFSET 176
#define MAP_Y_OFFSET 12
#define TILE_SIZE    16

extern GameModel model;

void model_init(void);
void model_reset_positions(void);
bool model_is_wall(int16_t px, int16_t py);
bool model_is_wall_tile(int row, int col);
bool model_collides_with_wall(int16_t nx, int16_t ny);
bool model_pacman_ghost_collision(const Entity *ghost);

bool entity_is_at_decision_point(const Entity *entity);
bool entity_can_move(const Entity *entity, Direction dir, bool allow_ghost_door);
bool ghost_is_inside_house(const Entity *ghost);
void entity_update_position(Entity *entity);
void ghost_move_towards(Entity *ghost, int target_row, int target_col, bool allow_ghost_door);
void ghost_move_random(Entity *ghost, bool allow_ghost_door);

char model_get_tile(int row, int col);
void model_set_tile(int row, int col, char val);

int16_t col_to_pixel(int col);
int16_t row_to_pixel(int row);
int pixel_to_col(int16_t x);
int pixel_to_row(int16_t y);

#endif
