#include "view.h"
#include "viewInternal.h"
#include "sprites/pacman.h"
#include "sprites/wall_tiles.h"
#include "sprites/ghosts.h"
#include "sprites/items.h"
#include "sprites/font.h"
#include <stdio.h>

xpm_image_t img_right, img_left, img_up, img_down, img_closed;
xpm_image_t img_wall[16];
xpm_image_t img_blinky[4], img_pinky[4], img_inky[4], img_clyde[4];
xpm_image_t img_scared_blue, img_scared_white;
xpm_image_t img_pellet_small, img_pellet_large;
xpm_image_t img_cherry;
xpm_image_t img_strawberry;
xpm_image_t img_apple;
xpm_image_t img_melon;
xpm_image_t digit_imgs[10];
xpm_image_t font_alpha[26];
xpm_image_t font_hyphen;

void view_init(void) {
    xpm_load((xpm_map_t) pacman_right_xpm, XPM_8_8_8_8, &img_right);
    xpm_load((xpm_map_t) pacman_left_xpm,  XPM_8_8_8_8, &img_left);
    xpm_load((xpm_map_t) pacman_up_xpm,    XPM_8_8_8_8, &img_up);
    xpm_load((xpm_map_t) pacman_down_xpm,  XPM_8_8_8_8, &img_down);
    xpm_load((xpm_map_t) pacman_closed_xpm,XPM_8_8_8_8, &img_closed);
    for (int i = 0; i < 16; i++)
        xpm_load((xpm_map_t) wall_tile_xpms[i], XPM_8_8_8_8, &img_wall[i]);

    xpm_load((xpm_map_t) ghost_red_right_xpm,  XPM_8_8_8_8, &img_blinky[0]);
    xpm_load((xpm_map_t) ghost_red_left_xpm,   XPM_8_8_8_8, &img_blinky[1]);
    xpm_load((xpm_map_t) ghost_red_up_xpm,     XPM_8_8_8_8, &img_blinky[2]);
    xpm_load((xpm_map_t) ghost_red_down_xpm,   XPM_8_8_8_8, &img_blinky[3]);

    xpm_load((xpm_map_t) ghost_pink_right_xpm, XPM_8_8_8_8, &img_pinky[0]);
    xpm_load((xpm_map_t) ghost_pink_left_xpm,  XPM_8_8_8_8, &img_pinky[1]);
    xpm_load((xpm_map_t) ghost_pink_up_xpm,    XPM_8_8_8_8, &img_pinky[2]);
    xpm_load((xpm_map_t) ghost_pink_down_xpm,  XPM_8_8_8_8, &img_pinky[3]);

    xpm_load((xpm_map_t) ghost_cyan_right_xpm, XPM_8_8_8_8, &img_inky[0]);
    xpm_load((xpm_map_t) ghost_cyan_left_xpm,  XPM_8_8_8_8, &img_inky[1]);
    xpm_load((xpm_map_t) ghost_cyan_up_xpm,    XPM_8_8_8_8, &img_inky[2]);
    xpm_load((xpm_map_t) ghost_cyan_down_xpm,  XPM_8_8_8_8, &img_inky[3]);

    xpm_load((xpm_map_t) ghost_orange_right_xpm, XPM_8_8_8_8, &img_clyde[0]);
    xpm_load((xpm_map_t) ghost_orange_left_xpm,  XPM_8_8_8_8, &img_clyde[1]);
    xpm_load((xpm_map_t) ghost_orange_up_xpm,    XPM_8_8_8_8, &img_clyde[2]);
    xpm_load((xpm_map_t) ghost_orange_down_xpm,  XPM_8_8_8_8, &img_clyde[3]);

    xpm_load((xpm_map_t) ghost_scared_blue_xpm,  XPM_8_8_8_8, &img_scared_blue);
    xpm_load((xpm_map_t) ghost_scared_white_xpm, XPM_8_8_8_8, &img_scared_white);

    xpm_load((xpm_map_t) pellet_small_xpm,  XPM_8_8_8_8, &img_pellet_small);
    xpm_load((xpm_map_t) pellet_large_xpm,  XPM_8_8_8_8, &img_pellet_large);
    xpm_load((xpm_map_t) fruit_cherry_xpm,  XPM_8_8_8_8, &img_cherry);
    xpm_load((xpm_map_t) fruit_strawberry_xpm, XPM_8_8_8_8, &img_strawberry);
    xpm_load((xpm_map_t) fruit_apple_xpm, XPM_8_8_8_8, &img_apple);
    xpm_load((xpm_map_t) fruit_melon_xpm, XPM_8_8_8_8, &img_melon);

    for (int i = 0; i < 26; i++)
        xpm_load((xpm_map_t) font_alpha_xpms[i], XPM_8_8_8_8, &font_alpha[i]);
    xpm_load((xpm_map_t) letter_hyphen_xpm, XPM_8_8_8_8, &font_hyphen);

    for (int i = 0; i < 10; i++)
        xpm_load((xpm_map_t) font_digit_xpms[i], XPM_8_8_8_8, &digit_imgs[i]);
}

xpm_image_t *current_pac_img(void) {
    Direction dir = (model.pacman.dir != DIR_NONE) ? model.pacman.dir : model.pacman.last_dir;
    if ((model.animation_tick / 8) % 2 == 0)
        return &img_closed;
    switch (dir) {
        case DIR_LEFT:  return &img_left;
        case DIR_UP:    return &img_up;
        case DIR_DOWN:  return &img_down;
        default:        return &img_right;
    }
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
    if (model.ghosts_scared) {
        if (model.scared_timer >= 180 && (model.scared_timer / 10) % 2 == 0)
            return &img_scared_white;
        return &img_scared_blue;
    }
    return &sprites[dir_to_index(ghost->dir)];
}

void view_draw_game(void) {
    switch (model.state) {
        case STATE_PLAYING:  render_playing();  break;
        case STATE_MENU:     render_menu();     break;
        case STATE_PAUSED:   render_pause();    break;
        case STATE_SETTINGS: render_settings(); break;
        case STATE_WIN:      render_win();      break;
        case STATE_LOSE:     render_lose();     break;
    }
    vg_flip();
}
