#include "model.h"

bool model_pacman_ghost_collision(const Entity *ghost) {
    int margin = 4;
    return !(model.pacman.x + PAC_SIZE - margin <= ghost->x + margin ||
             ghost->x + PAC_SIZE - margin <= model.pacman.x + margin ||
             model.pacman.y + PAC_SIZE - margin <= ghost->y + margin ||
             ghost->y + PAC_SIZE - margin <= model.pacman.y + margin);
}

/* Pacman vs ghosts: eat scared ghosts (host-authority) or lose a life. */
static void handle_ghost_collisions(void) {
    if (model.blinky_eat_cooldown > 0) model.blinky_eat_cooldown--;

    if (model.lives <= 0)
        return;

    /* Blinky lives on the Ghost machine; while we wait for it to acknowledge the
     * eat and reset itself, the incoming position keeps overlapping Pacman. The
     * cooldown stops us from re-scoring it every frame in the meantime. */
    bool blinky_hit = model.blinky_eat_cooldown == 0 && model_pacman_ghost_collision(&model.blinky);
    bool pinky_hit  = model_pacman_ghost_collision(&model.pinky);
    bool inky_hit   = model_pacman_ghost_collision(&model.inky);
    bool clyde_hit  = model_pacman_ghost_collision(&model.clyde);

    if (!(blinky_hit || pinky_hit || inky_hit || clyde_hit))
        return;

    if (model.ghosts_scared) {
        if (blinky_hit) {
            model.blinky.x = col_to_pixel(13) + 8;
            model.blinky.y = row_to_pixel(13);
            model.score += 200;
            model.blinky_eaten = true;
            /* Cooldown only matters over serial (bridges the round-trip until the
             * client resets Blinky); in local play the reset is instant. */
            if (model.serial_multiplayer)
                model.blinky_eat_cooldown = 30;
            if (model.multiplayer || model.serial_multiplayer) {
                model.blinky.dir = DIR_NONE;
                model.blinky.next_dir = DIR_NONE;
                model.blinky.last_dir = DIR_RIGHT;
            }
        }
        if (pinky_hit) { model.pinky.x = col_to_pixel(13) + 8; model.pinky.y = row_to_pixel(16); model.score += 200; }
        if (inky_hit)  { model.inky.x  = col_to_pixel(11) + 8; model.inky.y  = row_to_pixel(16); model.score += 200; }
        if (clyde_hit) { model.clyde.x = col_to_pixel(15) + 8; model.clyde.y = row_to_pixel(16); model.score += 200; }
    } else if (!model.invisibility_active) {
        model.lives--;
        if (model.lives <= 0)
            model.state = STATE_LOSE;
        else
            model_reset_positions();
    }
}

/* Pacman eats pellets / power pellets and breaks walls, and declares a win when
 * the board is clear.  Host-authority only — the client's map arrives via deltas
 * and its win/lose via SERIAL_WIN/LOSE. */
static void handle_pellets(int pac_row, int pac_col, char cell) {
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

    if (cell == '.' || cell == 'o') {
        bool pellets_remaining = false;
        for (int r = 0; r < 36 && !pellets_remaining; r++)
            for (int c = 0; c < 28 && !pellets_remaining; c++)
                if (model_get_tile(r, c) == '.' || model_get_tile(r, c) == 'o')
                    pellets_remaining = true;
        if (!pellets_remaining)
            model.state = STATE_WIN;
    }
}

/* Makes a fruit appear once its score threshold is hit, and reports a pickup
 * (host-authority).  The caller applies the fruit-specific effect. */
static bool fruit_step(bool *active, bool *used, int threshold,
                       int row, int col, int points, int pac_row, int pac_col) {
    if (!*active && !*used && model.score >= threshold)
        *active = true;
    if (*active && pac_row == row && pac_col == col) {
        *active = false;
        *used   = true;
        model.score += points;
        return true;
    }
    return false;
}

static void update_fruits(int pac_row, int pac_col) {
    if (fruit_step(&model.cherry_active, &model.cherry_used, CHERRY_SCORE_THRESHOLD,
                   CHERRY_ROW, CHERRY_COL, 100, pac_row, pac_col)) {
        model.speed_boost = true; model.speed_timer = 0;
    }
    if (fruit_step(&model.strawberry_active, &model.strawberry_used, STRAWBERRY_SCORE_THRESHOLD,
                   STRAWBERRY_ROW, STRAWBERRY_COL, 150, pac_row, pac_col)) {
        model.freeze_active = true; model.freeze_timer = 0;
    }
    if (fruit_step(&model.apple_active, &model.apple_used, APPLE_SCORE_THRESHOLD,
                   APPLE_ROW, APPLE_COL, 200, pac_row, pac_col)) {
        model.lives++; model.life_gained = true; model.life_timer = 0;
    }
    if (fruit_step(&model.melon_active, &model.melon_used, MELON_SCORE_THRESHOLD,
                   MELON_ROW, MELON_COL, 200, pac_row, pac_col)) {
        model.wall_break = true; model.wall_break_timer = 0;
    }
    if (fruit_step(&model.invis_active, &model.invis_used, INVIS_SCORE_THRESHOLD,
                   INVIS_ROW, INVIS_COL, 250, pac_row, pac_col)) {
        model.invisibility_active = true; model.invis_timer = 0;
        model.scatter_mode = true;        model.mode_timer = 0;
    }
}

/* Count down every active power-up (and the 1UP flash) and clear its flag when
 * it runs out.  The client runs this too, for the HUD bars / flash. */
static void tick_effect_timers(void) {
    if (model.speed_boost         && ++model.speed_timer      >= SPEED_BOOST_DURATION) model.speed_boost         = false;
    if (model.freeze_active       && ++model.freeze_timer     >= FREEZE_DURATION)      model.freeze_active       = false;
    if (model.wall_break          && ++model.wall_break_timer >= WALL_BREAK_DURATION)  model.wall_break          = false;
    if (model.invisibility_active && ++model.invis_timer      >= INVIS_DURATION)       model.invisibility_active = false;
    if (model.life_gained         && ++model.life_timer       >= LIFE_FLASH_DURATION)  model.life_gained         = false;
}

void model_game_update(void) {
    /* The serial client gets collisions, pellets and fruit pickups as
     * authoritative state, so it skips that logic — but it still ticks the
     * effect timers so the HUD bars and the 1UP flash keep counting down.
     * (The effect flags stay authoritative from the STATE packet; the 1UP
     * flash is the client's own, lit from the received lives.) */
    if (model_is_serial_client()) {
        tick_effect_timers();
        return;
    }

    handle_ghost_collisions();

    int  pac_col = pixel_to_col(model.pacman.x + 8);
    int  pac_row = pixel_to_row(model.pacman.y + 8);
    char cell    = model_get_tile(pac_row, pac_col);

    handle_pellets(pac_row, pac_col, cell);
    update_fruits(pac_row, pac_col);
    tick_effect_timers();
}
