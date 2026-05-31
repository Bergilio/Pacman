#include "controllerInternal.h"
#include "model/model.h"

void pacman_update(void) {
    /* 1. Inversão imediata de direção */
    if (model.pacman.next_dir != DIR_NONE && model.pacman.dir != DIR_NONE) {
        bool is_opposite = false;
        if (model.pacman.dir == DIR_UP    && model.pacman.next_dir == DIR_DOWN)  is_opposite = true;
        if (model.pacman.dir == DIR_DOWN  && model.pacman.next_dir == DIR_UP)    is_opposite = true;
        if (model.pacman.dir == DIR_LEFT  && model.pacman.next_dir == DIR_RIGHT) is_opposite = true;
        if (model.pacman.dir == DIR_RIGHT && model.pacman.next_dir == DIR_LEFT)  is_opposite = true;
        if (is_opposite)
            model.pacman.dir = model.pacman.next_dir;
    }

    /* 2. Handling de decision point */
    if (entity_is_at_decision_point(&model.pacman)) {
        if (model.pacman.next_dir != DIR_NONE) {
            if (entity_can_move(&model.pacman, model.pacman.next_dir, false)) {
                model.pacman.dir = model.pacman.next_dir;
            } else if (model.pacman.dir == DIR_NONE) {
                model.pacman.last_dir = model.pacman.next_dir;
            }
        }
        if (model.pacman.dir != DIR_NONE) {
            if (!entity_can_move(&model.pacman, model.pacman.dir, false))
                model.pacman.dir = DIR_NONE;
        }
    }

    /* 3. Atualização de posição e timers */
    entity_update_position(&model.pacman);
    model.animation_tick++;
    model.ghost_release_timer++;

    /* 4. Clamp aos limites do ecrã */
    if (model.pacman.x < 0)                   model.pacman.x = 0;
    if (model.pacman.y < 0)                   model.pacman.y = 0;
    if (model.pacman.x > SCREEN_W - PAC_SIZE) model.pacman.x = SCREEN_W - PAC_SIZE;
    if (model.pacman.y > SCREEN_H - PAC_SIZE) model.pacman.y = SCREEN_H - PAC_SIZE;
}
