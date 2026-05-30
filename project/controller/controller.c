#include "controller.h"
#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"
#include "serial/serial.h"
#include "serial/uart.h"

bool exit_game = false;

void controller_handle_kbd(uint8_t scancode) {
    switch (model.state) {
        case STATE_PLAYING:  game_handle_kbd(scancode);     break;
        case STATE_MENU:     menu_handle_kbd(scancode);      break;
        case STATE_PAUSED:   pause_handle_kbd(scancode);     break;
        case STATE_SETTINGS: settings_handle_kbd(scancode);  break;
        case STATE_WIN:
        case STATE_LOSE:     endscreen_handle_kbd(scancode); break;
        case STATE_MP_SETUP: mp_setup_handle_kbd(scancode);  break;
        case STATE_WAIT_REMATCH: wait_rematch_handle_kbd(scancode); break;
    }
}

/*
 * Multi-byte packet parser for host-authority data.
 * ------------------------------------------------------------------------
 * The host streams several packet types to the Ghost machine.  Each starts
 * with one HEADER byte followed by a fixed PAYLOAD whose length depends on the
 * packet type.  The header is recognised in handle_command_byte() below; it
 * sets ghost_sync_id and arms the collector (ghost_sync_state = 1).  The next
 * `payload_len(id)` bytes are then buffered here, and apply_sync_packet()
 * decodes them once the payload is complete.
 *
 *   id 0  STATE  — 5 bytes: score_hi score_lo lives flags fruit_vis
 *                  flags    bit0 scared  bit1 scatter  bit2 speed  bit3 freeze
 *                           bit4 wall_break  bit5 invisible
 *                  fruit_vis bit0 cherry  bit1 strawberry  bit2 apple
 *                            bit3 melon   bit4 invis  (1 = sprite visible)
 *   id 1/2/3/4/6 ENTITY — 4 bytes: x_hi x_lo y_hi y_lo  (Pinky/Inky/Clyde/
 *                  Pacman/Blinky; the direction rode in the header's low nibble)
 *   id 7  MAP    — 3 bytes: row col new_tile  (one changed map cell)
 *
 * Effects and fruit visibility travel as STATE every frame (by level), so a
 * dropped byte self-heals next frame; only true one-shots (life lost, blinky
 * eaten, win/lose) are sent as standalone command bytes.
 *
 * IMPORTANT: payload bytes are consumed BEFORE the switch-case below so that
 * bytes whose values happen to match protocol letters (e.g. 'E'=PAUSE) are
 * not misinterpreted mid-packet.
 */
static uint8_t   ghost_sync_state = 0;  /* 0=idle, 1..len=collecting payload bytes */
static uint8_t   ghost_sync_id    = 0;  /* packet type: 0=state, 7=map, 1-4/6=entity */
static Direction ghost_sync_dir   = DIR_NONE;
static uint8_t   ghost_sync_buf[5];

/* Payload length in bytes for each packet type. */
static uint8_t payload_len(uint8_t id) {
    if (id == 0) return 5;   /* state */
    if (id == 7) return 3;   /* map delta */
    return 4;                /* entity position */
}

/* Apply a completed payload, dispatched by ghost_sync_id. */
static void apply_sync_packet(void) {
    if (ghost_sync_id == 7) {            /* map delta: row, col, new tile */
        model_set_tile(ghost_sync_buf[0], ghost_sync_buf[1], (char) ghost_sync_buf[2]);
    } else if (ghost_sync_id == 0) {     /* state: score, lives, flags, fruit_vis */
        model.score = (ghost_sync_buf[0] << 8) | ghost_sync_buf[1];

        int new_lives = ghost_sync_buf[2];
        if (new_lives > model.lives) {   /* gained a life (apple) → 1UP flash */
            model.life_gained = true;
            model.life_timer  = 0;
        }
        model.lives = new_lives;

        uint8_t flags = ghost_sync_buf[3];
        bool new_scared = (flags & 0x01) != 0;
        if (new_scared && !model.ghosts_scared) model.scared_timer = 0;
        model.ghosts_scared       = new_scared;
        model.scatter_mode        = (flags & 0x02) != 0;
        model.speed_boost         = (flags & 0x04) != 0;
        model.freeze_active       = (flags & 0x08) != 0;
        model.wall_break          = (flags & 0x10) != 0;
        model.invisibility_active = (flags & 0x20) != 0;

        uint8_t fruit_vis = ghost_sync_buf[4];   /* sprite on/off, host-authority */
        model.cherry_active     = (fruit_vis & 0x01) != 0;
        model.strawberry_active = (fruit_vis & 0x02) != 0;
        model.apple_active      = (fruit_vis & 0x04) != 0;
        model.melon_active      = (fruit_vis & 0x08) != 0;
        model.invis_active      = (fruit_vis & 0x10) != 0;
    } else {                             /* entity position: x_hi x_lo y_hi y_lo */
        int16_t x = (int16_t)((ghost_sync_buf[0] << 8) | ghost_sync_buf[1]);
        int16_t y = (int16_t)((ghost_sync_buf[2] << 8) | ghost_sync_buf[3]);
        Entity *g = (ghost_sync_id == 1) ? &model.pinky  :
                    (ghost_sync_id == 2) ? &model.inky   :
                    (ghost_sync_id == 3) ? &model.clyde  :
                    (ghost_sync_id == 4) ? &model.pacman : &model.blinky;
        g->x = x; g->y = y; g->dir = ghost_sync_dir;
    }
}

