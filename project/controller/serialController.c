/**
 * @file serialController.c
 * @brief Serial protocol codec: decodes incoming packets into the model and encodes
 *        the host's per-frame state out to the wire.
 *
 * Multi-byte packet parser for host-authority data.
 * ------------------------------------------------------------------------
 * The host streams several packet types to the Ghost machine.  Each starts
 * with one HEADER byte followed by a fixed PAYLOAD whose length depends on the
 * packet type.  The header is recognised in handle_command_byte(); it sets
 * packet_id and arms the collector (packet_pos = 1).  The next
 * payload_len(id) bytes are buffered, and apply_sync_packet() decodes them once
 * the payload is complete.
 *
 *   id 0  STATE  — 5 bytes: score_hi score_lo lives flags fruit_vis
 *                  flags    bit0 scared  bit1 speed  bit2 freeze
 *                           bit3 wall_break  bit4 invisible
 *                           bit5 pinky_eaten bit6 inky_eaten bit7 clyde_eaten
 *                  fruit_vis bit0 cherry  bit1 strawberry  bit2 apple
 *                            bit3 melon   bit4 galaxian  (1 = sprite visible)
 *   id 1/2/3/4/6 ENTITY — 4 bytes: x_hi x_lo y_hi y_lo  (Pinky/Inky/Clyde/
 *                  Pacman/Blinky).  The header's low nibble carries the direction;
 *                  for Blinky it also carries bit3 = eaten so the host draws eyes.
 *   id 7  MAP    — 3 bytes: row col new_tile  (one changed map cell)
 *
 * Effects and fruit visibility travel as STATE every frame (by level), so a
 * dropped byte self-heals next frame; only true one-shots (life lost, blinky
 * eaten, win/lose) are sent as standalone command bytes.
 *
 * IMPORTANT: payload bytes are consumed BEFORE the command switch so that bytes
 * whose values happen to match protocol letters (e.g. 'E'=PAUSE) are not
 * misinterpreted mid-packet.
 */
#include "serialController.h"
#include "controllerInternal.h"
#include "serial/serial.h"
#include "serial/uart.h"

/* ====================================================================== */
/*  Receive side — decode incoming packets into the model                 */
/* ====================================================================== */

static uint8_t   packet_pos   = 0;     /* 0=idle, 1..len=collecting payload bytes */
static uint8_t   packet_id    = 0;     /* packet type: 0=state, 7=map, 1-4/6=entity */
static Direction packet_dir   = DIR_NONE;
static bool      packet_eaten = false; /* eaten flag carried in Blinky packet's dir nibble bit 3 */
static uint8_t   packet_buf[5];

/**
 * @brief Payload length in bytes for a given packet type id.
 * @param id Packet type (0=state, 7=map delta, otherwise entity position).
 * @return Number of payload bytes that follow the header.
 */
static uint8_t payload_len(uint8_t id) {
    if (id == 0) return 5;   /* state */
    if (id == 7) return 3;   /* map delta */
    return 4;                /* entity position */
}

/**
 * @brief Decode a fully-collected payload into the model, dispatched by packet_id.
 *
 * Handles the three packet families: map delta (id 7), authoritative state (id 0)
 * and entity position (id 1-4/6). State applies effects and ghost-eaten flags by
 * level so a dropped frame self-heals.
 */
