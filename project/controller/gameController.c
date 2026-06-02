#include "controller.h"
#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"
#include "serial/serial.h"
#include "serial/uart.h"
#include "serialController.h"

static void apply_input(InputScheme scheme, uint8_t scancode, Entity *entity) {
    if (scheme == INPUT_WASD) {
        switch (scancode) {
            case W_MAKE: entity->next_dir = DIR_UP;    break;
            case A_MAKE: entity->next_dir = DIR_LEFT;  break;
            case S_MAKE: entity->next_dir = DIR_DOWN;  break;
            case D_MAKE: entity->next_dir = DIR_RIGHT; break;
            default: break;
        }
    } else {
        switch (scancode) {
            case UP_MAKE:    entity->next_dir = DIR_UP;    break;
            case LEFT_MAKE:  entity->next_dir = DIR_LEFT;  break;
            case DOWN_MAKE:  entity->next_dir = DIR_DOWN;  break;
            case RIGHT_MAKE: entity->next_dir = DIR_RIGHT; break;
            default: break;
        }
    }
}

void game_handle_kbd(uint8_t scancode) {
    if (mode_is_local_2p()) {
        apply_input(model.settings.mp_pacman_input, scancode, &model.pacman);
        apply_input(model.settings.mp_blinky_input, scancode, &model.ghosts[GHOST_BLINKY]);
    } else if (mode_is_serial()) {
        Entity *local = model.serial.is_pacman ? &model.pacman : &model.ghosts[GHOST_BLINKY];
        apply_input(model.settings.sp_input, scancode, local);
    } else {
        apply_input(model.settings.sp_input, scancode, &model.pacman);
    }
    if (scancode == ESC_MAKE) {
        if (mode_is_serial()) serial_send(SERIAL_PAUSE);
        ui_enter_paused();
    }
}

void controller_update_game(void) {
    /* heartbeat durante o ecrã de setup serial: anuncia o role a cada segundo */
    if (model.ui.state == STATE_MP_SETUP && mode_is_serial()) {
        static uint32_t hb = 0;
        if (++hb >= 60) {
            hb = 0;
            serial_send(model.serial.is_pacman ? SERIAL_ROLE_PACMAN : SERIAL_ROLE_GHOST);
        }
    }

    if (model.ui.state != STATE_PLAYING) return;

    /* The Ghost machine simulates only Blinky: it drives it (blinky_drive),
     * ticks the cosmetic effect timers (effects_tick) and ships Blinky's
     * position.  Everything else — Pacman, AI ghosts, scatter/chase, collisions —
     * is the host's job and arrives over serial, so it never touches
     * ghost_update_all, model_game_update or the host-frame snapshot. */
    if (model_is_serial_client()) {
        model.animation_tick++;
        blinky_drive();
        effects_tick();
        serial_sync_send_blinky();
        return;
    }

    entity_step_controlled(&model.pacman, false);
    model.animation_tick++;
    model.ghost_ai.release_timer++;
    if (effect_on(EFF_SPEED))
        entity_step_controlled(&model.pacman, false);

    ghost_update_all();

    /* Only the serial host needs the pre-update snapshot (to derive life-lost
     * and the map delta); single-player and local 2P just advance the game. */
    if (model_is_serial_host()) {
        SerialSnapshot before = serial_sync_snapshot();
        model_game_update();
        serial_sync_send_host_frame(before);
    } else {
        model_game_update();
    }

    /* Win/lose is decided here, in the controller — the model only updates lives
     * and the pellet count.  The host has already shipped the outcome above. */
    if (model.lives <= 0)                  ui_enter_lose();
    else if (model.pellets_remaining <= 0) ui_enter_win();
}
