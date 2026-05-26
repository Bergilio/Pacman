#include "view.h"
#include "model/model.h"
#include "graphics/graphics.h"
#include "sprites/pacman.h"
#include "sprites/map.h"
#include "sprites/ghosts.h"
#include "sprites/items.h"
#include "sprites/font.h"
#include "menu.h"
extern int pause_selected;

static xpm_image_t img_right;
static xpm_image_t img_left;
static xpm_image_t img_up;
static xpm_image_t img_down;
static xpm_image_t img_closed;

static xpm_image_t img_map;
static xpm_image_t img_blinky[4];
static xpm_image_t img_pinky[4];
static xpm_image_t img_inky[4];
static xpm_image_t img_clyde[4];
static xpm_image_t img_scared_blue;
static xpm_image_t img_scared_white;

static xpm_image_t img_pellet_small;
static xpm_image_t img_pellet_large;
static xpm_image_t digit_imgs[10];
static xpm_image_t letter_score[5];
static xpm_image_t letter_lives[5];

void view_init(void) {
    xpm_load((xpm_map_t) pacman_right_xpm, XPM_8_8_8_8, &img_right);
    xpm_load((xpm_map_t) pacman_left_xpm, XPM_8_8_8_8, &img_left);
    xpm_load((xpm_map_t) pacman_up_xpm, XPM_8_8_8_8, &img_up);
    xpm_load((xpm_map_t) pacman_down_xpm, XPM_8_8_8_8, &img_down);
    xpm_load((xpm_map_t) pacman_closed_xpm, XPM_8_8_8_8, &img_closed);
    xpm_load((xpm_map_t) map_xpm, XPM_8_8_8_8, &img_map);
    
    xpm_load((xpm_map_t) ghost_red_right_xpm, XPM_8_8_8_8, &img_blinky[0]);
    xpm_load((xpm_map_t) ghost_red_left_xpm, XPM_8_8_8_8, &img_blinky[1]);
    xpm_load((xpm_map_t) ghost_red_up_xpm, XPM_8_8_8_8, &img_blinky[2]);
    xpm_load((xpm_map_t) ghost_red_down_xpm, XPM_8_8_8_8, &img_blinky[3]);

    xpm_load((xpm_map_t) ghost_pink_right_xpm, XPM_8_8_8_8, &img_pinky[0]);
    xpm_load((xpm_map_t) ghost_pink_left_xpm, XPM_8_8_8_8, &img_pinky[1]);
    xpm_load((xpm_map_t) ghost_pink_up_xpm, XPM_8_8_8_8, &img_pinky[2]);
    xpm_load((xpm_map_t) ghost_pink_down_xpm, XPM_8_8_8_8, &img_pinky[3]);

    xpm_load((xpm_map_t) ghost_cyan_right_xpm, XPM_8_8_8_8, &img_inky[0]);
    xpm_load((xpm_map_t) ghost_cyan_left_xpm, XPM_8_8_8_8, &img_inky[1]);
    xpm_load((xpm_map_t) ghost_cyan_up_xpm, XPM_8_8_8_8, &img_inky[2]);
    xpm_load((xpm_map_t) ghost_cyan_down_xpm, XPM_8_8_8_8, &img_inky[3]);

    xpm_load((xpm_map_t) ghost_orange_right_xpm, XPM_8_8_8_8, &img_clyde[0]);
    xpm_load((xpm_map_t) ghost_orange_left_xpm, XPM_8_8_8_8, &img_clyde[1]);
    xpm_load((xpm_map_t) ghost_orange_up_xpm, XPM_8_8_8_8, &img_clyde[2]);
    xpm_load((xpm_map_t) ghost_orange_down_xpm, XPM_8_8_8_8, &img_clyde[3]);

    xpm_load((xpm_map_t) ghost_scared_blue_xpm, XPM_8_8_8_8, &img_scared_blue);
    xpm_load((xpm_map_t) ghost_scared_white_xpm, XPM_8_8_8_8, &img_scared_white);

    xpm_load((xpm_map_t) pellet_small_xpm, XPM_8_8_8_8, &img_pellet_small);
    xpm_load((xpm_map_t) pellet_large_xpm, XPM_8_8_8_8, &img_pellet_large);

    xpm_load((xpm_map_t) letter_S_xpm, XPM_8_8_8_8, &letter_score[0]);
    xpm_load((xpm_map_t) letter_C_xpm, XPM_8_8_8_8, &letter_score[1]);
    xpm_load((xpm_map_t) letter_O_xpm, XPM_8_8_8_8, &letter_score[2]);
    xpm_load((xpm_map_t) letter_R_xpm, XPM_8_8_8_8, &letter_score[3]);
    xpm_load((xpm_map_t) letter_E_xpm, XPM_8_8_8_8, &letter_score[4]);

    xpm_load((xpm_map_t) letter_L_xpm, XPM_8_8_8_8, &letter_lives[0]);
    xpm_load((xpm_map_t) letter_I_xpm, XPM_8_8_8_8, &letter_lives[1]);
    xpm_load((xpm_map_t) letter_V_xpm, XPM_8_8_8_8, &letter_lives[2]);
    xpm_load((xpm_map_t) letter_E_xpm, XPM_8_8_8_8, &letter_lives[3]);
    xpm_load((xpm_map_t) letter_S_xpm, XPM_8_8_8_8, &letter_lives[4]);

    const char *digits_xpm[10] = {
    (const char *) digit_0_xpm, (const char *) digit_1_xpm,
        (const char *) digit_2_xpm, (const char *) digit_3_xpm,
        (const char *) digit_4_xpm, (const char *) digit_5_xpm,
        (const char *) digit_6_xpm, (const char *) digit_7_xpm,
        (const char *) digit_8_xpm, (const char *) digit_9_xpm
    };
    for (int i = 0; i < 10; i++)
        xpm_load((xpm_map_t) digits_xpm[i], XPM_8_8_8_8, &digit_imgs[i]);
}

