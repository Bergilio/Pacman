#include "model.h"

bool model_pacman_ghost_collision(const Entity *ghost) {
    int margin = 4;
    return !(model.pacman.x + PAC_SIZE - margin <= ghost->x + margin ||
             ghost->x + PAC_SIZE - margin <= model.pacman.x + margin ||
             model.pacman.y + PAC_SIZE - margin <= ghost->y + margin ||
             ghost->y + PAC_SIZE - margin <= model.pacman.y + margin);
}

/* Extra bookkeeping when the player-controlled Blinky is the ghost eaten. */
static void blinky_eaten(void) {
    model.serial.blinky_eaten = true;
    /* Cooldown only matters over serial (bridges the round-trip until the client
     * resets Blinky); in local play the reset is instant. */
    if (mode_is_serial())
        model.serial.blinky_eat_cooldown = 30;
    if (blinky_is_player_controlled()) {
        Entity *b = &model.ghosts[GHOST_BLINKY];
        b->dir = DIR_NONE;
        b->next_dir = DIR_NONE;
        b->last_dir = DIR_RIGHT;
    }
}

/* Pacman vs ghosts: eat scared ghosts (host-authority) or lose a life. */
static void handle_ghost_collisions(void) {
    if (model.serial.blinky_eat_cooldown > 0) model.serial.blinky_eat_cooldown--;

    if (model.lives <= 0)
        return;

    bool hit[GHOST_COUNT];
    bool any = false;
    for (int i = 0; i < GHOST_COUNT; i++) {
        hit[i] = model_pacman_ghost_collision(&model.ghosts[i]);
        if (model.ghosts[i].eaten) hit[i] = false;
        if (i == GHOST_BLINKY && model.serial.blinky_eat_cooldown != 0)
            hit[i] = false;
        any = any || hit[i];
    }
    if (!any)
        return;

    if (effect_on(EFF_SCARED)) {
        for (int i = 0; i < GHOST_COUNT; i++) {
            if (!hit[i]) continue;
            model.score += GHOST_EAT_SCORE;
            if (i == GHOST_BLINKY && blinky_is_player_controlled()) {
                ghost_send_home((GhostId) i);
                blinky_eaten();
            } else {
                model.ghosts[i].eaten = true;
            }
        }
    } else if (!effect_on(EFF_INVIS)) {
        model.lives--;
        if (model.lives > 0)
            model_reset_positions();
        /* lives == 0: game over — the controller switches to STATE_LOSE. */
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

    if (cell == '.' || cell == 'o')
        --model.pellets_remaining;   /* reaching 0 is a win, detected by the controller */
}

/* Host / single-player / local 2P only.  The serial client receives all of this
 * as authoritative state and instead calls effects_tick() on its own. */
void model_game_update(void) {
    handle_ghost_collisions();

    int  pac_col = entity_col(&model.pacman);
    int  pac_row = entity_row(&model.pacman);
    char cell    = model_get_tile(pac_row, pac_col);

    handle_pellets(pac_row, pac_col, cell);
    fruits_update(pac_row, pac_col);
    effects_tick();
}