static void apply_sync_packet(void) {
    if (packet_id == 7) {            /* map delta: row, col, new tile */
        model_set_tile(packet_buf[0], packet_buf[1], (char) packet_buf[2]);
    } else if (packet_id == 0) {     /* state: score, lives, flags, fruit_vis */
        model.score = (packet_buf[0] << 8) | packet_buf[1];

        int new_lives = packet_buf[2];
        if (new_lives > model.lives)     /* gained a life (apple) → 1UP flash */
            effect_start(EFF_1UP);
        model.lives = new_lives;

        /* Apply the synced effect flags by level (self-healing each frame). */
        uint8_t flags = packet_buf[3];
        bool was_scared = effect_on(EFF_SCARED);
        for (int i = 0; i < EFFECT_COUNT; i++)
            if (effect_table[i].serial_bit)
                effect_set((EffectId) i, (flags & effect_table[i].serial_bit) != 0);
        /* Restart the scared timer on its rising edge so the client's flash and
         * HUD bar line up with the host's. */
        if (effect_on(EFF_SCARED) && !was_scared) effect_start(EFF_SCARED);

        model.ghosts[GHOST_PINKY].eaten  = (flags & (1 << 5)) != 0;
        model.ghosts[GHOST_INKY].eaten   = (flags & (1 << 6)) != 0;
        model.ghosts[GHOST_CLYDE].eaten  = (flags & (1 << 7)) != 0;

        uint8_t fruit_vis = packet_buf[4];   /* sprite on/off, host-authority */
        for (int i = 0; i < FRUIT_COUNT; i++)
            model.fruits[i].active = (fruit_vis & fruit_table[i].serial_bit) != 0;
    } else {                             /* entity position: x_hi x_lo y_hi y_lo */
        int16_t x = (int16_t)((packet_buf[0] << 8) | packet_buf[1]);
        int16_t y = (int16_t)((packet_buf[2] << 8) | packet_buf[3]);
        Entity *g = (packet_id == 1) ? &model.ghosts[GHOST_PINKY]  :
                    (packet_id == 2) ? &model.ghosts[GHOST_INKY]   :
                    (packet_id == 3) ? &model.ghosts[GHOST_CLYDE]  :
                    (packet_id == 4) ? &model.pacman : &model.ghosts[GHOST_BLINKY];
        g->x = x; g->y = y; g->dir = packet_dir;
        if (packet_id == 6) g->eaten = packet_eaten; /* Blinky: sync eaten flag */
    }
}

/**
 * @brief Decode a handshake byte exchanged on the MP setup screen.
 *
 * Tracks peer presence, role announcements and ready state; when both sides are
 * ready it fires SERIAL_START and kicks off the game in lockstep.
 * @param byte The incoming setup-phase byte.
 */
static void handle_setup_byte(uint8_t byte) {
    /* Any byte means the peer is alive — refresh the presence timeout. */
    model.serial.peer_silence = 0;

    if (byte == SERIAL_ROLE_PACMAN || byte == SERIAL_ROLE_GHOST) {
        /* Role announcement: update who the peer is. Does NOT affect ready state —
         * SERIAL_UNREADY is the explicit signal for that. */
        model.serial.connected = true;
        model.serial.remote_is_pacman = (byte == SERIAL_ROLE_PACMAN);
    } else if (byte == SERIAL_READY) {
        model.serial.remote_ready = true;
        if (model.serial.local_ready) {
            serial_send(SERIAL_START);
            model_start_game();
        }
    } else if (byte == SERIAL_UNREADY) {
        model.serial.remote_ready = false;
    } else if (byte == SERIAL_START) {
        model_start_game();
    } else if (byte == SERIAL_MENU) {
        /* Peer left — full reset to clean waiting state, stay in setup. */
        model.serial.connected        = false;
        model.serial.local_ready      = false;
        model.serial.remote_ready     = false;
        model.serial.remote_is_pacman = false;
    }
}

/**
 * @brief Send the client-owned Blinky back to the ghost house with eyes (eaten).
 *
 * On a life lost the host also resets Pacman and the AI ghosts, but those reach us
 * via their position packets — only Blinky is ours to reset, so resetting the rest
 * here would just be overwritten by the next host frame.
 */
static void reset_blinky_home(void) {
    model.ghosts[GHOST_BLINKY].eaten    = true;  /* navigate home with eyes, no teleport */
    model.ghosts[GHOST_BLINKY].dir      = DIR_NONE;
    model.ghosts[GHOST_BLINKY].next_dir = DIR_NONE;
    model.ghosts[GHOST_BLINKY].last_dir = DIR_RIGHT;
}

