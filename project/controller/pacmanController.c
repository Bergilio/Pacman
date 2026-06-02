#include "controllerInternal.h"
#include "model/model.h"

void pacman_update(void) {
    entity_step_controlled(&model.pacman);
    model.animation_tick++;
    model.ghost_release_timer++;
}
