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
/* Half an entity: used both to sample the tile under an entity's centre
 * (pixel_to_*(coord + ENTITY_CENTER)) and as the spawn offset within a column. */
#define ENTITY_CENTER (PAC_SIZE / 2)

#define MAP_ROWS     36
#define MAP_COLS     28
#define MAP_X_OFFSET 176
#define MAP_Y_OFFSET 12
#define TILE_SIZE    16

/* The game's three modes — a single field, so the old illegal combination of two
 * independent multiplayer booleans can't happen.  Serial host vs client is a
 * further split on serial.is_pacman (see the predicates below). */
typedef enum {
    MODE_SINGLE,     /* one player vs the AI ghosts */
    MODE_LOCAL_2P,   /* two players on one machine: Pacman + Blinky */
    MODE_SERIAL,     /* two machines over the serial line */
} GameMode;

#define LEADERBOARD_MAX 10

typedef struct {
    char name[10];  /* "USER-10\0" */
    int  score;
    char date[9];   /* "DD-MM-YY\0" */
} LeaderEntry;

typedef struct {
    Entity pacman;
    Entity ghosts[GHOST_COUNT];        /* indexed by GhostId (ghost.h), in lockstep with ghost_table */
    char map[MAP_ROWS][MAP_COLS + 1];  /* +1 for the string-literal null terminator */
    uint32_t animation_tick;
    GhostAIState ghost_ai;
    int score;
    int lives;
    int pellets_remaining;    /* '.' + 'o' left on the board; win at 0 (host-side) */
    Effect effects[EFFECT_COUNT];   /* power-ups + 1UP flash; see effects.h */
    Fruit fruits[FRUIT_COUNT];      /* collectible fruits; see fruits.h */
    GameMode mode;
    UiState ui;
    SettingsState settings;
    SerialState serial;
    LeaderEntry  lb[LEADERBOARD_MAX];
    int          lb_count;
    int          lb_next_user;
} GameModel;

extern GameModel model;

static inline bool mode_is_serial(void)   { return model.mode == MODE_SERIAL; }
static inline bool mode_is_local_2p(void) { return model.mode == MODE_LOCAL_2P; }

/* True on the Ghost machine: drives only Blinky, receives everything else. */
static inline bool model_is_serial_client(void) {
    return model.mode == MODE_SERIAL && !model.serial.is_pacman;
}

/* True on the Pacman machine: game authority, streams state every frame. */
static inline bool model_is_serial_host(void) {
    return model.mode == MODE_SERIAL && model.serial.is_pacman;
}

/* Blinky is human-driven in both local 2P and serial; the AI never moves it. */
static inline bool blinky_is_player_controlled(void) {
    return model.mode == MODE_LOCAL_2P || model.mode == MODE_SERIAL;
}


void leaderboard_load(void);
void leaderboard_insert(int score);

void model_init(void);
void model_start_game(void);
void model_reset_positions(void);
void model_game_update(void);
bool model_pacman_ghost_collision(const Entity *ghost);

char model_get_tile(int row, int col);
void model_set_tile(int row, int col, char val);
void model_count_pellets(void);   /* recompute pellets_remaining from the current map */

int16_t col_to_pixel(int col);
int16_t row_to_pixel(int row);
int pixel_to_col(int16_t x);
int pixel_to_row(int16_t y);

/* Tile under an entity's centre — the canonical place the +ENTITY_CENTER
 * convention lives, so call sites never re-derive it. */
static inline int entity_col(const Entity *e) { return pixel_to_col(e->x + ENTITY_CENTER); }
static inline int entity_row(const Entity *e) { return pixel_to_row(e->y + ENTITY_CENTER); }

#endif
