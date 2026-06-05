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

/**
 * @file model.h
 * @brief The central game model: the single GameModel aggregate, mode predicates,
 *        the game lifecycle API and grid/pixel coordinate helpers.
 *
 * `model` is the one global instance every layer reads and the model layer mutates.
 * Per-subsystem state (effects, fruits, serial, settings, UI) lives in the dedicated
 * headers included above; this header ties them together and owns the board itself.
 */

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

/**
 * @brief The game's three modes.
 *
 * A single field, so the old illegal combination of two independent multiplayer
 * booleans can't happen. Serial host vs client is a further split on
 * serial.is_pacman (see the predicates below).
 */
typedef enum {
    MODE_SINGLE,     /**< One player vs the AI ghosts. */
    MODE_LOCAL_2P,   /**< Two players on one machine: Pacman + Blinky. */
    MODE_SERIAL,     /**< Two machines over the serial line. */
} GameMode;

#define LEADERBOARD_MAX 10

/** @brief One leaderboard record: player name, score and date. */
typedef struct {
    char name[10];  /**< Player name, e.g. "USER-10\0". */
    int  score;     /**< Final score. */
    char date[9];   /**< Date the score was set, "DD-MM-YY\0". */
} LeaderEntry;

/** @brief The complete game state — the single global aggregate read by every layer. */
typedef struct {
    Entity pacman;                     /**< Pacman's entity. */
    Entity ghosts[GHOST_COUNT];        /**< Ghosts, indexed by GhostId, in lockstep with ghost_table. */
    char map[MAP_ROWS][MAP_COLS + 1];  /**< Board grid; +1 column for the string null terminator. */
    uint32_t animation_tick;           /**< Frame counter driving sprite animation. */
    GhostAIState ghost_ai;             /**< Shared scatter/chase + release state. */
    int score;                         /**< Current score. */
    int lives;                         /**< Lives remaining; 0 → game over. */
    int pellets_remaining;             /**< '.' + 'o' left on the board; win at 0 (host-side). */
    Effect effects[EFFECT_COUNT];      /**< Power-ups + 1UP flash; see effects.h. */
    Fruit fruits[FRUIT_COUNT];         /**< Collectible fruits; see fruits.h. */
    GameMode mode;                     /**< Active game mode. */
    UiState ui;                        /**< UI/navigation state. */
    SettingsState settings;            /**< User input preferences. */
    SerialState serial;                /**< Serial session state. */
    LeaderEntry  lb[LEADERBOARD_MAX];  /**< Loaded leaderboard entries. */
    int          lb_count;             /**< Number of valid entries in lb[]. */
    int          lb_next_user;         /**< Next auto-generated "USER-N" id. */
} GameModel;

/** @brief The single global model instance (defined in initModel.c). */
extern GameModel model;

/** @brief Whether the active mode is serial (two machines). @return true if serial. */
static inline bool mode_is_serial(void)   { return model.mode == MODE_SERIAL; }
/** @brief Whether the active mode is local two-player. @return true if local 2P. */
static inline bool mode_is_local_2p(void) { return model.mode == MODE_LOCAL_2P; }

/**
 * @brief True on the Ghost machine: drives only Blinky, receives everything else.
 * @return true if this is the serial client.
 */
static inline bool model_is_serial_client(void) {
    return model.mode == MODE_SERIAL && !model.serial.is_pacman;
}

/**
 * @brief True on the Pacman machine: game authority, streams state every frame.
 * @return true if this is the serial host.
 */
static inline bool model_is_serial_host(void) {
    return model.mode == MODE_SERIAL && model.serial.is_pacman;
}

/**
 * @brief Whether Blinky is human-driven (local 2P or serial); the AI never moves it then.
 * @return true if a player controls Blinky.
 */
static inline bool blinky_is_player_controlled(void) {
    return model.mode == MODE_LOCAL_2P || model.mode == MODE_SERIAL;
}


/** @brief Load the leaderboard from persistent storage into model.lb[]. */
void leaderboard_load(void);
/**
 * @brief Insert a score into the leaderboard (sorted, capped) and persist it.
 * @param score The score to record.
 */
void leaderboard_insert(int score);

/** @brief Initialise the whole model once at startup. */
void model_init(void);
/** @brief Start a new game: reset board, score, lives and positions. */
void model_start_game(void);
/** @brief Reset Pacman and the ghosts to their spawn tiles (life lost / new level). */
void model_reset_positions(void);
/** @brief Advance one frame of game logic (collisions, pellets, fruits, effects). Host-authority. */
void model_game_update(void);
/**
 * @brief Whether Pacman's hitbox currently overlaps a ghost's.
 * @param ghost The ghost to test against Pacman.
 * @return true on collision.
 */
bool model_pacman_ghost_collision(const Entity *ghost);

/**
 * @brief Read the map tile at a cell.
 * @param row Board row.
 * @param col Board column.
 * @return The tile character.
 */
char model_get_tile(int row, int col);
/**
 * @brief Write the map tile at a cell.
 * @param row Board row.
 * @param col Board column.
 * @param val New tile character.
 */
void model_set_tile(int row, int col, char val);
/** @brief Recompute pellets_remaining by scanning the current map. */
void model_count_pellets(void);

/** @brief Pixel x of a column's left edge. @param col Board column. @return Pixel x. */
int16_t col_to_pixel(int col);
/** @brief Pixel y of a row's top edge. @param row Board row. @return Pixel y. */
int16_t row_to_pixel(int row);
/** @brief Column containing a pixel x. @param x Pixel x. @return Board column. */
int pixel_to_col(int16_t x);
/** @brief Row containing a pixel y. @param y Pixel y. @return Board row. */
int pixel_to_row(int16_t y);

/**
 * @brief Column of the tile under an entity's centre.
 *
 * The canonical home of the +ENTITY_CENTER convention, so call sites never re-derive it.
 * @param e The entity.
 * @return Board column under its centre.
 */
static inline int entity_col(const Entity *e) { return pixel_to_col(e->x + ENTITY_CENTER); }
/**
 * @brief Row of the tile under an entity's centre.
 * @param e The entity.
 * @return Board row under its centre.
 */
static inline int entity_row(const Entity *e) { return pixel_to_row(e->y + ENTITY_CENTER); }

#endif
