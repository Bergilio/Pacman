/**
 * @file fruitModel.c
 * @brief Collectible-fruit logic: the descriptor table, spawn/pickup tick and pickup effects.
 *
 * The uniform spawn/pickup/scoring loop is data-driven from fruit_table[] (see fruits.h);
 * only on_fruit_picked() stays a switch, because each fruit's consequence is irregular.
 */
#include "model.h"

/* Descriptor table — one row per FruitId.  Thresholds, cells and points stay as
 * named macros in model.h; here they line up in one place per fruit. */
const FruitDesc fruit_table[FRUIT_COUNT] = {
    [FRUIT_CHERRY]     = { CHERRY_SCORE_THRESHOLD,     CHERRY_ROW,     CHERRY_COL,     100, 0x01 },
    [FRUIT_STRAWBERRY] = { STRAWBERRY_SCORE_THRESHOLD, STRAWBERRY_ROW, STRAWBERRY_COL, 150, 0x02 },
    [FRUIT_APPLE]      = { APPLE_SCORE_THRESHOLD,      APPLE_ROW,      APPLE_COL,      200, 0x04 },
    [FRUIT_MELON]      = { MELON_SCORE_THRESHOLD,      MELON_ROW,      MELON_COL,      200, 0x08 },
    [FRUIT_GALAXIAN]   = { GALAXIAN_SCORE_THRESHOLD,   GALAXIAN_ROW,   GALAXIAN_COL,   250, 0x10 },
};

bool fruit_active(FruitId id) {
    return model.fruits[id].active;
}

void fruits_clear_all(void) {
    for (int i = 0; i < FRUIT_COUNT; i++) {
        model.fruits[i].active = false;
        model.fruits[i].used   = false;
    }
}

/**
 * @brief Apply the irregular consequence of eating a fruit (the part not in the table).
 * @param id The fruit that was picked up.
 */
static void on_fruit_picked(FruitId id) {
    switch (id) {
        case FRUIT_CHERRY:     effect_start(EFF_SPEED);      break;
        case FRUIT_STRAWBERRY: effect_start(EFF_FREEZE);     break;
        case FRUIT_APPLE:      model.lives++; effect_start(EFF_1UP); break;
        case FRUIT_MELON:      effect_start(EFF_WALL_BREAK);  break;
        case FRUIT_GALAXIAN:   effect_start(EFF_INVIS); break;
        default: break;
    }
}

void fruits_update(int pac_row, int pac_col) {
    for (int i = 0; i < FRUIT_COUNT; i++) {
        const FruitDesc *d = &fruit_table[i];
        Fruit *f = &model.fruits[i];

        if (!f->active && !f->used && model.score >= d->threshold)
            f->active = true;
        if (f->active && pac_row == d->row && pac_col == d->col) {
            f->active = false;
            f->used   = true;
            model.score += d->points;
            on_fruit_picked((FruitId) i);
        }
    }
}
