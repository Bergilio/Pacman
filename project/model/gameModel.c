#include "model.h"

bool model_pacman_ghost_collision(const Entity *ghost) {
    int margin = 4;
    return !(model.pacman.x + PAC_SIZE - margin <= ghost->x + margin ||
             ghost->x + PAC_SIZE - margin <= model.pacman.x + margin ||
             model.pacman.y + PAC_SIZE - margin <= ghost->y + margin ||
             ghost->y + PAC_SIZE - margin <= model.pacman.y + margin);
}

void model_game_update(void) {
    if (model.blinky_eat_cooldown > 0) model.blinky_eat_cooldown--;

    if (model.lives > 0 && !(model.serial_multiplayer && !model.serial_is_pacman)) {
        /* Blinky lives on the Ghost machine; while we wait for it to acknowledge
         * the eat and reset itself, the incoming position keeps overlapping Pacman.
         * The cooldown stops us from re-scoring it every frame in the meantime. */
        bool blinky_hit = model.blinky_eat_cooldown == 0 && model_pacman_ghost_collision(&model.blinky);
        bool pinky_hit  = model_pacman_ghost_collision(&model.pinky);
        bool inky_hit   = model_pacman_ghost_collision(&model.inky);
        bool clyde_hit  = model_pacman_ghost_collision(&model.clyde);

        if (blinky_hit || pinky_hit || inky_hit || clyde_hit) {
            if (model.ghosts_scared) {
                if (blinky_hit) {
                    model.blinky.x = col_to_pixel(13) + 8; model.blinky.y = row_to_pixel(13); model.score += 200;
                    model.blinky_eaten = true;
                    model.blinky_eat_cooldown = 30;
                    if (model.multiplayer || model.serial_multiplayer){
                        model.blinky.dir = DIR_NONE;
                        model.blinky.next_dir = DIR_NONE;
                        model.blinky.last_dir = DIR_RIGHT;
                    }
                }
                if (pinky_hit)  { 
                    model.pinky.x  = col_to_pixel(13) + 8; 
                    model.pinky.y  = row_to_pixel(16); 
                    model.score += 200; }
                if (inky_hit)   { 
                    model.inky.x   = col_to_pixel(11) + 8; 
                    model.inky.y   = row_to_pixel(16); 
                    model.score += 200; }
                if (clyde_hit)  {
                     model.clyde.x  = col_to_pixel(15) + 8; 
                     model.clyde.y  = row_to_pixel(16); 
                     model.score += 200; }
            } else if (!model.invisibility_active) {
                model.lives--;
                if (model.lives <= 0)
                    model.state = STATE_LOSE;
                else
                    model_reset_positions();
            }
        }
    }

    int pac_col = pixel_to_col(model.pacman.x + 8);
    int pac_row = pixel_to_row(model.pacman.y + 8);
    char cell   = model_get_tile(pac_row, pac_col);

    if (!model.serial_multiplayer || model.serial_is_pacman) {
        if (cell == '.') {
            model_set_tile(pac_row, pac_col, ' ');
            model.score += 10;
        } else if (cell == 'o') {
            model_set_tile(pac_row, pac_col, ' ');
            model.score += 50;
            model.ghosts_scared = true;
            model.scared_timer  = 0;
        } else if (cell == '#') {
            model_set_tile(pac_row, pac_col, '*');
        }
    }

    if (cell == '.' || cell == 'o') {
        bool pellets_remaining = false;
        for (int r = 0; r < 36 && !pellets_remaining; r++)
            for (int c = 0; c < 28 && !pellets_remaining; c++)
                if (model_get_tile(r, c) == '.' || model_get_tile(r, c) == 'o')
                    pellets_remaining = true;
        if (!pellets_remaining && (!model.serial_multiplayer || model.serial_is_pacman))
            model.state = STATE_WIN;
    }

    if (!model.cherry_active && !model.cherry_used && model.score >= CHERRY_SCORE_THRESHOLD)
        model.cherry_active = true;

    if (model.cherry_active && (!model.serial_multiplayer || model.serial_is_pacman)) {
        if (pac_row == CHERRY_ROW && pac_col == CHERRY_COL) {
            model.cherry_active = false;
            model.cherry_used = true;
            model.speed_boost = true;
            model.speed_timer = 0;
            model.score += 100;
        }
    }

    if (model.speed_boost) {
        model.speed_timer++;
        if (model.speed_timer >= SPEED_BOOST_DURATION)
            model.speed_boost = false;
    }

    if (!model.strawberry_active && !model.strawberry_used && model.score >= STRAWBERRY_SCORE_THRESHOLD) {
        model.strawberry_active = true;
    }

    if (model.strawberry_active && (!model.serial_multiplayer || model.serial_is_pacman)){
        if(pac_row == STRAWBERRY_ROW && pac_col == STRAWBERRY_COL){
            model.strawberry_active = false;
            model.strawberry_used = true;
            model.freeze_active = true;
            model.freeze_timer = 0;
            model.score += 150;
        }
    }

    if (model.freeze_active){
        model.freeze_timer++;
        if(model.freeze_timer >= FREEZE_DURATION)
            model.freeze_active = false; 
    }

    if (!model.apple_active && !model.apple_used && model.score >= APPLE_SCORE_THRESHOLD) {
        model.apple_active = true;
    }

    if (model.apple_active && (!model.serial_multiplayer || model.serial_is_pacman)) {
        if (pac_row == APPLE_ROW && pac_col == APPLE_COL) {
            model.apple_active = false;
            model.apple_used = true;
            model.lives++;
            model.life_gained = true;
            model.life_timer = 0;
            model.score += 200;
        }
    }

    if (model.life_gained) {
        model.life_timer++;
        if (model.life_timer >= LIFE_FLASH_DURATION)
            model.life_gained = false;
    }

    if (!model.melon_active && !model.melon_used && model.score >= MELON_SCORE_THRESHOLD)
        model.melon_active = true;

    if (model.melon_active && (!model.serial_multiplayer || model.serial_is_pacman)) {
        if (pac_row == MELON_ROW && pac_col == MELON_COL) {
            model.melon_active = false;
            model.melon_used = true;
            model.wall_break = true;
            model.wall_break_timer = 0;
            model.score += 200;
        }
    }

    if (model.wall_break) {
        model.wall_break_timer++;
        if (model.wall_break_timer >= WALL_BREAK_DURATION)
            model.wall_break = false;
    }

    if (!model.invis_active && !model.invis_used && model.score >= INVIS_SCORE_THRESHOLD)
        model.invis_active = true;

    if (model.invis_active && (!model.serial_multiplayer || model.serial_is_pacman)) {
        if (pac_row == INVIS_ROW && pac_col == INVIS_COL) {
            model.invis_active = false;
            model.invis_used = true;
            model.invisibility_active = true;
            model.invis_timer = 0;
            model.scatter_mode = true;
            model.mode_timer = 0;
            model.score += 250;
        }
    }

    if (model.invisibility_active) {
        model.invis_timer++;
        if (model.invis_timer >= INVIS_DURATION)
            model.invisibility_active = false;
    }
}