/**
 * @brief Dispatch a one-byte protocol command, or arm the collector on a packet header.
 *
 * Handles standalone command bytes (pause, menu, life-lost, win/lose, rematch...) and,
 * in the default case, recognises a multi-byte packet header and primes packet_id /
 * packet_pos so the following payload bytes are buffered by serial_sync_handle_byte().
 * @param byte The incoming byte, known not to be mid-payload.
 */
static void handle_command_byte(uint8_t byte) {
    switch (byte) {
        case SERIAL_PAUSE:
            if (model.ui.state == STATE_PLAYING) ui_enter_paused();
            break;
        case SERIAL_RESUME:
            if (model.ui.state == STATE_PAUSED) ui_enter_playing();
            break;
        case SERIAL_RESTART:
            model_start_game();
            break;
        case SERIAL_MENU:
            serial_state_disconnect();
            ui_enter_menu();
            break;
        case SERIAL_LIFE_LOST:    /* Pacman died → teleport Blinky directly, no eye-navigation */
            ghost_send_home(GHOST_BLINKY);
            model.ghosts[GHOST_BLINKY].eaten    = false;
            model.ghosts[GHOST_BLINKY].dir      = DIR_NONE;
            model.ghosts[GHOST_BLINKY].next_dir = DIR_NONE;
            model.ghosts[GHOST_BLINKY].last_dir = DIR_RIGHT;
            break;
        case SERIAL_BLINKY_EATEN: /* host ate our scared Blinky → navigate home with eyes */
            reset_blinky_home();
            break;
        /* Fruit pickups are no longer events: the effect arrives in the STATE
         * flags and the sprite in the STATE fruit_vis bitmask, both by level. */
        /* Serial is Pacman (host) vs Ghost (client): the host sends its own
         * outcome, so the client — always the Ghost — shows the opposite. */
        case SERIAL_WIN:       ui_enter_lose(); break;
        case SERIAL_LOSE:      ui_enter_win();  break;
        case SERIAL_REMATCH:
            /* Opponent wants to play again.  If we were already waiting, both
             * sides agree — fire the start so we restart in lockstep. */
            model.serial.remote_rematch = true;
            if (model.ui.state == STATE_WAIT_REMATCH) {
                serial_send(SERIAL_START);
                model_start_game();
            }
            break;
        case SERIAL_START:
            /* Peer kicked off the rematch (ignore if we already restarted). */
            if (model.ui.state != STATE_PLAYING)
                model_start_game();
            break;
        default:
            /* Start collecting a multi-byte packet (only while in-game). */
            if (model.ui.state != STATE_PLAYING) {
                packet_pos = 0;
                break;
            }
            if (byte == SERIAL_STATE) {
                packet_id  = 0;
                packet_pos = 1;
            } else if (byte == SERIAL_MAP_DELTA) {
                packet_id  = 7;
                packet_pos = 1;
            } else {
                /* Entity position header: high nibble = id, low nibble = dir | (eaten<<3) */
                uint8_t hi  = (byte >> 4) & 0x0F;
                uint8_t lo  = byte & 0x0F;
                Direction d = (Direction)(lo & 0x07);
                if (((hi >= 1 && hi <= 4) || hi == 6) && d <= DIR_RIGHT) {
                    packet_id    = hi;
                    packet_dir   = d;
                    packet_eaten = (lo & 0x08) != 0;
                    packet_pos   = 1;
                }
            }
            break;
    }
}

void serial_sync_handle_byte(uint8_t byte) {
    if (model.ui.state == STATE_MP_SETUP && mode_is_serial()) {
        handle_setup_byte(byte);
        return;
    }
    if (!mode_is_serial())
        return;

    /* Payload bytes of a multi-byte packet must be consumed before the command
     * dispatch can misinterpret them as protocol commands.  The length depends
     * on the packet type (set when its header arrived). */
    uint8_t plen = payload_len(packet_id);
    if (packet_pos >= 1 && packet_pos <= plen && model.ui.state == STATE_PLAYING) {
        packet_buf[packet_pos - 1] = byte;
        if (++packet_pos == plen + 1) {
            apply_sync_packet();
            packet_pos = 0;
        }
        return;
    }

    handle_command_byte(byte);
}

