#ifndef CONTROLLER_INTERNAL_H
#define CONTROLLER_INTERNAL_H

#include <lcom/lcf.h>
#include "view/layout.h"
#include "model/serialModel.h"

/**
 * @file controllerInternal.h
 * @brief Controller-private interface: UI state transitions, shared widget helpers and
 *        the per-screen keyboard/mouse handlers.
 *
 * Shared across the controller .c files but not exposed to the model/view/serial layers.
 * The ui_enter_* functions perform the state change plus any per-screen entry setup.
 */

/** @brief Enter the main menu. */
void ui_enter_menu(void);
/** @brief Enter the pause overlay. */
void ui_enter_paused(void);
/** @brief Resume / enter the in-game state. */
void ui_enter_playing(void);
/** @brief Enter the settings screen. */
void ui_enter_settings(void);
/** @brief Enter the multiplayer setup screen. */
void ui_enter_mp_setup(void);
/** @brief Enter the waiting-for-rematch screen. */
void ui_enter_wait_rematch(void);
/** @brief Enter the win end-screen (and record the score). */
void ui_enter_win(void);
/** @brief Enter the lose end-screen (and record the score). */
void ui_enter_lose(void);
/** @brief Enter the leaderboard screen. */
void ui_enter_leaderboard(void);

/* ---- Shared menu-list widget helpers (defined in controller.c) ---- */

/**
 * @brief Index of the vertical-list option under the cursor, or -1.
 *
 * Options are a column of opt_w x opt_h boxes starting at (opt_x, base_y), spaced by gap.
 * @param opt_x Left pixel of the option column.
 * @param opt_w Option width.
 * @param base_y Top pixel of the first option.
 * @param gap Vertical spacing between option tops.
 * @param opt_h Option height.
 * @param count Number of options.
 * @return The hovered option index, or -1 if none.
 */
int  ui_list_hit(int opt_x, int opt_w, int base_y, int gap, int opt_h, int count);

/**
 * @brief Confine the cursor to a panel rectangle (the modal screens).
 * @param x Panel left. @param y Panel top. @param w Panel width. @param h Panel height.
 */
void ui_clamp_panel(int x, int y, int w, int h);

/**
 * @brief Whether the left button went down this frame (press edge, not hold).
 * @param pp The current mouse packet.
 * @return true on the press edge.
 */
bool ui_clicked(const struct packet *pp);

/**
 * @brief Step a selection index by delta with wraparound.
 * @param sel Current index. @param delta Step (+1/-1). @param count Number of options.
 * @return The new index in [0, count).
 */
int  ui_nav(int sel, int delta, int count);

/* ---- Per-screen input handlers (one pair per UI state) ---- */

void menu_handle_kbd(uint8_t scancode);        /**< Main-menu key handler. */
void menu_handle_mouse(struct packet *pp);     /**< Main-menu mouse handler. */

void pause_handle_kbd(uint8_t scancode);       /**< Pause-menu key handler. */
void pause_handle_mouse(struct packet *pp);    /**< Pause-menu mouse handler. */

void settings_handle_kbd(uint8_t scancode);    /**< Settings key handler. */
void settings_handle_mouse(struct packet *pp); /**< Settings mouse handler. */

void game_handle_kbd(uint8_t scancode);        /**< In-game key handler. */
void game_handle_mouse(struct packet *pp);     /**< In-game mouse handler. */

void endscreen_handle_kbd(uint8_t scancode);   /**< Win/lose end-screen key handler. */
void endscreen_handle_mouse(struct packet *pp);/**< Win/lose end-screen mouse handler. */

void wait_rematch_handle_kbd(uint8_t scancode);    /**< Wait-rematch key handler. */
void wait_rematch_handle_mouse(struct packet *pp); /**< Wait-rematch mouse handler. */

void mp_setup_handle_kbd(uint8_t scancode);    /**< MP-setup key handler. */
void mp_setup_handle_mouse(struct packet *pp); /**< MP-setup mouse handler. */

void leaderboard_handle_kbd(uint8_t scancode); /**< Leaderboard key handler. */
void leaderboard_handle_mouse(struct packet *pp);/**< Leaderboard mouse handler. */

#endif
