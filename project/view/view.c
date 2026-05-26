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
static xpm_image_t font_alpha[26];
static xpm_image_t font_hyphen;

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

    for (int i = 0; i < 26; i++)
        xpm_load((xpm_map_t) font_alpha_xpms[i], XPM_8_8_8_8, &font_alpha[i]);
    xpm_load((xpm_map_t) letter_hyphen_xpm, XPM_8_8_8_8, &font_hyphen);

    for (int i = 0; i < 10; i++)
        xpm_load((xpm_map_t) font_digit_xpms[i], XPM_8_8_8_8, &digit_imgs[i]);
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

static void draw_string(const char *s, uint16_t x, uint16_t y) {
    for (int i = 0; s[i] != '\0'; i++) {
        char c = s[i];
        uint16_t ox = x + (uint16_t)(i * 9);
        if (c >= 'A' && c <= 'Z')
            draw_xpm(font_alpha[c - 'A'], ox, y);
        else if (c >= '0' && c <= '9')
            draw_xpm(digit_imgs[c - '0'], ox, y);
        else if (c == '-')
            draw_xpm(font_hyphen, ox, y);
    }
}

static void draw_string_scaled(const char *s, uint16_t x, uint16_t y, int scale) {
    int step = 9 * scale;
    for (int i = 0; s[i] != '\0'; i++) {
        char c = s[i];
        uint16_t ox = x + (uint16_t)(i * step);
        if (c >= 'A' && c <= 'Z')
            draw_xpm_scaled(font_alpha[c - 'A'], ox, y, scale);
        else if (c >= '0' && c <= '9')
            draw_xpm_scaled(digit_imgs[c - '0'], ox, y, scale);
        else if (c == '-')
            draw_xpm_scaled(font_hyphen, ox, y, scale);
    }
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
            draw_string("SCORE", 10, 10);
            draw_number(model.score, 58, 10);
            draw_string("LIVES", 10, 25);
            draw_number(model.lives, 58, 25);
            break;

        case STATE_MENU: {
            static const char *menu_labels[MENU_OPTION_COUNT] = {
                "SINGLEPLAYER", "MULTIPLAYER", "SETTINGS", "EXIT"
            };
            static const uint32_t OPT_COLOR[MENU_OPTION_COUNT]     = { 0x005500, 0x000055, 0x555500, 0x550000 };
            static const uint32_t OPT_COLOR_SEL[MENU_OPTION_COUNT] = { 0x00AA00, 0x0000AA, 0xAAAA00, 0xAA0000 };

            vg_clear();
            vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000011);

            /* título PAC-MAN centrado — 7 chars * 27px (scale 3) = 189px */
            draw_string_scaled("PAC-MAN", (SCREEN_W - 7 * 27) / 2, 70, 3);
            vg_draw_rectangle((SCREEN_W - 220) / 2, 70 + 24 + 6, 220, 3, 0xFFCC00);

            /* opções */
            for (int i = 0; i < MENU_OPTION_COUNT; i++) {
                int oy = MENU_OPT_Y0 + i * MENU_OPT_GAP;
                int len = 0;
                while (menu_labels[i][len]) len++;
                uint16_t tx = (uint16_t)(MENU_OPT_X + (MENU_OPT_W - len * 9) / 2);
                uint16_t ty = (uint16_t)(oy + (MENU_OPT_H - 8) / 2);

                if (i == (int) model.menu_selected) {
                    vg_draw_rectangle(MENU_OPT_X - 4, oy - 4, MENU_OPT_W + 8, MENU_OPT_H + 8, 0xFFFFFF);
                    vg_draw_rectangle(MENU_OPT_X, oy, MENU_OPT_W, MENU_OPT_H, OPT_COLOR_SEL[i]);
                } else {
                    vg_draw_rectangle(MENU_OPT_X, oy, MENU_OPT_W, MENU_OPT_H, OPT_COLOR[i]);
                }
                draw_string(menu_labels[i], tx, ty);
            }

            /* cursor em cruz */
            vg_draw_rectangle(model.mouse_x - 1, model.mouse_y - 4, 3, 9, 0xFFFFFF);
            vg_draw_rectangle(model.mouse_x - 4, model.mouse_y - 1, 9, 3, 0xFFFFFF);
            break;
        }

        case STATE_SETTINGS: {
            vg_clear();
            vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x000011);

            /* título */
            draw_string_scaled("SETTINGS", (SCREEN_W - 8 * 27) / 2, 70, 3);
            vg_draw_rectangle((SCREEN_W - 220) / 2, 70 + 24 + 6, 220, 3, 0xFFCC00);

            /* subtítulo */
            draw_string("CONTROLS", (SCREEN_W - 8 * 9) / 2, 160);

            /* botão WASD */
            if (!model.use_arrows) {
                vg_draw_rectangle(SETTINGS_WASD_X - 4, SETTINGS_BTN_Y - 4, SETTINGS_BTN_W + 8, SETTINGS_BTN_H + 8, 0xFFFFFF);
                vg_draw_rectangle(SETTINGS_WASD_X, SETTINGS_BTN_Y, SETTINGS_BTN_W, SETTINGS_BTN_H, 0x00AA00);
            } else {
                vg_draw_rectangle(SETTINGS_WASD_X, SETTINGS_BTN_Y, SETTINGS_BTN_W, SETTINGS_BTN_H, 0x005500);
            }
            draw_string("WASD", SETTINGS_WASD_X + (SETTINGS_BTN_W - 4 * 9) / 2,
                        SETTINGS_BTN_Y + (SETTINGS_BTN_H - 8) / 2);

            /* botão ARROWS */
            if (model.use_arrows) {
                vg_draw_rectangle(SETTINGS_ARR_X - 4, SETTINGS_BTN_Y - 4, SETTINGS_BTN_W + 8, SETTINGS_BTN_H + 8, 0xFFFFFF);
                vg_draw_rectangle(SETTINGS_ARR_X, SETTINGS_BTN_Y, SETTINGS_BTN_W, SETTINGS_BTN_H, 0x00AA00);
            } else {
                vg_draw_rectangle(SETTINGS_ARR_X, SETTINGS_BTN_Y, SETTINGS_BTN_W, SETTINGS_BTN_H, 0x005500);
            }
            draw_string("ARROWS", SETTINGS_ARR_X + (SETTINGS_BTN_W - 6 * 9) / 2,
                        SETTINGS_BTN_Y + (SETTINGS_BTN_H - 8) / 2);

            /* rodapé */
            draw_string("ESC-BACK", (SCREEN_W - 8 * 9) / 2, 520);

            /* cursor */
            vg_draw_rectangle(model.mouse_x - 1, model.mouse_y - 4, 3, 9, 0xFFFFFF);
            vg_draw_rectangle(model.mouse_x - 4, model.mouse_y - 1, 9, 3, 0xFFFFFF);
            break;
        }

        case STATE_WIN:
            vg_clear();
            vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x001100);
            /* "YOU WIN" centrado */
            draw_string("YOU WIN", (SCREEN_W - 7 * 9) / 2, SCREEN_H / 2 - 20);
            draw_string("PRESS ENTER", (SCREEN_W - 11 * 9) / 2, SCREEN_H / 2 + 10);
            break;

        case STATE_LOSE:
            vg_clear();
            vg_draw_rectangle(0, 0, SCREEN_W, SCREEN_H, 0x110000);
            /* "GAME OVER" centrado */
            draw_string("GAME OVER", (SCREEN_W - 9 * 9) / 2, SCREEN_H / 2 - 20);
            draw_string("PRESS ENTER", (SCREEN_W - 11 * 9) / 2, SCREEN_H / 2 + 10);
            break;

        case STATE_PAUSED: {
            /* ── painel de pausa – mesmo estilo que o menu principal ── */
            static const char *pause_labels[PAUSE_MENU_OPTION_COUNT] = {
                "RESUME", "RESTART", "EXIT"
            };
            static const uint32_t PAUSE_COLOR[PAUSE_MENU_OPTION_COUNT]     = { 0x005500, 0x000055, 0x550000 };
            static const uint32_t PAUSE_COLOR_SEL[PAUSE_MENU_OPTION_COUNT] = { 0x00AA00, 0x0000AA, 0xAA0000 };

            /* geometria do painel – constantes partilhadas com controller.c via model.h */
            /* borda amarela + fundo escuro */
            vg_draw_rectangle(PAUSE_PANEL_X - 3, PAUSE_PANEL_Y - 3, PAUSE_PANEL_W + 6, PAUSE_PANEL_H + 6, 0xFFCC00);
            vg_draw_rectangle(PAUSE_PANEL_X, PAUSE_PANEL_Y, PAUSE_PANEL_W, PAUSE_PANEL_H, 0x000011);

            /* título "PAUSED" centrado, escala 3 – igual a "PAC-MAN" no menu */
            draw_string_scaled("PAUSED", (SCREEN_W - 6 * 27) / 2, PAUSE_PANEL_Y + 20, 3);
            vg_draw_rectangle((SCREEN_W - 220) / 2, PAUSE_PANEL_Y + 20 + 24 + 6, 220, 3, 0xFFCC00);

            /* opções – geometria partilhada com controller.c via model.h */
            for (int i = 0; i < PAUSE_MENU_OPTION_COUNT; i++) {
                int oy = PAUSE_OPT_Y0 + i * PAUSE_OPT_GAP;
                int len = 0;
                while (pause_labels[i][len]) len++;
                uint16_t tx = (uint16_t)(PAUSE_OPT_X + (PAUSE_OPT_W - len * 9) / 2);
                uint16_t ty = (uint16_t)(oy + (PAUSE_OPT_H - 8) / 2);

                if (i == pause_selected) {
                    vg_draw_rectangle(PAUSE_OPT_X - 4, oy - 4, PAUSE_OPT_W + 8, PAUSE_OPT_H + 8, 0xFFFFFF);
                    vg_draw_rectangle(PAUSE_OPT_X, oy, PAUSE_OPT_W, PAUSE_OPT_H, PAUSE_COLOR_SEL[i]);
                } else {
                    vg_draw_rectangle(PAUSE_OPT_X, oy, PAUSE_OPT_W, PAUSE_OPT_H, PAUSE_COLOR[i]);
                }
                draw_string(pause_labels[i], tx, ty);
                
            }
            vg_draw_rectangle(model.mouse_x - 1, model.mouse_y - 4, 3, 9, 0xFFFFFF);
            vg_draw_rectangle(model.mouse_x - 4, model.mouse_y - 1, 9, 3, 0xFFFFFF);
            break;
        }
    }
    vg_flip();
}
