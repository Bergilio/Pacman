#include <lcom/lcf.h>
#include "game.h"
#include "graphics/graphics.h"
#include "sprites/pacman.h"

#define SCREEN_W  1024
#define SCREEN_H  768
#define PAC_SIZE  16

#define W_MAKE    0x11
#define A_MAKE    0x1E
#define S_MAKE    0x1F
#define D_MAKE    0x20
#define ESC_MAKE  0x01

GameState current_state = STATE_PLAYING;
bool exit_game = false;

static int16_t pac_x;
static int16_t pac_y;
static Direction dir;

static xpm_image_t img_right;
static xpm_image_t img_left;
static xpm_image_t img_up;
static xpm_image_t img_down;

/* ── init ───────────────────────────────────────────────────────── */

void game_init(void) {
    pac_x = SCREEN_W / 2 - PAC_SIZE / 2;
    pac_y = SCREEN_H / 2 - PAC_SIZE / 2;
    dir   = DIR_NONE;

    xpm_load((xpm_map_t) pacman_right_xpm, XPM_8_8_8_8, &img_right);
    xpm_load((xpm_map_t) pacman_left_xpm,  XPM_8_8_8_8, &img_left);
    xpm_load((xpm_map_t) pacman_up_xpm,    XPM_8_8_8_8, &img_up);
    xpm_load((xpm_map_t) pacman_down_xpm,  XPM_8_8_8_8, &img_down);
}

/* ── input ──────────────────────────────────────────────────────── */

void game_handle_input(uint8_t sc) {
    switch (current_state) {
        case STATE_PLAYING:
            switch (sc) {
                case W_MAKE:   dir = DIR_UP;    break;
                case A_MAKE:   dir = DIR_LEFT;  break;
                case S_MAKE:   dir = DIR_DOWN;  break;
                case D_MAKE:   dir = DIR_RIGHT; break;
                case ESC_MAKE: exit_game = true; break;
                default: break;
            }
            break;
        case STATE_MENU:    /* TODO */ break;
        case STATE_WIN:     /* TODO */ break;
        case STATE_LOSE:    /* TODO */ break;
    }
}

/* ── update ─────────────────────────────────────────────────────── */

void game_update(void) {
    switch (current_state) {
        case STATE_PLAYING:
            switch (dir) {
                case DIR_UP:    pac_y--; break;
                case DIR_DOWN:  pac_y++; break;
                case DIR_LEFT:  pac_x--; break;
                case DIR_RIGHT: pac_x++; break;
                default: break;
            }
            if (pac_x < 0)                   pac_x = 0;
            if (pac_y < 0)                   pac_y = 0;
            if (pac_x > SCREEN_W - PAC_SIZE) pac_x = SCREEN_W - PAC_SIZE;
            if (pac_y > SCREEN_H - PAC_SIZE) pac_y = SCREEN_H - PAC_SIZE;
            break;
        case STATE_MENU:    /* TODO */ break;
        case STATE_WIN:     /* TODO */ break;
        case STATE_LOSE:    /* TODO */ break;
    }
}

/* ── render ─────────────────────────────────────────────────────── */

static xpm_image_t *current_pac_img(void) {
    switch (dir) {
        case DIR_LEFT:  return &img_left;
        case DIR_UP:    return &img_up;
        case DIR_DOWN:  return &img_down;
        default:        return &img_right;
    }
}

void game_render(void) {
    switch (current_state) {
        case STATE_PLAYING:
            vg_clear();
            draw_xpm(*current_pac_img(), pac_x, pac_y);
            break;
        case STATE_MENU:
            vg_clear();
            vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000033);
            break;
        case STATE_WIN:
            vg_clear();
            vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x003300);
            break;
        case STATE_LOSE:
            vg_clear();
            vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x330000);
            break;
    }
    vg_flip();
}
