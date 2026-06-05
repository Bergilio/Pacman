#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <lcom/lcf.h>

/**
 * @file controller.h
 * @brief Top-level controller: routes keyboard/mouse input and advances the game per frame.
 *
 * These three entry points are called from the main interrupt loop. Each dispatches to
 * the per-screen handler for the active UI state.
 */

/** @brief Set true to request the main loop exit (chosen EXIT in the menu). */
extern bool exit_game;

/**
 * @brief Route a keyboard scancode to the active screen's handler.
 * @param scancode The make/break scancode from the KBC.
 */
void controller_handle_kbd(uint8_t scancode);

/**
 * @brief Apply a mouse packet (move the cursor) and route it to the active screen.
 * @param pp The parsed mouse packet.
 */
void controller_handle_mouse(struct packet *pp);

/** @brief Advance the game/UI by one frame (timer tick). */
void controller_update_game(void);

#endif