static xpm_image_t *current_pac_img(void) {
    Direction dir = (model.pacman.dir != DIR_NONE) ? model.pacman.dir : model.pacman.last_dir;

    // Alternate open and closed mouth every 8 frames
    if ((model.animation_tick / 8) % 2 == 0) {
        return &img_closed;
    }
    switch (dir) {
        case DIR_LEFT:  return &img_left;
        case DIR_UP:    return &img_up;
        case DIR_DOWN:  return &img_down;
        default:        return &img_right;
    }
}

static void draw_number(int num, uint16_t x, uint16_t y) {
    char buf[16];
    sprintf(buf, "%d", num);
    for (int i = 0; buf[i] != '\0'; i++)
        draw_xpm(digit_imgs[buf[i] - '0'], x + i * 10, y);
}

static void draw_label(xpm_image_t *letters, int count, uint16_t x, uint16_t y) {
    for (int i = 0; i < count; i++)
        draw_xpm(letters[i], x + i * 10, y);
}

static int dir_to_index(Direction dir) {
    switch (dir) {
        case DIR_RIGHT: return 0;
        case DIR_LEFT: return 1;
        case DIR_UP: return 2;
        case DIR_DOWN: return 3;
        default: return 0;
    }
}

static xpm_image_t *ghost_img(xpm_image_t *sprites, const Entity *ghost) {
    return &sprites[dir_to_index(ghost->dir)];
}

static xpm_image_t *get_ghost_sprite(xpm_image_t *sprites, const Entity *ghost) {
    if (model.ghosts_scared) {
        if (model.scared_timer >= 180 && (model.animation_tick / 10) % 2 == 0)
            return &img_scared_white;
        return &img_scared_blue;
    }
    return ghost_img(sprites, ghost);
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
            draw_xpm(*get_ghost_sprite(img_blinky, &model.blinky), model.blinky.x, model.blinky.y);
            draw_xpm(*get_ghost_sprite(img_pinky, &model.pinky), model.pinky.x, model.pinky.y);
            draw_xpm(*get_ghost_sprite(img_inky, &model.inky), model.inky.x, model.inky.y);
            draw_xpm(*get_ghost_sprite(img_clyde, &model.clyde), model.clyde.x, model.clyde.y);
            //Draw labels and numbers
            draw_label(letter_score, 5, 10, 10);
            draw_number(model.score, 65, 10);
            draw_label(letter_lives, 5, 10, 25);
            draw_number(model.lives, 65, 25);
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

        case STATE_PAUSED:
            vg_clear():
            draw_xpm(img_map, MAP_X_OFFSET, MAP_Y_OFFSET);
            for (r = 0; r < 36; r++) {
                for (c = 0; c < 28; c++) {
                    cell = model.map[r][c];
                    if (cell == '.')
                        draw_xpm(img_pellet_small, col_to_pixel(c), row_to_pixel(r));
                    else if (cell == 'o')
                        draw_xpm(img_pellet_large, col_to_pixel(c), row_to_pixel(r));
                }
            }
            draw_xpm(*current_pac_img(), model.pacman.x, model.pacman.y);
            draw_xpm(*get_ghost_sprite(img_blinky, &model.blinky), model.blinky.x, model.blinky.y);
            draw_xpm(*get_ghost_sprite(img_pinky, &model.pinky), model.pinky.x, model.pinky.y);
            draw_xpm(*get_ghost_sprite(img_inky, &model.inky), model.inky.x, model.inky.y);
            draw_xpm(*get_ghost_sprite(img_clyde, &model.clyde), model.clyde.x, model.clyde.y);
            menu_draw_pause(pause_selected);
            break;      
    }
    vg_flip();
}
