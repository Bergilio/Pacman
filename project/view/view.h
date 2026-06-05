#ifndef VIEW_H
#define VIEW_H

#include <lcom/lcf.h>

/**
 * @file view.h
 * @brief Public rendering entry points: one-time sprite load and the per-frame draw.
 */

/** @brief Load all XPM sprites into memory; call once at startup. */
void view_init(void);

/** @brief Render the current frame for the active UI state to the back buffer. */
void view_draw_game(void);

#endif
