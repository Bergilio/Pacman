/**
 * @file gameView.c
 * @brief Renders the in-game screen: maze, pellets, fruits, entities and the HUD. Doesn't draw pacman when INVIS is active on a serial client.
 */
#include "viewInternal.h"

void render_playing(void) {
    int r, c;

    vg_clear();

    for (r = 0; r < MAP_ROWS; r++) {
        for (c = 0; c < MAP_COLS; c++) {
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

    for (r = 0; r < MAP_ROWS; r++) {
        for (c = 0; c < MAP_COLS; c++) {
            char cell = model.map[r][c];
            if (cell == '.') {
                draw_xpm(img_pellet_small, col_to_pixel(c), row_to_pixel(r));
            } else if (cell == 'o') {
                if (anim_blink(model.animation_tick, 15))
                    draw_xpm(img_pellet_large, col_to_pixel(c), row_to_pixel(r));
            }
        }
    }

    for (int i = 0; i < FRUIT_COUNT; i++)
        if (fruit_active((FruitId) i))
            draw_xpm(img_fruit[i],
                     col_to_pixel(fruit_table[i].col), row_to_pixel(fruit_table[i].row));

    for (int i = 0; i < GHOST_COUNT; i++)
        draw_xpm(*get_ghost_sprite(img_ghost[i], &model.ghosts[i]),
                 model.ghosts[i].x, model.ghosts[i].y);
    /* INVIS hides Pacman from the opponent: the serial client (the Ghost player)
     * skips drawing him entirely, while the host still sees the faded invis sprite
     * (chosen by current_pac_img) to steer by. */
    if (!(model_is_serial_client() && effect_on(EFF_INVIS)))
        draw_xpm(*current_pac_img(), model.pacman.x, model.pacman.y);

    draw_string("SCORE", 10, 10);
    draw_number(model.score, 58, 10);
    draw_string("LIVES", 10, 25);
    draw_number(model.lives, 58, 25);
    if (effect_on(EFF_1UP) && anim_blink(effect_timer(EFF_1UP), 10))
        draw_string("1UP", 72, 25);

    /* power-up HUD: one labelled drain bar per active effect (1UP has no label
     * and is skipped — it's the flash above).  Bars stack top to bottom. */
    int hud_y = 60;
    const int BAR_W = 150, BAR_H = 6;

    for (int i = 0; i < EFFECT_COUNT; i++) {
        const EffectDesc *d = &effect_table[i];
        if (d->label == NULL || !effect_on((EffectId) i)) continue;
        draw_string(d->label, 10, hud_y);
        int rem = (d->duration - effect_timer((EffectId) i)) * BAR_W / d->duration;
        vg_draw_rectangle(10, hud_y + 12, BAR_W, BAR_H, 0x444444);
        vg_draw_rectangle(10, hud_y + 12, rem,   BAR_H, d->bar_color);
        hud_y += 25;
    }

    /* Draw the crosshair only when at least one active player uses the mouse. */
    bool show_cursor = mode_is_local_2p()
        ? (model.settings.mp_pacman_input == INPUT_MOUSE || model.settings.mp_blinky_input == INPUT_MOUSE)
        : (model.settings.sp_input == INPUT_MOUSE);
    if (show_cursor)
        draw_cursor();
}
