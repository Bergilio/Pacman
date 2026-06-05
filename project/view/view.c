/**
 * @file view.c
 * @brief Sprite loading, shared drawing helpers and the top-level per-frame dispatch.
 *
 * Owns the sprite atlas (loaded once by view_init) and the primitives every screen reuses
 * — text, numbers, buttons, the cursor and entity-sprite selection. view_draw_game()
 * dispatches to the per-state render_* functions and flips the back buffer.
 */
#include "view.h"
#include "viewInternal.h"
#include "sprites/pacman.h"
#include "sprites/wall_tiles.h"
#include "sprites/ghosts.h"
#include "sprites/items.h"
#include "sprites/font.h"
#include <stdio.h>

xpm_image_t img_right, img_left, img_up, img_down, img_closed;
xpm_image_t img_invis_right, img_invis_left, img_invis_up, img_invis_down, img_invis_closed;
xpm_image_t img_wall[16];
xpm_image_t img_ghost[GHOST_COUNT][4];   /* [GhostId][dir]: red, pink, cyan, orange */
xpm_image_t img_scared_blue, img_scared_white;
xpm_image_t img_eyes[4]; /* [dir_to_index]: right, left, up, down */
xpm_image_t img_pellet_small, img_pellet_large;
xpm_image_t img_fruit[FRUIT_COUNT];   /* indexed by FruitId */
xpm_image_t digit_imgs[10];
xpm_image_t font_alpha[26];
xpm_image_t font_hyphen;

