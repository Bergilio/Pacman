/**
 * @file gameController.c
 * @brief In-game input handling and the per-frame update orchestration.
 *
 * Translates keyboard/mouse input into entity directions according to the active mode
 * and input scheme (game_handle_kbd/mouse), and drives one frame of the game from the
 * timer tick (controller_update_game): the serial-setup heartbeat, the host/client
 * split (the client simulates only Blinky and streams it; the host advances the whole
 * game and ships the authoritative state), and the win/lose decision.
 */
#include "controller.h"
#include "controllerInternal.h"
#include "model/model.h"
#include "keys.h"
#include "serial/serial.h"
#include "serial/uart.h"
#include "serialController.h"

static void apply_input(InputScheme scheme, uint8_t scancode, Entity *entity) {
    switch (scheme) {
        case INPUT_WASD:
            switch (scancode) {
                case W_MAKE: entity->next_dir = DIR_UP;    break;
                case A_MAKE: entity->next_dir = DIR_LEFT;  break;
                case S_MAKE: entity->next_dir = DIR_DOWN;  break;
                case D_MAKE: entity->next_dir = DIR_RIGHT; break;
                default: break;
            }
            break;
        case INPUT_ARROWS:
            switch (scancode) {
                case UP_MAKE:    entity->next_dir = DIR_UP;    break;
                case LEFT_MAKE:  entity->next_dir = DIR_LEFT;  break;
                case DOWN_MAKE:  entity->next_dir = DIR_DOWN;  break;
                case RIGHT_MAKE: entity->next_dir = DIR_RIGHT; break;
                default: break;
            }
            break;
        case INPUT_MOUSE:
        default:
            break;
    }
}

/* Derive a direction from the mouse position relative to the entity's centre:
 * whichever axis has the larger delta wins (horizontal ties go horizontal). */
static Direction mouse_click_direction(const Entity *entity) {
    int dx = model.ui.mouse_x - (entity->x + ENTITY_CENTER);
    int dy = model.ui.mouse_y - (entity->y + ENTITY_CENTER);
    if (abs(dx) >= abs(dy))
        return dx > 0 ? DIR_RIGHT : DIR_LEFT;
    return dy > 0 ? DIR_DOWN : DIR_UP;
}

static void try_set_mouse_next_dir(Entity *entity) {
    entity->next_dir = mouse_click_direction(entity);
}

void game_handle_mouse(struct packet *pp) {
    if (!ui_clicked(pp)) return;

    if (mode_is_local_2p()) {
        if (model.settings.mp_pacman_input == INPUT_MOUSE)
            try_set_mouse_next_dir(&model.pacman);
        if (model.settings.mp_blinky_input == INPUT_MOUSE)
            try_set_mouse_next_dir(&model.ghosts[GHOST_BLINKY]);
        return;
    }
    if (mode_is_serial()) {
        if (model.settings.sp_input != INPUT_MOUSE) return;
        Entity *local = model.serial.is_pacman ? &model.pacman : &model.ghosts[GHOST_BLINKY];
        try_set_mouse_next_dir(local);
        return;
    }
    if (model.settings.sp_input == INPUT_MOUSE)
        try_set_mouse_next_dir(&model.pacman);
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
    /* heartbeat during the serial setup screen: announce our role once a second */
    if (model.ui.state == STATE_MP_SETUP && mode_is_serial()) {
        model.animation_tick++;   /* needed for blinking animations on the setup screen */

        /* Heartbeat: announce our role once a second so the peer keeps seeing us. */
        static uint32_t hb = 0;
        if (++hb >= 60) {
            hb = 0;
            serial_send(model.serial.is_pacman ? SERIAL_ROLE_PACMAN : SERIAL_ROLE_GHOST);
        }

        /* Presence timeout: if the peer stops heartbeating (left serial mode or
         * never arrived), drop back to the WAITING state.  150 frames = 2.5 s,
         * comfortably more than the 1 s heartbeat so a dropped byte won't flicker. */
        if (++model.serial.peer_silence > 150 && model.serial.connected) {
            model.serial.connected    = false;
            model.serial.remote_ready = false;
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
        if (model.ghosts[GHOST_BLINKY].eaten) {
            update_eaten_ghost(GHOST_BLINKY);
            update_eaten_ghost(GHOST_BLINKY);
        } else {
            blinky_drive();
        }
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
