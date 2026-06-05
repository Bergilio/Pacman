#ifndef FRUITS_H
#define FRUITS_H

#include <lcom/lcf.h>

/**
 * @file fruits.h
 * @brief Collectible fruits — single source of truth.
 *
 * Each fruit is an {active, used} pair in GameModel.fruits[], with a matching
 * const descriptor in fruit_table[] (score threshold to appear, board cell,
 * points, and the bit it occupies in the serial STATE fruit_vis byte).
 *
 * The uniform parts — appearing at a threshold, detecting the pickup, awarding
 * points, drawing the sprite, and (de)serialising visibility — loop over these
 * arrays.  The *consequence* of each pickup is irregular (cherry → speed, apple
 * → extra life, galaxian → invis + scatter), so it stays an explicit switch in
 * on_fruit_picked() rather than being forced into the table.
 *
 * Enum order is the fruit_vis bit order and the view's sprite-array order.
 */

/** @brief Fruit identifiers; enum order is the serial fruit_vis bit and sprite-array order. */
typedef enum {
    FRUIT_CHERRY = 0,
    FRUIT_STRAWBERRY,
    FRUIT_APPLE,
    FRUIT_MELON,
    FRUIT_GALAXIAN,
    FRUIT_COUNT
} FruitId;

/** @brief Live per-fruit state stored in GameModel.fruits[]. */
typedef struct {
    bool active;   /**< Sprite currently on the board, waiting to be eaten. */
    bool used;     /**< Already collected this game (never reappears). */
} Fruit;

/** @brief Constant per-fruit descriptor (the immutable half), one per FruitId. */
typedef struct {
    int      threshold;   /**< Score at which the fruit appears. */
    int      row, col;    /**< Board cell it sits on. */
    int      points;      /**< Score awarded on pickup. */
    uint8_t  serial_bit;  /**< Bit in the serial STATE fruit_vis byte. */
} FruitDesc;

/* Board cell and score threshold for each fruit, in FruitId order. */
#define CHERRY_ROW              20
#define CHERRY_COL              13
#define CHERRY_SCORE_THRESHOLD  250

#define STRAWBERRY_ROW              8
#define STRAWBERRY_COL              6
#define STRAWBERRY_SCORE_THRESHOLD  750

#define APPLE_ROW              28
#define APPLE_COL               6
#define APPLE_SCORE_THRESHOLD  1250

#define MELON_ROW              12
#define MELON_COL              21
#define MELON_SCORE_THRESHOLD  1750

#define GALAXIAN_ROW              28
#define GALAXIAN_COL              21
#define GALAXIAN_SCORE_THRESHOLD  2250

/** @brief The constant descriptor table, indexed by FruitId. Defined in fruitModel.c. */
extern const FruitDesc fruit_table[FRUIT_COUNT];

/**
 * @brief Whether a fruit's sprite is currently on the board.
 * @param id The fruit to query.
 * @return true if active.
 */
bool fruit_active(FruitId id);

/** @brief Reset all fruits to inactive/unused (new game / init). */
void fruits_clear_all(void);

/**
 * @brief Host-authority game tick: spawn fruits at their score threshold and resolve pickups.
 *
 * On pickup it awards points and fires the fruit's irregular effect (cherry → speed,
 * apple → extra life, galaxian → invis + scatter).
 * @param pac_row Pacman's current row.
 * @param pac_col Pacman's current column.
 */
void fruits_update(int pac_row, int pac_col);

#endif