/* ====================================================================== */
/*  Send side — encode the host's game state into packets                 */
/* ====================================================================== */

/**
 * @brief Send a 16-bit value big-endian (high byte first).
 * @param v The value to transmit.
 */
static void serial_send_u16(uint16_t v) {
    serial_send((uint8_t)(v >> 8));
    serial_send((uint8_t)(v & 0xFF));
}

/**
 * @brief Send an entity-position packet: header byte then x, y as big-endian u16s.
 * @param header Packet header whose high nibble is the entity id; the low nibble is
 *               OR-ed with the entity's direction.
 * @param e The entity whose position and direction to transmit.
 */
static void serial_send_entity(uint8_t header, const Entity *e) {
    serial_send((uint8_t)(header | e->dir));
    serial_send_u16((uint16_t) e->x);
    serial_send_u16((uint16_t) e->y);
}

SerialSnapshot serial_sync_snapshot(void) {
    SerialSnapshot s;
    s.lives    = model.lives;
    s.pac_col  = entity_col(&model.pacman);
    s.pac_row  = entity_row(&model.pacman);
    s.map_tile = model_get_tile(s.pac_row, s.pac_col);
    return s;
}

void serial_sync_send_host_frame(SerialSnapshot before) {
    /* 1. State packet — 5-byte payload: score(2), lives(1), flags(1), fruit_vis(1) */
    /* scatter_mode is host-local (not synced), so it's left out and the rest
     * pack down into bits 0-4, freeing bits 5-7 for future effect flags. */
    uint8_t flags = 0;
    for (int i = 0; i < EFFECT_COUNT; i++)
        if (effect_table[i].serial_bit && effect_on((EffectId) i))
            flags |= effect_table[i].serial_bit;
    if (model.ghosts[GHOST_PINKY].eaten)  flags |= (1 << 5);
    if (model.ghosts[GHOST_INKY].eaten)   flags |= (1 << 6);
    if (model.ghosts[GHOST_CLYDE].eaten)  flags |= (1 << 7);
    uint8_t fruit_vis = 0;
    for (int i = 0; i < FRUIT_COUNT; i++)
        if (model.fruits[i].active)
            fruit_vis |= fruit_table[i].serial_bit;
    serial_send(SERIAL_STATE);
    serial_send_u16((uint16_t) model.score);
    serial_send((uint8_t) model.lives);
    serial_send(flags);
    serial_send(fruit_vis);

    /* 2. Pacman + AI ghost positions (4-byte payload each) */
    const Entity  *ai[4]  = { &model.pacman, &model.ghosts[GHOST_PINKY], &model.ghosts[GHOST_INKY], &model.ghosts[GHOST_CLYDE] };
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

    /* 4. Event signals — only for things not carried as state every frame. */
    if (model.lives < before.lives && model.lives > 0)    serial_send(SERIAL_LIFE_LOST);
    if (model.serial.blinky_eaten) { serial_send(SERIAL_BLINKY_EATEN); model.serial.blinky_eaten = false; }
    if (model.pellets_remaining <= 0)                        serial_send(SERIAL_WIN);
    if (model.lives <= 0)                                    serial_send(SERIAL_LOSE);
}

void serial_sync_send_blinky(void) {
    const Entity *b = &model.ghosts[GHOST_BLINKY];
    serial_send((uint8_t)(SERIAL_BLINKY_POS | b->dir | (b->eaten ? 0x08 : 0x00)));
    serial_send_u16((uint16_t) b->x);
    serial_send_u16((uint16_t) b->y);
}
