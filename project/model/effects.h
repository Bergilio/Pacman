#ifndef EFFECTS_H
#define EFFECTS_H

#include <lcom/lcf.h>

/**
 * @file effects.h
 * @brief Timed effects (power-ups + the 1UP flash) — single source of truth.
 *
 * Every effect is a {active, timer} pair living in GameModel.effects[], and a
 * matching const descriptor in effect_table[] (duration, HUD label/colour, and
 * the bit it occupies in the serial STATE flags byte).  Ticking, HUD drawing
 * and serial (de)serialisation all loop over these two arrays instead of
 * repeating one block per effect.
 *
 * Enum order is the HUD stacking order (top to bottom).  The serial bit is NOT
 * derived from the index — it is stored in the descriptor, so reordering the
 * enum never changes the wire protocol.
 */

/** @brief Effect identifiers; enum order is the HUD stacking order (top to bottom). */
typedef enum {
    EFF_SPEED = 0,
    EFF_FREEZE,
    EFF_WALL_BREAK,
    EFF_SCARED,
    EFF_INVIS,
    EFF_1UP,          /* not a buff: the flashing "1UP" after an extra life */
    EFFECT_COUNT
} EffectId;

/** @brief Live per-effect state stored in GameModel.effects[]. */
typedef struct {
    bool     active;   /**< Whether the effect is currently in force. */
    uint32_t timer;    /**< Frames elapsed since it started; expires at its duration. */
} Effect;

/** @brief Constant per-effect descriptor (the immutable half), one per EffectId. */
typedef struct {
    uint32_t    duration;    /**< Frames the effect lasts. */
    const char *label;       /**< HUD drain-bar label; NULL → no bar (e.g. 1UP). */
    uint32_t    bar_color;   /**< HUD drain-bar colour. */
    uint8_t     serial_bit;  /**< Bit in the serial STATE flags byte; 0 → not synced. */
} EffectDesc;

/* Duration (frames) and flash threshold for each effect. */
#define SPEED_BOOST_DURATION   300
#define FREEZE_DURATION        300
#define WALL_BREAK_DURATION    300
#define INVIS_DURATION         400
#define LIFE_FLASH_DURATION    120
#define SCARED_DURATION        300
#define SCARED_FLASH_START     180

/** @brief The constant descriptor table, indexed by EffectId. Defined in effectModel.c. */
extern const EffectDesc effect_table[EFFECT_COUNT];

/**
 * @brief Whether an effect is currently active.
 * @param id The effect to query.
 * @return true if active.
 */
bool     effect_on(EffectId id);

/**
 * @brief Frames elapsed since the effect started.
 * @param id The effect to query.
 * @return The effect's timer value.
 */
uint32_t effect_timer(EffectId id);

/**
 * @brief Start an effect: active = true, timer = 0.
 * @param id The effect to start.
 */
void     effect_start(EffectId id);

/**
 * @brief Stop an effect: active = false, timer = 0.
 * @param id The effect to stop.
 */
void     effect_stop(EffectId id);

/**
 * @brief Set an effect's active flag without touching its timer (used by serial sync).
 * @param id The effect to set.
 * @param on New active state.
 */
void     effect_set(EffectId id, bool on);

/**
 * @brief Advance every active effect's timer and expire those that reached their duration.
 *
 * While FREEZE is active the SCARED countdown is held, so a freeze grabbed mid-scare
 * doesn't burn the ghost-eating window — the scared phase resumes when freeze ends.
 */
void     effects_tick(void);

/** @brief Reset all effects to inactive (new game / init). */
void     effects_clear_all(void);

#endif
