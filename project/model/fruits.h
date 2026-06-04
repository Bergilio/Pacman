#ifndef FRUITS_H
#define FRUITS_H

#include <lcom/lcf.h>

/*
 * Collectible fruits — single source of truth.
 * ---------------------------------------------------------------------------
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
typedef enum {
    FRUIT_CHERRY = 0,
    FRUIT_STRAWBERRY,
    FRUIT_APPLE,
    FRUIT_MELON,
    FRUIT_GALAXIAN,
    FRUIT_COUNT
} FruitId;

typedef struct {
    bool active;   /* sprite currently on the board, waiting to be eaten */
    bool used;     /* already collected this game (never reappears) */
} Fruit;

typedef struct {
    int      threshold;   /* score at which the fruit appears */
    int      row, col;    /* board cell it sits on */
    int      points;      /* score awarded on pickup */
    uint8_t  serial_bit;  /* bit in the STATE fruit_vis byte */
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

extern const FruitDesc fruit_table[FRUIT_COUNT];

bool fruit_active(FruitId id);
void fruits_clear_all(void);   /* reset all fruits (new game / init) */

/* Host-authority game tick: spawn fruits at their threshold, and on pickup award
 * points and fire the fruit's effect.  pac_row/pac_col is Pacman's current cell. */
void fruits_update(int pac_row, int pac_col);

#endif
