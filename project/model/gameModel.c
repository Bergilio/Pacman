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
    if (model.serial.blinky_eat_cooldown > 0) model.serial.blinky_eat_cooldown--;

    if (model.lives <= 0)
        return;

    /* Blinky lives on the Ghost machine; while we wait for it to acknowledge the
     * eat and reset itself, the incoming position keeps overlapping Pacman. The
     * cooldown stops us from re-scoring it every frame in the meantime. */
    bool blinky_hit = model.serial.blinky_eat_cooldown == 0 && model_pacman_ghost_collision(&model.blinky);
    bool pinky_hit  = model_pacman_ghost_collision(&model.pinky);
    bool inky_hit   = model_pacman_ghost_collision(&model.inky);
    bool clyde_hit  = model_pacman_ghost_collision(&model.clyde);

    if (!(blinky_hit || pinky_hit || inky_hit || clyde_hit))
        return;

    if (effect_on(EFF_SCARED)) {
        if (blinky_hit) {
            model.blinky.x = col_to_pixel(13) + 8;
            model.blinky.y = row_to_pixel(13);
            model.score += 200;
            model.serial.blinky_eaten = true;
            /* Cooldown only matters over serial (bridges the round-trip until the
             * client resets Blinky); in local play the reset is instant. */
            if (model.serial.multiplayer)
                model.serial.blinky_eat_cooldown = 30;
            if (model.multiplayer || model.serial.multiplayer) {
                model.blinky.dir = DIR_NONE;
                model.blinky.next_dir = DIR_NONE;
                model.blinky.last_dir = DIR_RIGHT;
            }
        }
        if (pinky_hit) { model.pinky.x = col_to_pixel(13) + 8; model.pinky.y = row_to_pixel(16); model.score += 200; }
        if (inky_hit)  { model.inky.x  = col_to_pixel(11) + 8; model.inky.y  = row_to_pixel(16); model.score += 200; }
        if (clyde_hit) { model.clyde.x = col_to_pixel(15) + 8; model.clyde.y = row_to_pixel(16); model.score += 200; }
    } else if (!effect_on(EFF_INVIS)) {
        model.lives--;
        if (model.lives <= 0)
            model.ui.state = STATE_LOSE;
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
        effect_start(EFF_SCARED);
    } else if (cell == '#') {
        model_set_tile(pac_row, pac_col, '*');
    }

    if (cell == '.' || cell == 'o') {
        bool pellets_remaining = false;
        for (int r = 0; r < MAP_ROWS && !pellets_remaining; r++)
            for (int c = 0; c < MAP_COLS && !pellets_remaining; c++)
                if (model_get_tile(r, c) == '.' || model_get_tile(r, c) == 'o')
                    pellets_remaining = true;
        if (!pellets_remaining)
            model.ui.state = STATE_WIN;
    }
}

/* Host / single-player / local 2P only.  The serial client receives all of this
 * as authoritative state and instead calls effects_tick() on its own. */
void model_game_update(void) {
    handle_ghost_collisions();

    int  pac_col = pixel_to_col(model.pacman.x + 8);
    int  pac_row = pixel_to_row(model.pacman.y + 8);
    char cell    = model_get_tile(pac_row, pac_col);

    handle_pellets(pac_row, pac_col, cell);
    fruits_update(pac_row, pac_col);
    effects_tick();
}