/* Handshake bytes exchanged on the MP setup screen. */
static void handle_setup_byte(uint8_t byte) {
    if (byte == SERIAL_ROLE_PACMAN) {
        model.serial_connected = true;
        model.serial_remote_is_pacman = true;
    } else if (byte == SERIAL_ROLE_GHOST) {
        model.serial_connected = true;
        model.serial_remote_is_pacman = false;
    } else if (byte == SERIAL_START) {
        model_start_game();
    }
}

/* One-byte protocol commands and packet headers (anything not a payload byte). */
static void handle_command_byte(uint8_t byte) {
    switch (byte) {
        case SERIAL_PAUSE:
            if (model.state == STATE_PLAYING) {
                model.state = STATE_PAUSED;
                model.pause_selected = 0;
                model.mouse_x = PAUSE_OPT_X + PAUSE_OPT_W / 2;
                model.mouse_y = PAUSE_OPT_Y0 + PAUSE_OPT_H / 2;
            }
            break;
        case SERIAL_RESUME:
            if (model.state == STATE_PAUSED) model.state = STATE_PLAYING;
            break;
        case SERIAL_RESTART:
            model_start_game();
            break;
        case SERIAL_MENU:
            model.serial_multiplayer = false;
            model.serial_connected   = false;
            model.state = STATE_MENU;
            break;
        case SERIAL_LIFE_LOST:
            model_reset_positions();
            break;
        case SERIAL_BLINKY_EATEN:
            /* Host ate our scared Blinky: send it back to the house so the
             * host (in cooldown) stops seeing the overlap. */
            model.blinky.x = col_to_pixel(13) + 8;
            model.blinky.y = row_to_pixel(13);
            model.blinky.dir = DIR_NONE;
            model.blinky.next_dir = DIR_NONE;
            model.blinky.last_dir = DIR_RIGHT;
            break;
        /* Fruit pickups are no longer events: the effect arrives in the STATE
         * flags and the sprite in the STATE fruit_vis bitmask, both by level. */
        /* Serial is Pacman (host) vs Ghost (client): the host sends its own
         * outcome, so the client — always the Ghost — shows the opposite. */
        case SERIAL_WIN:       model.state = STATE_LOSE; break;
        case SERIAL_LOSE:      model.state = STATE_WIN;  break;
        case SERIAL_REMATCH:
            /* Opponent wants to play again.  If we were already waiting, both
             * sides agree — fire the start so we restart in lockstep. */
            model.serial_remote_rematch = true;
            if (model.state == STATE_WAIT_REMATCH) {
                serial_send(SERIAL_START);
                model_start_game();
            }
            break;
        case SERIAL_START:
            /* Peer kicked off the rematch (ignore if we already restarted). */
            if (model.state != STATE_PLAYING)
                model_start_game();
            break;
        default:
            /* Start collecting a multi-byte packet (only while in-game). */
            if (model.state != STATE_PLAYING) {
                ghost_sync_state = 0;
                break;
            }
            if (byte == SERIAL_STATE) {
                ghost_sync_id    = 0;
                ghost_sync_state = 1;
            } else if (byte == SERIAL_MAP_DELTA) {
                ghost_sync_id    = 7;
                ghost_sync_state = 1;
            } else {
                /* Entity position header: high nibble = id, low nibble = dir */
                uint8_t hi = (byte >> 4) & 0x0F;
                uint8_t lo = byte & 0x0F;
                if (((hi >= 1 && hi <= 4) || hi == 6) && lo <= DIR_RIGHT) {
                    ghost_sync_id    = hi;
                    ghost_sync_dir   = (Direction) lo;
                    ghost_sync_state = 1;
                }
            }
            break;
    }
}

void controller_handle_serial(uint8_t byte) {
    if (model.state == STATE_MP_SETUP && model.serial_multiplayer) {
        handle_setup_byte(byte);
        return;
    }
    if (!model.serial_multiplayer)
        return;

    /* Payload bytes of a multi-byte packet must be consumed before the command
     * dispatch can misinterpret them as protocol commands.  The length depends
     * on the packet type (set when its header arrived). */
    uint8_t plen = payload_len(ghost_sync_id);
    if (ghost_sync_state >= 1 && ghost_sync_state <= plen && model.state == STATE_PLAYING) {
        ghost_sync_buf[ghost_sync_state - 1] = byte;
        if (++ghost_sync_state == plen + 1) {
            apply_sync_packet();
            ghost_sync_state = 0;
        }
        return;
    }

    handle_command_byte(byte);
}

void controller_handle_mouse(struct packet *pp) {
    model.mouse_x += pp->delta_x;
    model.mouse_y -= pp->delta_y;

    if (model.mouse_x < 0)         model.mouse_x = 0;
    if (model.mouse_x >= SCREEN_W) model.mouse_x = SCREEN_W - 1;
    if (model.mouse_y < 0)         model.mouse_y = 0;
    if (model.mouse_y >= SCREEN_H) model.mouse_y = SCREEN_H - 1;

    switch (model.state) {
        case STATE_MENU:     menu_handle_mouse(pp);     break;
        case STATE_PAUSED:   pause_handle_mouse(pp);    break;
        case STATE_SETTINGS: settings_handle_mouse(pp);  break;
        case STATE_MP_SETUP: mp_setup_handle_mouse(pp);  break;
        case STATE_WIN:
        case STATE_LOSE:     endscreen_handle_mouse(pp); break;
        case STATE_WAIT_REMATCH: wait_rematch_handle_mouse(pp); break;
        default: break;
    }

    model.mouse_lb_prev = pp->lb;
}
