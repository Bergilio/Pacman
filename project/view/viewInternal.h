#ifndef VIEW_INTERNAL_H
#define VIEW_INTERNAL_H

#include <lcom/lcf.h>
#include "model/model.h"
#include "graphics/graphics.h"
#include "view/layout.h"

/* sprites definidos em view.c */
extern xpm_image_t img_right, img_left, img_up, img_down, img_closed;
extern xpm_image_t img_wall[16];
extern xpm_image_t img_ghost[GHOST_COUNT][4];   /* [GhostId][dir] */
extern xpm_image_t img_scared_blue, img_scared_white;
extern xpm_image_t img_pellet_small, img_pellet_large;
extern xpm_image_t img_fruit[FRUIT_COUNT];   /* indexed by FruitId */
extern xpm_image_t digit_imgs[10];
extern xpm_image_t font_alpha[26];
extern xpm_image_t font_hyphen;

/* helpers definidos em view.c */
void draw_number(int num, uint16_t x, uint16_t y);
void draw_cursor(void);
void draw_string(const char *s, uint16_t x, uint16_t y);
void draw_string_scaled(const char *s, uint16_t x, uint16_t y, int scale);
/* A labelled menu button: white selection outline (when selected), filled
 * background, centred text.  Shared by every menu-style screen. */
void draw_button(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const char *label, uint32_t bg, bool selected);

/* ---- Tick-driven animation ---- */

/* On/off blink: true for `period` ticks, false for the next `period`. */
static inline bool anim_blink(uint32_t tick, int period) {
    return (tick / period) % 2 == 0;
}

/* A looping animated sprite: cycles `frames` (an array of frame pointers, cf.
 * the sprite_t** in the lecture) one frame every `ticks_per_frame`. */
typedef struct {
    xpm_image_t * const *frames;
    int n_frames;
    int ticks_per_frame;
} AnimSprite;

/* The frame of `a` that should show at the given tick. */
xpm_image_t *anim_current(const AnimSprite *a, uint32_t tick);
xpm_image_t *current_pac_img(void);
xpm_image_t *get_ghost_sprite(xpm_image_t *sprites, const Entity *ghost);
void draw_input_row(const char *label, int label_len, InputScheme selected, InputScheme other, uint16_t y, bool focused);

/* funções de render por estado */
void render_playing(void);
void render_menu(void);
void render_pause(void);
void render_settings(void);
void render_win(void);
void render_lose(void);
void render_wait_rematch(void);
void render_mp_setup(void);

#endif