void view_init(void) {
    xpm_load((xpm_map_t) pacman_right_xpm, XPM_8_8_8_8, &img_right);
    xpm_load((xpm_map_t) pacman_left_xpm,  XPM_8_8_8_8, &img_left);
    xpm_load((xpm_map_t) pacman_up_xpm,    XPM_8_8_8_8, &img_up);
    xpm_load((xpm_map_t) pacman_down_xpm,  XPM_8_8_8_8, &img_down);
    xpm_load((xpm_map_t) pacman_closed_xpm,XPM_8_8_8_8, &img_closed);
    xpm_load((xpm_map_t) pacman_invis_right_xpm, XPM_8_8_8_8, &img_invis_right);
    xpm_load((xpm_map_t) pacman_invis_left_xpm,  XPM_8_8_8_8, &img_invis_left);
    xpm_load((xpm_map_t) pacman_invis_up_xpm,    XPM_8_8_8_8, &img_invis_up);
    xpm_load((xpm_map_t) pacman_invis_down_xpm,  XPM_8_8_8_8, &img_invis_down);
    xpm_load((xpm_map_t) pacman_invis_closed_xpm,XPM_8_8_8_8, &img_invis_closed);
    for (int i = 0; i < 16; i++)
        xpm_load((xpm_map_t) wall_tile_xpms[i], XPM_8_8_8_8, &img_wall[i]);

    xpm_load((xpm_map_t) ghost_red_right_xpm,  XPM_8_8_8_8, &img_ghost[GHOST_BLINKY][0]);
    xpm_load((xpm_map_t) ghost_red_left_xpm,   XPM_8_8_8_8, &img_ghost[GHOST_BLINKY][1]);
    xpm_load((xpm_map_t) ghost_red_up_xpm,     XPM_8_8_8_8, &img_ghost[GHOST_BLINKY][2]);
    xpm_load((xpm_map_t) ghost_red_down_xpm,   XPM_8_8_8_8, &img_ghost[GHOST_BLINKY][3]);

    xpm_load((xpm_map_t) ghost_pink_right_xpm, XPM_8_8_8_8, &img_ghost[GHOST_PINKY][0]);
    xpm_load((xpm_map_t) ghost_pink_left_xpm,  XPM_8_8_8_8, &img_ghost[GHOST_PINKY][1]);
    xpm_load((xpm_map_t) ghost_pink_up_xpm,    XPM_8_8_8_8, &img_ghost[GHOST_PINKY][2]);
    xpm_load((xpm_map_t) ghost_pink_down_xpm,  XPM_8_8_8_8, &img_ghost[GHOST_PINKY][3]);

    xpm_load((xpm_map_t) ghost_cyan_right_xpm, XPM_8_8_8_8, &img_ghost[GHOST_INKY][0]);
    xpm_load((xpm_map_t) ghost_cyan_left_xpm,  XPM_8_8_8_8, &img_ghost[GHOST_INKY][1]);
    xpm_load((xpm_map_t) ghost_cyan_up_xpm,    XPM_8_8_8_8, &img_ghost[GHOST_INKY][2]);
    xpm_load((xpm_map_t) ghost_cyan_down_xpm,  XPM_8_8_8_8, &img_ghost[GHOST_INKY][3]);

    xpm_load((xpm_map_t) ghost_orange_right_xpm, XPM_8_8_8_8, &img_ghost[GHOST_CLYDE][0]);
    xpm_load((xpm_map_t) ghost_orange_left_xpm,  XPM_8_8_8_8, &img_ghost[GHOST_CLYDE][1]);
    xpm_load((xpm_map_t) ghost_orange_up_xpm,    XPM_8_8_8_8, &img_ghost[GHOST_CLYDE][2]);
    xpm_load((xpm_map_t) ghost_orange_down_xpm,  XPM_8_8_8_8, &img_ghost[GHOST_CLYDE][3]);

    xpm_load((xpm_map_t) ghost_scared_blue_xpm,  XPM_8_8_8_8, &img_scared_blue);
    xpm_load((xpm_map_t) ghost_scared_white_xpm, XPM_8_8_8_8, &img_scared_white);

    xpm_load((xpm_map_t) ghost_eyes_right_xpm, XPM_8_8_8_8, &img_eyes[0]);
    xpm_load((xpm_map_t) ghost_eyes_left_xpm,  XPM_8_8_8_8, &img_eyes[1]);
    xpm_load((xpm_map_t) ghost_eyes_up_xpm,    XPM_8_8_8_8, &img_eyes[2]);
    xpm_load((xpm_map_t) ghost_eyes_down_xpm,  XPM_8_8_8_8, &img_eyes[3]);

    xpm_load((xpm_map_t) pellet_small_xpm,  XPM_8_8_8_8, &img_pellet_small);
    xpm_load((xpm_map_t) pellet_large_xpm,  XPM_8_8_8_8, &img_pellet_large);

    /* fruit sprites, in FruitId order (cherry, strawberry, apple, melon, galaxian) */
    const xpm_map_t fruit_xpms[FRUIT_COUNT] = {
        (xpm_map_t) fruit_cherry_xpm,
        (xpm_map_t) fruit_strawberry_xpm,
        (xpm_map_t) fruit_apple_xpm,
        (xpm_map_t) fruit_melon_xpm,
        (xpm_map_t) fruit_galaxian_xpm,
    };
    for (int i = 0; i < FRUIT_COUNT; i++)
        xpm_load(fruit_xpms[i], XPM_8_8_8_8, &img_fruit[i]);

    for (int i = 0; i < 26; i++)
        xpm_load((xpm_map_t) font_alpha_xpms[i], XPM_8_8_8_8, &font_alpha[i]);
    xpm_load((xpm_map_t) letter_hyphen_xpm, XPM_8_8_8_8, &font_hyphen);

    for (int i = 0; i < 10; i++)
        xpm_load((xpm_map_t) font_digit_xpms[i], XPM_8_8_8_8, &digit_imgs[i]);
}

xpm_image_t *current_pac_img(void) {
    bool inv = effect_on(EFF_INVIS);
    Direction dir = (model.pacman.dir != DIR_NONE) ? model.pacman.dir : model.pacman.last_dir;
    if (anim_blink(model.animation_tick, 8))
        return inv ? &img_invis_closed : &img_closed;
    switch (dir) {
        case DIR_LEFT:  return inv ? &img_invis_left  : &img_left;
        case DIR_UP:    return inv ? &img_invis_up    : &img_up;
        case DIR_DOWN:  return inv ? &img_invis_down  : &img_down;
        default:        return inv ? &img_invis_right : &img_right;
    }
}

/* White crosshair at the current mouse position. */
void draw_cursor(void) {
    vg_draw_rectangle(model.ui.mouse_x - 1, model.ui.mouse_y - 4, 3, 9, 0xFFFFFF);
    vg_draw_rectangle(model.ui.mouse_x - 4, model.ui.mouse_y - 1, 9, 3, 0xFFFFFF);
}

void draw_number(int num, uint16_t x, uint16_t y) {
    char buf[16];
    sprintf(buf, "%d", num);
    for (int i = 0; buf[i] != '\0'; i++)
        draw_xpm(digit_imgs[buf[i] - '0'], x + (uint16_t)(i * 10), y);
}

