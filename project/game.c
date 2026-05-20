#include <lcom/lcf.h>
#include "game.h"
#include "graphics/graphics.h"
#include "sprites/pacman.h"
#include "sprites/map.h"
#include "sprites/ghosts.h"
#include "sprites/items.h"

#define SCREEN_W  800
#define SCREEN_H  600
#define PAC_SIZE  16

#define W_MAKE    0x11
#define A_MAKE    0x1E
#define S_MAKE    0x1F
#define D_MAKE    0x20
#define ESC_MAKE  0x01

GameState current_state = STATE_PLAYING;
bool exit_game = false;

static char game_map[36][29];

static int16_t pac_x;
static int16_t pac_y;
static Direction dir;

static int16_t blinky_x, blinky_y;
static int16_t pinky_x, pinky_y;
static int16_t inky_x, inky_y;
static int16_t clyde_x, clyde_y;

static xpm_image_t img_right;
static xpm_image_t img_left;
static xpm_image_t img_up;
static xpm_image_t img_down;
static xpm_image_t img_closed;

static uint32_t animation_tick = 0;

static xpm_image_t img_map;
static xpm_image_t img_blinky_left;
static xpm_image_t img_pinky_up;
static xpm_image_t img_inky_up;
static xpm_image_t img_clyde_up;

static xpm_image_t img_pellet_small;
static xpm_image_t img_pellet_large;

/* ── init ───────────────────────────────────────────────────────── */

