/**
 * @file effectModel.c
 * @brief Timed-effect state machine: the descriptor table plus query/mutate/tick helpers.
 *
 * All operations loop over model.effects[] and effect_table[] (see effects.h) so adding
 * an effect is one enum value + one table row, with no per-effect code elsewhere.
 */
#include "model.h"

/* Descriptor table — one row per EffectId, in enum (HUD-stacking) order.
 * Durations and the scared flash threshold stay as named macros in model.h. */
const EffectDesc effect_table[EFFECT_COUNT] = {
    [EFF_SPEED]      = { SPEED_BOOST_DURATION, "SPEED",   0xFFFF00, 0x02 },
    [EFF_FREEZE]     = { FREEZE_DURATION,      "FREEZE",  0x00FFFF, 0x04 },
    [EFF_WALL_BREAK] = { WALL_BREAK_DURATION,  "BREAKER", 0xFF8800, 0x08 },
    [EFF_SCARED]     = { SCARED_DURATION,      "SCARED",  0x2121FF, 0x01 },
    [EFF_INVIS]      = { INVIS_DURATION,       "INVIS",   0xAAEEFF, 0x10 },
    [EFF_1UP]        = { LIFE_FLASH_DURATION,  NULL,      0,        0x00 },
};

bool effect_on(EffectId id) {
    return model.effects[id].active;
}

uint32_t effect_timer(EffectId id) {
    return model.effects[id].timer;
}

void effect_start(EffectId id) {
    model.effects[id].active = true;
    model.effects[id].timer  = 0;
}

void effect_stop(EffectId id) {
    model.effects[id].active = false;
    model.effects[id].timer  = 0;
}

void effect_set(EffectId id, bool on) {
    model.effects[id].active = on;
}

/* Count down every active effect and clear it when its duration elapses.  FREEZE
 * holds the SCARED countdown (frozen ghosts shouldn't drain the eat window); every
 * other effect, FREEZE included, keeps ticking so the freeze itself still ends. */
void effects_tick(void) {
    for (int i = 0; i < EFFECT_COUNT; i++) {
        if (i == EFF_SCARED && effect_on(EFF_FREEZE)) continue;
        if (model.effects[i].active &&
            ++model.effects[i].timer >= effect_table[i].duration)
            model.effects[i].active = false;
    }
}

void effects_clear_all(void) {
    for (int i = 0; i < EFFECT_COUNT; i++)
        effect_stop((EffectId) i);
}
