#ifndef VIEW_INTERNAL_H
#define VIEW_INTERNAL_H

#include <lcom/lcf.h>
#include "model/model.h"
#include "graphics.h"
#include "view/layout.h"

/**
 * @file viewInternal.h
 * @brief View-private interface: the loaded sprite atlas, drawing helpers and the
 *        per-state render functions, shared between view.c and the per-screen views.
 */

/* Sprite atlas — all loaded once by view_init() and defined in view.c. */
extern xpm_image_t img_right, img_left, img_up, img_down, img_closed; /**< Pacman frames. */
extern xpm_image_t img_wall[16];                  /**< Wall tiles, indexed by neighbour bitmask. */
extern xpm_image_t img_ghost[GHOST_COUNT][4];     /**< Ghost sprites, indexed [GhostId][dir]. */
extern xpm_image_t img_scared_blue, img_scared_white; /**< Frightened-ghost frames. */
extern xpm_image_t img_eyes[4];                   /**< Eaten-ghost eyes, indexed by direction. */
extern xpm_image_t img_pellet_small, img_pellet_large; /**< Pellet and power-pellet. */
extern xpm_image_t img_fruit[FRUIT_COUNT];        /**< Fruit sprites, indexed by FruitId. */
extern xpm_image_t digit_imgs[10];                /**< Digit glyphs 0-9. */
extern xpm_image_t font_alpha[26];                /**< Letter glyphs A-Z. */
extern xpm_image_t font_hyphen;                   /**< Hyphen glyph. */

/* Drawing helpers (defined in view.c). */

/**
 * @brief Draw a non-negative integer using the digit sprites.
 * @param num The number to draw.
 * @param x Left pixel.
 * @param y Top pixel.
 */
void draw_number(int num, uint16_t x, uint16_t y);

/** @brief Draw the mouse cursor at its current position. */
void draw_cursor(void);

/**
 * @brief Draw an uppercase string using the font glyphs.
 * @param s The string (A-Z, digits, '-', spaces).
 * @param x Left pixel.
 * @param y Top pixel.
 */
void draw_string(const char *s, uint16_t x, uint16_t y);

/**
 * @brief Draw a string scaled by an integer factor.
 * @param s The string.
 * @param x Left pixel.
 * @param y Top pixel.
 * @param scale Integer scale factor.
 */
void draw_string_scaled(const char *s, uint16_t x, uint16_t y, int scale);

/**
 * @brief Draw a labelled menu button (selection outline, filled background, centred text).
 *
 * Shared by every menu-style screen.
 * @param x Left pixel. @param y Top pixel. @param w Width. @param h Height.
 * @param label Button text.
 * @param bg Background colour.
 * @param selected Whether to draw the white selection outline.
 */
void draw_button(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const char *label, uint32_t bg, bool selected);

/* ---- Tick-driven animation ---- */

/**
 * @brief On/off blink helper: true for `period` ticks, false for the next `period`.
 * @param tick The animation tick counter.
 * @param period Half-period in ticks.
 * @return true during the "on" half of the cycle.
 */
static inline bool anim_blink(uint32_t tick, int period) {
    return (tick / period) % 2 == 0;
}

/** @brief The Pacman sprite for the current animation tick and direction. @return Sprite image. */
xpm_image_t *current_pac_img(void);

/**
 * @brief The sprite for a ghost given its state (normal/scared/eaten) and direction.
 * @param sprites The ghost's per-direction normal-sprite array.
 * @param ghost The ghost whose state selects the sprite.
 * @return The image to draw.
 */
xpm_image_t *get_ghost_sprite(xpm_image_t *sprites, const Entity *ghost);

/**
 * @brief Draw one input-scheme selection row (a label plus the scheme buttons).
 * @param label Row label text.
 * @param label_len Label length in characters.
 * @param selected The currently chosen scheme (highlighted).
 * @param other A scheme to mark as taken by the other player (greyed), or -1 for none.
 * @param y Row top pixel.
 * @param focused Whether this row has keyboard focus.
 */
void draw_input_row(const char *label, int label_len, InputScheme selected, InputScheme other, uint16_t y, bool focused);

/* Per-state render functions — one per GameState, dispatched by view_draw_game(). */
void render_playing(void);       /**< Render the in-game screen. */
void render_menu(void);          /**< Render the main menu. */
void render_pause(void);         /**< Render the pause overlay. */
void render_settings(void);      /**< Render the settings screen. */
void render_win(void);           /**< Render the win end-screen. */
void render_lose(void);          /**< Render the lose end-screen. */
void render_wait_rematch(void);  /**< Render the waiting-for-rematch screen. */
void render_mp_setup(void);      /**< Render the serial multiplayer setup screen. */
void render_leaderboard(void);   /**< Render the leaderboard screen. */

#endif
