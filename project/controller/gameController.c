#include "controller.h"
#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"
#include "serial/serial.h"
#include "serial/uart.h"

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
    if (model.multiplayer) {
        apply_input(model.mp_pacman_input, scancode, &model.pacman);
        apply_input(model.mp_blinky_input, scancode, &model.blinky);
    } else if (model.serial_multiplayer) {
        Entity *local = model.serial_is_pacman ? &model.pacman : &model.blinky;
        apply_input(model.sp_input, scancode, local);
    } else {
        apply_input(model.sp_input, scancode, &model.pacman);
    }
    if (scancode == ESC_MAKE) {
        if (model.serial_multiplayer) serial_send(SERIAL_PAUSE);
        model.state = STATE_PAUSED;
        model.pause_selected = 0;
        model.mouse_x = PAUSE_OPT_X + PAUSE_OPT_W / 2;
        model.mouse_y = PAUSE_OPT_Y0 + PAUSE_OPT_H / 2;
    }
}

/*
 * Host-authority serial sync (Pacman machine only, called once per frame).
 *
 * Sends three categories of data:
 *   1. State packet  — score, lives, effect flags and fruit visibility, every frame.
 *   2. Ghost packets — pixel-exact positions of Pacman + the 3 AI ghosts, every frame.
 *   3. Event signals — one-shot bytes for things that aren't carried as state
 *                      (life lost → reposition, blinky eaten, win/lose).
 *
 * The Ghost machine never runs collision detection or fruit-eating logic; it
 * relies entirely on these updates to keep its model in sync.  Fruit visibility
 * is sent by level (a bitmask every frame) instead of by event, so a dropped
 * byte self-heals on the next frame.
 *
 * The pre-update snapshot captures the tile under Pacman BEFORE model_game_update
 * runs, so we can detect (and send) a map change that happens this frame.
 */
typedef struct {
    int  lives;
    int  pac_row, pac_col;
    char map_tile;
} PreUpdateSnapshot;

static PreUpdateSnapshot snapshot_before(void) {
    PreUpdateSnapshot s;
    s.lives    = model.lives;
    s.pac_col  = pixel_to_col(model.pacman.x + 8);
    s.pac_row  = pixel_to_row(model.pacman.y + 8);
    s.map_tile = model_get_tile(s.pac_row, s.pac_col);
    return s;
}

static void serial_send_u16(uint16_t v) {
    serial_send((uint8_t)(v >> 8));
    serial_send((uint8_t)(v & 0xFF));
}

/* header's low nibble carries the direction; payload is x_hi x_lo y_hi y_lo */
static void serial_send_entity(uint8_t header, const Entity *e) {
    serial_send((uint8_t)(header | e->dir));
    serial_send_u16((uint16_t) e->x);
    serial_send_u16((uint16_t) e->y);
}

static void serial_send_host_frame(PreUpdateSnapshot before) {
    /* 1. State packet — 5-byte payload: score(2), lives(1), flags(1), fruit_vis(1) */
    uint8_t flags = (model.ghosts_scared       ? 0x01 : 0)
                  | (model.scatter_mode        ? 0x02 : 0)
                  | (model.speed_boost         ? 0x04 : 0)
                  | (model.freeze_active       ? 0x08 : 0)
                  | (model.wall_break          ? 0x10 : 0)
                  | (model.invisibility_active ? 0x20 : 0);
    uint8_t fruit_vis = (model.cherry_active     ? 0x01 : 0)
                      | (model.strawberry_active ? 0x02 : 0)
                      | (model.apple_active      ? 0x04 : 0)
                      | (model.melon_active      ? 0x08 : 0)
                      | (model.invis_active      ? 0x10 : 0);
    serial_send(SERIAL_STATE);
    serial_send_u16((uint16_t) model.score);
    serial_send((uint8_t) model.lives);
    serial_send(flags);
    serial_send(fruit_vis);

    /* 2. Pacman + AI ghost positions (4-byte payload each) */
    const Entity  *ai[4]  = { &model.pacman, &model.pinky, &model.inky, &model.clyde };
    const uint8_t  hdr[4] = { SERIAL_PACMAN_POS, SERIAL_GHOST_PINKY, SERIAL_GHOST_INKY, SERIAL_GHOST_CLYDE };
    for (int i = 0; i < 4; i++)
        serial_send_entity(hdr[i], ai[i]);

    /* 3. Map delta — 3-byte payload: row, col, new tile (only when it changed) */
    char tile_after = model_get_tile(before.pac_row, before.pac_col);
    if (tile_after != before.map_tile) {
        serial_send(SERIAL_MAP_DELTA);
        serial_send((uint8_t) before.pac_row);
        serial_send((uint8_t) before.pac_col);
        serial_send((uint8_t) tile_after);
    }

    /* 4. Event signals — only for things not carried as state every frame.
     * (Fruit pickups are no longer sent: the effect rides in flags and the
     *  sprite in fruit_vis, both by level.) */
    if (model.lives < before.lives && model.lives > 0)    serial_send(SERIAL_LIFE_LOST);
    if (model.blinky_eaten) { serial_send(SERIAL_BLINKY_EATEN); model.blinky_eaten = false; }
    if (model.state == STATE_WIN)                          serial_send(SERIAL_WIN);
    if (model.state == STATE_LOSE)                         serial_send(SERIAL_LOSE);
}

void controller_update_game(void) {
    /* heartbeat durante o ecrã de setup serial: anuncia o role a cada segundo */
    if (model.state == STATE_MP_SETUP && model.serial_multiplayer) {
        static uint32_t hb = 0;
        if (++hb >= 60) {
            hb = 0;
            serial_send(model.serial_is_pacman ? SERIAL_ROLE_PACMAN : SERIAL_ROLE_GHOST);
        }
    }

    if (model.state != STATE_PLAYING) return;

    /* The Ghost machine simulates only Blinky.  It skips the Pacman update (its
     * position arrives over serial) — just bumping animation_tick so sprites
     * animate — and the host-frame snapshot, which it never uses.  It still runs
     * ghost_update_all (Blinky) and model_game_update (cosmetic effect timers),
     * then ships Blinky's position to the host. */
    if (model_is_serial_client()) {
        model.animation_tick++;
        ghost_update_all();
        model_game_update();
        serial_send_entity(SERIAL_BLINKY_POS, &model.blinky);
        return;
    }

    pacman_update();
    if (model.speed_boost)
        pacman_update();

    ghost_update_all();

    PreUpdateSnapshot before = snapshot_before();
    model_game_update();

    if (model.serial_multiplayer)   /* host (serial_is_pacman) */
        serial_send_host_frame(before);
}
