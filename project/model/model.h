#ifndef MODEL_H
#define MODEL_H

#include <lcom/lcf.h>
#include "effects.h"
#include "fruits.h"

typedef enum {
    STATE_MENU,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_SETTINGS,
    STATE_WIN,
    STATE_LOSE,
    STATE_MP_SETUP,
    STATE_WAIT_REMATCH
} GameState;

typedef enum {
    MENU_SINGLEPLAYER = 0,
    MENU_MULTIPLAYER,
    MENU_SERIAL,
    MENU_SETTINGS,
    MENU_EXIT,
    MENU_OPTION_COUNT
} MenuOption;

typedef enum {
    PAUSE_MENU_OPTION_RESUME = 0,
    PAUSE_MENU_OPTION_RESTART,
    PAUSE_MENU_OPTION_EXIT,
    PAUSE_MENU_OPTION_COUNT
} PauseMenuOption;

typedef enum {
    END_OPT_PLAY_AGAIN = 0,
    END_OPT_MENU,
    END_OPT_COUNT
} EndOption;

#define SCREEN_W  800
#define SCREEN_H  600
#define PAC_SIZE  16

#define MAP_ROWS     36
#define MAP_COLS     28
#define MAP_X_OFFSET 176
#define MAP_Y_OFFSET 12
#define TILE_SIZE    16

typedef enum {
    DIR_NONE,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef enum {
    INPUT_WASD = 0,
    INPUT_ARROWS,
    INPUT_SCHEME_COUNT
} InputScheme;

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
    char map[MAP_ROWS][MAP_COLS + 1];  /* +1 for the string-literal null terminator */
    GameState state;
    uint32_t animation_tick;
    uint32_t ghost_release_timer;
    bool scatter_mode;
    uint32_t mode_timer;
    int score;
    int lives;
    Effect effects[EFFECT_COUNT];   /* power-ups + 1UP flash; see effects.h */
    MenuOption menu_selected;
    int pause_selected;
    int end_selected;
    int16_t mouse_x, mouse_y;
    bool mouse_lb_prev;
    InputScheme sp_input;
    InputScheme mp_pacman_input;
    InputScheme mp_blinky_input;
    Fruit fruits[FRUIT_COUNT];   /* collectible fruits; see fruits.h */
    bool blinky_eaten;            /* host: set the frame scared Blinky is eaten, consumed by the serial sender */
    uint32_t blinky_eat_cooldown; /* host: frames to ignore Blinky collision after eating, until the client resets it */
    bool multiplayer;
    int  mp_setup_cursor;
    bool serial_multiplayer;
    bool serial_is_pacman;
    bool serial_connected;
    bool serial_remote_is_pacman;
    bool serial_remote_rematch;
} GameModel;

extern GameModel model;

/* True on the Ghost machine in serial multiplayer: it owns only Blinky and
 * receives everything else (Pacman, AI ghosts, score, map, win/lose) from the
 * host, so it must skip all game-authority logic. */
static inline bool model_is_serial_client(void) {
    return model.serial_multiplayer && !model.serial_is_pacman;
}

/* True on the Pacman machine in serial multiplayer: it is the game authority and
 * streams the full state to the Ghost machine every frame. */
static inline bool model_is_serial_host(void) {
    return model.serial_multiplayer && model.serial_is_pacman;
}

void model_init(void);
void model_start_game(void);
void model_reset_positions(void);
void model_game_update(void);
bool model_pacman_ghost_collision(const Entity *ghost);

bool entity_is_at_decision_point(const Entity *entity);
bool entity_can_move(const Entity *entity, Direction dir, bool allow_ghost_door);
void entity_update_position(Entity *entity);
void entity_step_controlled(Entity *entity);

char model_get_tile(int row, int col);
void model_set_tile(int row, int col, char val);

int16_t col_to_pixel(int col);
int16_t row_to_pixel(int row);
int pixel_to_col(int16_t x);
int pixel_to_row(int16_t y);

#endif