void game_init(void) {
    // Center Pac-Man on the bottom corridor (row 25, col 13.5)
    pac_x = 176 + 13 * 16 + 8; // 392
    pac_y = 12 + 25 * 16;      // 412
    dir   = DIR_NONE;

    // Ghost default starting positions
    blinky_x = 176 + 13 * 16 + 8; // 392 (above ghost house, open corridor)
    blinky_y = 12 + 13 * 16;      // 220
    
    pinky_x = 176 + 13 * 16 + 8;  // 392 (inside ghost house)
    pinky_y = 12 + 16 * 16;       // 268
    
    inky_x = 176 + 11 * 16 + 8;   // 360 (inside ghost house, left)
    inky_y = 12 + 16 * 16;        // 268
    
    clyde_x = 176 + 15 * 16 + 8;  // 424 (inside ghost house, right)
    clyde_y = 12 + 16 * 16;       // 268

    // Copy initial map layout
    memcpy(game_map, initial_map, sizeof(initial_map));

    xpm_load((xpm_map_t) pacman_right_xpm, XPM_8_8_8_8, &img_right);
    xpm_load((xpm_map_t) pacman_left_xpm,  XPM_8_8_8_8, &img_left);
    xpm_load((xpm_map_t) pacman_up_xpm,    XPM_8_8_8_8, &img_up);
    xpm_load((xpm_map_t) pacman_down_xpm,  XPM_8_8_8_8, &img_down);
    xpm_load((xpm_map_t) pacman_closed_xpm, XPM_8_8_8_8, &img_closed);
    xpm_load((xpm_map_t) map_xpm,          XPM_8_8_8_8, &img_map);
    
    xpm_load((xpm_map_t) ghost_red_left_xpm, XPM_8_8_8_8, &img_blinky_left);
    xpm_load((xpm_map_t) ghost_pink_up_xpm,  XPM_8_8_8_8, &img_pinky_up);
    xpm_load((xpm_map_t) ghost_cyan_up_xpm,  XPM_8_8_8_8, &img_inky_up);
    xpm_load((xpm_map_t) ghost_orange_up_xpm, XPM_8_8_8_8, &img_clyde_up);

    xpm_load((xpm_map_t) pellet_small_xpm, XPM_8_8_8_8, &img_pellet_small);
    xpm_load((xpm_map_t) pellet_large_xpm, XPM_8_8_8_8, &img_pellet_large);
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

/* ── collision ─────────────────────────────────────────────────── */

// Returns true if pixel position (px, py) falls inside a wall or gate tile
static bool is_wall(int16_t px, int16_t py) {
    // Map is drawn at pixel (176, 12). Each tile is 16x16.
    int col = (px - 176) / 16;
    int row = (py - 12)  / 16;
    if (col < 0 || col >= 28 || row < 0 || row >= 36) return true; // out of bounds = wall
    char cell = initial_map[row][col];
    return (cell == '#' || cell == '=');
}

// Returns true if Pac-Man's bounding box at (nx, ny) overlaps any wall tile
// We test all 4 corners, shrunk by 1px inward to allow tight corridor movement
static bool collides_with_wall(int16_t nx, int16_t ny) {
    int16_t margin = 1;
    return is_wall(nx + margin,              ny + margin)              ||
           is_wall(nx + PAC_SIZE - 1 - margin, ny + margin)              ||
           is_wall(nx + margin,              ny + PAC_SIZE - 1 - margin) ||
           is_wall(nx + PAC_SIZE - 1 - margin, ny + PAC_SIZE - 1 - margin);
}

/* ── update ─────────────────────────────────────────────────────── */

void game_update(void) {
    int16_t next_x, next_y;
    int pac_col, pac_row;
    switch (current_state) {
        case STATE_PLAYING:
            // Compute next position
            next_x = pac_x;
            next_y = pac_y;
            switch (dir) {
                case DIR_UP:    next_y--; break;
                case DIR_DOWN:  next_y++; break;
                case DIR_LEFT:  next_x--; break;
                case DIR_RIGHT: next_x++; break;
                default: break;
            }
            // Only move if next position does not collide with a wall
            if (!collides_with_wall(next_x, next_y)) {
                pac_x = next_x;
                pac_y = next_y;
            }
            if (dir != DIR_NONE) {
                animation_tick++;
            }
            if (pac_x < 0)                   pac_x = 0;
            if (pac_y < 0)                   pac_y = 0;
            if (pac_x > SCREEN_W - PAC_SIZE) pac_x = SCREEN_W - PAC_SIZE;
            if (pac_y > SCREEN_H - PAC_SIZE) pac_y = SCREEN_H - PAC_SIZE;

            // Check if Pac-Man eats a pellet
            pac_col = (pac_x - 176 + 8) / 16;
            pac_row = (pac_y - 12 + 8) / 16;
            if (pac_col >= 0 && pac_col < 28 && pac_row >= 0 && pac_row < 36) {
                if (game_map[pac_row][pac_col] == '.' || game_map[pac_row][pac_col] == 'o') {
                    game_map[pac_row][pac_col] = ' ';
                }
            }
            break;
        case STATE_MENU:    /* TODO */ break;
        case STATE_WIN:     /* TODO */ break;
        case STATE_LOSE:    /* TODO */ break;
    }
}

/* ── render ─────────────────────────────────────────────────────── */

static xpm_image_t *current_pac_img(void) {
    if (dir == DIR_NONE) {
        return &img_right; // Default open mouth right when idle
    }
    // Alternate open and closed mouth every 8 frames
    if ((animation_tick / 8) % 2 == 0) {
        return &img_closed;
    }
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
            draw_xpm(img_map, 176, 12);

            // Draw pellets
            for (int r = 0; r < 36; r++) {
                for (int c = 0; c < 28; c++) {
                    char cell = game_map[r][c];
                    if (cell == '.') {
                        draw_xpm(img_pellet_small, 176 + c * 16, 12 + r * 16);
                    } else if (cell == 'o') {
                        // Flashing energizer (visible 50% of the time, toggles every 15 ticks)
                        if ((animation_tick / 15) % 2 == 0) {
                            draw_xpm(img_pellet_large, 176 + c * 16, 12 + r * 16);
                        }
                    }
                }
            }

            draw_xpm(*current_pac_img(), pac_x, pac_y);
            draw_xpm(img_blinky_left, blinky_x, blinky_y);
            draw_xpm(img_pinky_up, pinky_x, pinky_y);
            draw_xpm(img_inky_up, inky_x, inky_y);
            draw_xpm(img_clyde_up, clyde_x, clyde_y);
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