void draw_string(const char *s, uint16_t x, uint16_t y) {
    for (int i = 0; s[i] != '\0'; i++) {
        char c = s[i];
        uint16_t ox = x + (uint16_t)(i * 9);
        if      (c >= 'A' && c <= 'Z') draw_xpm(font_alpha[c - 'A'], ox, y);
        else if (c >= '0' && c <= '9') draw_xpm(digit_imgs[c - '0'], ox, y);
        else if (c == '-')             draw_xpm(font_hyphen, ox, y);
    }
}

void draw_string_scaled(const char *s, uint16_t x, uint16_t y, int scale) {
    int step = 9 * scale;
    for (int i = 0; s[i] != '\0'; i++) {
        char c = s[i];
        uint16_t ox = x + (uint16_t)(i * step);
        if      (c >= 'A' && c <= 'Z') draw_xpm_scaled(font_alpha[c - 'A'], ox, y, scale);
        else if (c >= '0' && c <= '9') draw_xpm_scaled(digit_imgs[c - '0'], ox, y, scale);
        else if (c == '-')             draw_xpm_scaled(font_hyphen, ox, y, scale);
    }
}

void draw_button(uint16_t x, uint16_t y, uint16_t w, uint16_t h,
                 const char *label, uint32_t bg, bool selected) {
    if (selected)
        vg_draw_rectangle(x - 4, y - 4, w + 8, h + 8, 0xFFFFFF);
    vg_draw_rectangle(x, y, w, h, bg);

    int len = 0;
    while (label[len]) len++;
    draw_string(label, (uint16_t)(x + (w - len * 9) / 2), (uint16_t)(y + (h - 8) / 2));
}

void draw_input_row(const char *label, int label_len, InputScheme selected,
                    InputScheme other, uint16_t y, bool focused) {
    static const char *names[] = { "WASD", "ARROWS", "MOUSE" };

    if (focused)
        vg_draw_rectangle(GRID_LEFT - 14, y - 2, 6, GRID_BTN_H + 4, 0xFFCC00);

    draw_string(label,
                GRID_LEFT + (GRID_LABEL_W - label_len * 9) / 2,
                y + (GRID_BTN_H - 8) / 2);

    for (int s = 0; s < INPUT_SCHEME_COUNT; s++) {
        uint16_t bx = (uint16_t)(GRID_BTNS_X + s * (GRID_BTN_W + GRID_BTN_GAP));
        bool is_sel = ((int)selected == s);
        uint32_t color = is_sel ? 0x00AA00 : 0x1A1A1A;
        draw_button(bx, y, GRID_BTN_W, GRID_BTN_H, names[s], color, is_sel);
    }
}

/**
 * @brief Map a direction to the sprite-array index (right, left, up, down).
 * @param dir The facing direction.
 * @return Index 0-3; defaults to 0 (right) for DIR_NONE.
 */
static int dir_to_index(Direction dir) {
    switch (dir) {
        case DIR_RIGHT: return 0;
        case DIR_LEFT:  return 1;
        case DIR_UP:    return 2;
        case DIR_DOWN:  return 3;
        default:        return 0;
    }
}

xpm_image_t *get_ghost_sprite(xpm_image_t *sprites, const Entity *ghost) {
    if (ghost->eaten)
        return &img_eyes[dir_to_index(ghost->dir)];
    if (effect_on(EFF_SCARED)) {
        if (effect_timer(EFF_SCARED) >= SCARED_FLASH_START && anim_blink(effect_timer(EFF_SCARED), 10))
            return &img_scared_white;
        return &img_scared_blue;
    }
    return &sprites[dir_to_index(ghost->dir)];
}

void view_draw_game(void) {
    switch (model.ui.state) {
        case STATE_PLAYING:  render_playing();  break;
        case STATE_MENU:     render_menu();     break;
        case STATE_PAUSED:   render_pause();    break;
        case STATE_SETTINGS: render_settings(); break;
        case STATE_WIN:      render_win();      break;
        case STATE_LOSE:     render_lose();     break;
        case STATE_MP_SETUP: render_mp_setup(); break;
        case STATE_WAIT_REMATCH: render_wait_rematch(); break;
        case STATE_LEADERBOARD: render_leaderboard(); break;
    }
    vg_flip();
}
