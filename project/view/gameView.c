#include "viewInternal.h"

void render_playing(void) {
    int r, c;

    vg_clear();

    for (r = 0; r < 36; r++) {
        for (c = 0; c < 28; c++) {
            char cell = model.map[r][c];
            if (cell == '#') {
                int mask = 0;
                if (r == 0  || model.map[r-1][c] != '#') mask |= 1;
                if (r == 35 || model.map[r+1][c] != '#') mask |= 2;
                if (c == 0  || model.map[r][c-1] != '#') mask |= 4;
                if (c == 27 || model.map[r][c+1] != '#') mask |= 8;
                draw_xpm(img_wall[mask], col_to_pixel(c), row_to_pixel(r));
            } else if (cell == '=') {
                vg_draw_rectangle(col_to_pixel(c), row_to_pixel(r) + TILE_SIZE/2 - 1, TILE_SIZE, 2, 0xFFB8FF);
            }
        }
    }

    for (r = 0; r < 36; r++) {
        for (c = 0; c < 28; c++) {
            char cell = model.map[r][c];
            if (cell == '.') {
                draw_xpm(img_pellet_small, col_to_pixel(c), row_to_pixel(r));
            } else if (cell == 'o') {
                if ((model.animation_tick / 15) % 2 == 0)
                    draw_xpm(img_pellet_large, col_to_pixel(c), row_to_pixel(r));
            }
        }
    }

    if (model.cherry_active)
        draw_xpm(img_cherry, col_to_pixel(CHERRY_COL), row_to_pixel(CHERRY_ROW));
    if (model.strawberry_active)
        draw_xpm(img_strawberry, col_to_pixel(STRAWBERRY_COL), row_to_pixel(STRAWBERRY_ROW));
    if (model.apple_active)
        draw_xpm(img_apple, col_to_pixel(APPLE_COL), row_to_pixel(APPLE_ROW));
    if (model.melon_active)
        draw_xpm(img_melon, col_to_pixel(MELON_COL), row_to_pixel(MELON_ROW));
    if (model.galaxian_active)
        draw_xpm(img_galaxian, col_to_pixel(GALAXIAN_COL), row_to_pixel(GALAXIAN_ROW));

    draw_xpm(*get_ghost_sprite(img_blinky, &model.blinky), model.blinky.x, model.blinky.y);
    draw_xpm(*get_ghost_sprite(img_pinky,  &model.pinky),  model.pinky.x,  model.pinky.y);
    draw_xpm(*get_ghost_sprite(img_inky,   &model.inky),   model.inky.x,   model.inky.y);
    draw_xpm(*get_ghost_sprite(img_clyde,  &model.clyde),  model.clyde.x,  model.clyde.y);
    draw_xpm(*current_pac_img(), model.pacman.x, model.pacman.y);

    draw_string("SCORE", 10, 10);
    draw_number(model.score, 58, 10);
    draw_string("LIVES", 10, 25);
    draw_number(model.lives, 58, 25);
    if (model.life_gained && (model.life_timer / 10) % 2 == 0)
        draw_string("1UP", 72, 25);

    /* power-up HUD: label + drain bar */
    int hud_y = 60;
    const int BAR_W = 150, BAR_H = 6;

    if (model.speed_boost) {
        draw_string("SPEED", 10, hud_y);
        int rem = (SPEED_BOOST_DURATION - model.speed_timer) * BAR_W / SPEED_BOOST_DURATION;
        vg_draw_rectangle(10, hud_y + 12, BAR_W, BAR_H, 0x444444);
        vg_draw_rectangle(10, hud_y + 12, rem,   BAR_H, 0xFFFF00);
        hud_y += 25;
    }
    if (model.freeze_active) {
        draw_string("FREEZE", 10, hud_y);
        int rem = (FREEZE_DURATION - model.freeze_timer) * BAR_W / FREEZE_DURATION;
        vg_draw_rectangle(10, hud_y + 12, BAR_W, BAR_H, 0x444444);
        vg_draw_rectangle(10, hud_y + 12, rem,   BAR_H, 0x00FFFF);
        hud_y += 25;
    }
    if (model.wall_break) {
        draw_string("BREAKER", 10, hud_y);
        int rem = (WALL_BREAK_DURATION - model.wall_break_timer) * BAR_W / WALL_BREAK_DURATION;
        vg_draw_rectangle(10, hud_y + 12, BAR_W, BAR_H, 0x444444);
        vg_draw_rectangle(10, hud_y + 12, rem,   BAR_H, 0xFF8800);
        hud_y += 25;
    }
    if (model.ghosts_scared) {
        draw_string("SCARED", 10, hud_y);
        int rem = (SCARED_DURATION - model.scared_timer) * BAR_W / SCARED_DURATION;
        vg_draw_rectangle(10, hud_y + 12, BAR_W, BAR_H, 0x444444);
        vg_draw_rectangle(10, hud_y + 12, rem,   BAR_H, 0x2121FF);
        hud_y += 25;
    }
    if (model.invisibility_active) {
        draw_string("INVIS", 10, hud_y);
        int rem = (INVIS_DURATION - model.invis_timer) * BAR_W / INVIS_DURATION;
        vg_draw_rectangle(10, hud_y + 12, BAR_W, BAR_H, 0x444444);
        vg_draw_rectangle(10, hud_y + 12, rem,   BAR_H, 0xAAEEFF);
    }
}
