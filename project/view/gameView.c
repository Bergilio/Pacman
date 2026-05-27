#include "viewInternal.h"

void render_playing(void) {
    int r, c;

    vg_clear();
    draw_xpm(img_map, MAP_X_OFFSET, MAP_Y_OFFSET);

    for (r = 0; r < 36; r++)
        for (c = 0; c < 28; c++)
            if (model.map[r][c] == '*')
                vg_draw_rectangle(col_to_pixel(c), row_to_pixel(r), TILE_SIZE, TILE_SIZE, 0x000000);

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

    draw_xpm(*current_pac_img(), model.pacman.x, model.pacman.y);
    draw_xpm(*get_ghost_sprite(img_blinky, &model.blinky), model.blinky.x, model.blinky.y);
    draw_xpm(*get_ghost_sprite(img_pinky,  &model.pinky),  model.pinky.x,  model.pinky.y);
    draw_xpm(*get_ghost_sprite(img_inky,   &model.inky),   model.inky.x,   model.inky.y);
    draw_xpm(*get_ghost_sprite(img_clyde,  &model.clyde),  model.clyde.x,  model.clyde.y);

    draw_string("SCORE", 10, 10);
    draw_number(model.score, 58, 10);
    draw_string("LIVES", 10, 25);
    draw_number(model.lives, 58, 25);
}
