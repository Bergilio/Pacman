#ifndef MODEL_H
#define MODEL_H

#include <lcom/lcf.h>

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

#define MENU_OPT_X   250
#define MENU_OPT_Y0  260
#define MENU_OPT_W   300
#define MENU_OPT_H   44
#define MENU_OPT_GAP 64

/* geometria do painel de pausa – partilhada entre view.c e controller.c */
#define PAUSE_PANEL_W  340
#define PAUSE_PANEL_H  290
#define PAUSE_PANEL_X  ((SCREEN_W - PAUSE_PANEL_W) / 2)
#define PAUSE_PANEL_Y  ((SCREEN_H - PAUSE_PANEL_H) / 2)

#define PAUSE_OPT_W   260
#define PAUSE_OPT_H    44
#define PAUSE_OPT_GAP  56
#define PAUSE_OPT_X   ((SCREEN_W - PAUSE_OPT_W) / 2)
#define PAUSE_OPT_Y0  (PAUSE_PANEL_Y + 90)

/* geometria do painel de fim de jogo (win/lose/waiting) */
#define END_PANEL_W  400
#define END_PANEL_H  330
#define END_PANEL_X  ((SCREEN_W - END_PANEL_W) / 2)
#define END_PANEL_Y  ((SCREEN_H - END_PANEL_H) / 2)

#define END_OPT_W   280
#define END_OPT_H    48
#define END_OPT_GAP  64
#define END_OPT_X   ((SCREEN_W - END_OPT_W) / 2)
#define END_OPT_Y0  (END_PANEL_Y + 175)

/* input grid (settings + mp-setup) */
#define INPUT_SCHEME_COUNT  2
#define GRID_BTN_W        130
#define GRID_BTN_H         48
#define GRID_BTN_GAP       24
#define GRID_LABEL_W      110
#define GRID_LABEL_GAP     30
#define GRID_START_Y      210
#define GRID_ROW_STEP      90
#define GRID_TOTAL_W      (GRID_LABEL_W + GRID_LABEL_GAP + INPUT_SCHEME_COUNT * (GRID_BTN_W + GRID_BTN_GAP) - GRID_BTN_GAP)
#define GRID_LEFT         ((SCREEN_W - GRID_TOTAL_W) / 2)
#define GRID_BTNS_X       (GRID_LEFT + GRID_LABEL_W + GRID_LABEL_GAP)

typedef enum {
    DIR_NONE,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef enum {
    INPUT_WASD = 0,
    INPUT_ARROWS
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
    MenuOption menu_selected;
    int pause_selected;
    int end_selected;
    int16_t mouse_x, mouse_y;
    bool mouse_lb_prev;
    InputScheme sp_input;
    InputScheme mp_pacman_input;
    InputScheme mp_blinky_input;
    bool cherry_active;
    bool cherry_used;
    bool speed_boost;
    uint32_t speed_timer;
    bool strawberry_active;
    bool strawberry_used;
    bool freeze_active;
    uint32_t freeze_timer;
    bool apple_active;
    bool apple_used;
    bool melon_active;
    bool melon_used;
    bool wall_break;
    uint32_t wall_break_timer;
    bool life_gained;
    uint32_t life_timer;
    bool galaxian_active;
    bool galaxian_used;
    bool invisibility_active;
    uint32_t invis_timer;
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

#define SCREEN_W  800
#define SCREEN_H  600
#define PAC_SIZE  16

#define MAP_X_OFFSET 176
#define MAP_Y_OFFSET 12
#define TILE_SIZE    16

#define CHERRY_ROW             20
#define CHERRY_COL             13
#define CHERRY_SCORE_THRESHOLD 250
#define SPEED_BOOST_DURATION   300

#define STRAWBERRY_ROW             8
#define STRAWBERRY_COL             6
#define STRAWBERRY_SCORE_THRESHOLD 750
#define FREEZE_DURATION        300

#define APPLE_ROW              28
#define APPLE_COL              6
#define APPLE_SCORE_THRESHOLD  1250

#define MELON_ROW              12
#define MELON_COL              21
#define MELON_SCORE_THRESHOLD  1750
#define WALL_BREAK_DURATION    300

#define GALAXIAN_ROW              28
#define GALAXIAN_COL              21
#define GALAXIAN_SCORE_THRESHOLD  2250
#define INVIS_DURATION         400

#define LIFE_FLASH_DURATION    120

#define SCARED_DURATION        300
#define SCARED_FLASH_START     180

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
void model_tick_effects(void);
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
