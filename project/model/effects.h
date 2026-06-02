#ifndef EFFECTS_H
#define EFFECTS_H

#include <lcom/lcf.h>

/*
 * Timed effects (power-ups + the 1UP flash) — single source of truth.
 * ---------------------------------------------------------------------------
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
typedef enum {
    EFF_SPEED = 0,
    EFF_FREEZE,
    EFF_WALL_BREAK,
    EFF_SCARED,
    EFF_INVIS,
    EFF_1UP,          /* not a buff: the flashing "1UP" after an extra life */
    EFFECT_COUNT
} EffectId;

typedef struct {
    bool     active;
    uint32_t timer;
} Effect;

typedef struct {
    uint32_t    duration;    /* frames the effect lasts */
    const char *label;       /* HUD drain-bar label; NULL → no bar (e.g. 1UP) */
    uint32_t    bar_color;   /* HUD drain-bar colour */
    uint8_t     serial_bit;  /* bit in the STATE flags byte; 0 → not synced */
} EffectDesc;

/* Duration (frames) and flash threshold for each effect. */
#define SPEED_BOOST_DURATION   300
#define FREEZE_DURATION        300
#define WALL_BREAK_DURATION    300
#define INVIS_DURATION         400
#define LIFE_FLASH_DURATION    120
#define SCARED_DURATION        300
#define SCARED_FLASH_START     180

extern const EffectDesc effect_table[EFFECT_COUNT];

/* Queries / mutations on the live model.effects[] state. */
bool     effect_on(EffectId id);
uint32_t effect_timer(EffectId id);
void     effect_start(EffectId id);   /* active = true, timer = 0 */
void     effect_stop(EffectId id);    /* active = false, timer = 0 */
void     effect_set(EffectId id, bool on);  /* set active, leave timer alone */

void     effects_tick(void);          /* advance every active timer, expire when due */
void     effects_clear_all(void);     /* reset all effects (new game / init) */

#endif
