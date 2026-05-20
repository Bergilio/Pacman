#include "view.h"
#include "model/model.h"
#include "graphics/graphics.h"
#include "sprites/pacman.h"
#include "sprites/map.h"
#include "sprites/ghosts.h"
#include "sprites/items.h"

static xpm_image_t img_right;
static xpm_image_t img_left;
static xpm_image_t img_up;
static xpm_image_t img_down;
static xpm_image_t img_closed;

static xpm_image_t img_map;
static xpm_image_t img_blinky_left;
static xpm_image_t img_pinky_up;
static xpm_image_t img_inky_up;
static xpm_image_t img_clyde_up;

static xpm_image_t img_pellet_small;
static xpm_image_t img_pellet_large;

void view_init(void) {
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

static xpm_image_t *current_pac_img(void) {
    if (model.pacman.dir == DIR_NONE) {
        return &img_right; // Default open mouth right when idle
    }
    // Alternate open and closed mouth every 8 frames
    if ((model.animation_tick / 8) % 2 == 0) {
        return &img_closed;
    }
    switch (model.pacman.dir) {
        case DIR_LEFT:  return &img_left;
        case DIR_UP:    return &img_up;
        case DIR_DOWN:  return &img_down;
        default:        return &img_right;
    }
}

void view_draw_game(void) {
    int r, c;
    char cell;

    switch (model.state) {
        case STATE_PLAYING:
            vg_clear();
            draw_xpm(img_map, MAP_X_OFFSET, MAP_Y_OFFSET);

            // Draw pellets from model state
            for (r = 0; r < 36; r++) {
                for (c = 0; c < 28; c++) {
                    cell = model.map[r][c];
                    if (cell == '.') {
                        draw_xpm(img_pellet_small, col_to_pixel(c), row_to_pixel(r));
                    } else if (cell == 'o') {
                        // Flashing energizer (visible 50% of the time, toggles every 15 ticks)
                        if ((model.animation_tick / 15) % 2 == 0) {
                            draw_xpm(img_pellet_large, col_to_pixel(c), row_to_pixel(r));
                        }
                    }
                }
            }

            // Draw Pac-Man and Ghosts
            draw_xpm(*current_pac_img(), model.pacman.x, model.pacman.y);
            draw_xpm(img_blinky_left, model.blinky.x, model.blinky.y);
            draw_xpm(img_pinky_up, model.pinky.x, model.pinky.y);
            draw_xpm(img_inky_up, model.inky.x, model.inky.y);
            draw_xpm(img_clyde_up, model.clyde.x, model.clyde.y);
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
