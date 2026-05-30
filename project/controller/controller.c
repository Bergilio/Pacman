#include "controller.h"
#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"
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
    }
}

/*
 * Multi-byte packet parser for host-authority data.
 *
 * Both SERIAL_STATE and ghost-position packets share the same 4-byte payload
 * buffer.  ghost_sync_id distinguishes them:
 *   0        → SERIAL_STATE packet  (score, lives, flags)
 *   1/2/3    → ghost position packet for Pinky/Inky/Clyde
 *
 * IMPORTANT: payload bytes are consumed BEFORE the switch-case below so that
 * bytes whose values happen to match protocol letters (e.g. 'E'=PAUSE) are
 * not misinterpreted mid-packet.
 */
static uint8_t   ghost_sync_state = 0;  /* 0=idle, 1-4=collecting payload bytes */
static uint8_t   ghost_sync_id    = 0;  /* packet type: 0=state, 1-3=ghost id   */
static Direction ghost_sync_dir   = DIR_NONE;
static uint8_t   ghost_sync_buf[4];

void controller_handle_serial(uint8_t byte) {
    if (model.state == STATE_MP_SETUP && model.serial_multiplayer) {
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
    else if (model.serial_multiplayer) {
        /* Payload bytes of a multi-byte packet must be consumed before the
         * switch-case can misinterpret them as protocol commands. */
        if (ghost_sync_state >= 1 && ghost_sync_state <= 4 && model.state == STATE_PLAYING) {
            ghost_sync_buf[ghost_sync_state - 1] = byte;
            if (++ghost_sync_state == 5) {
                if (ghost_sync_id == 7) {
                    model_set_tile(ghost_sync_buf[0], ghost_sync_buf[1], (char) ghost_sync_buf[2]);
                } else if (ghost_sync_id == 0) {
                    model.score = (ghost_sync_buf[0] << 8) | ghost_sync_buf[1];
                    model.lives = ghost_sync_buf[2];
                    bool new_scared = (ghost_sync_buf[3] & 0x01) != 0;
                    if (new_scared && !model.ghosts_scared) model.scared_timer = 0;
                    model.ghosts_scared       = new_scared;
                    model.scatter_mode        = (ghost_sync_buf[3] & 0x02) != 0;
                    model.speed_boost         = (ghost_sync_buf[3] & 0x04) != 0;
                    model.freeze_active       = (ghost_sync_buf[3] & 0x08) != 0;
                    model.wall_break          = (ghost_sync_buf[3] & 0x10) != 0;
                    model.invisibility_active = (ghost_sync_buf[3] & 0x20) != 0;
                } else {
                    int16_t x = (int16_t)((ghost_sync_buf[0] << 8) | ghost_sync_buf[1]);
                    int16_t y = (int16_t)((ghost_sync_buf[2] << 8) | ghost_sync_buf[3]);
                    Entity *g = (ghost_sync_id == 1) ? &model.pinky  :
                                (ghost_sync_id == 2) ? &model.inky   :
                                (ghost_sync_id == 3) ? &model.clyde  :
                                (ghost_sync_id == 4) ? &model.pacman : &model.blinky;
                    g->x = x; g->y = y; g->dir = ghost_sync_dir;
                }
                ghost_sync_state = 0;
            }
            return;
        }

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
            case SERIAL_FRUIT_CHERRY:
                model.cherry_active = false; model.cherry_used = true;
                model.speed_boost = true;    model.speed_timer = 0;
                break;
            case SERIAL_FRUIT_STRAWBERRY:
                model.strawberry_active = false; model.strawberry_used = true;
                model.freeze_active = true;      model.freeze_timer = 0;
                break;
            case SERIAL_FRUIT_APPLE:
                model.apple_active = false; model.apple_used = true;
                model.life_gained = true;   model.life_timer = 0;
                break;
            case SERIAL_FRUIT_MELON:
                model.melon_active = false; model.melon_used = true;
                model.wall_break = true;    model.wall_break_timer = 0;
                break;
            case SERIAL_FRUIT_INVIS:
                model.invis_active = false;       model.invis_used = true;
                model.invisibility_active = true; model.invis_timer = 0;
                model.scatter_mode = true;        model.mode_timer = 0;
                break;
            case SERIAL_WIN:       model.state = STATE_WIN;  break;
            case SERIAL_LOSE:      model.state = STATE_LOSE; break;
            default:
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
                    uint8_t hi = (byte >> 4) & 0x0F;
                    uint8_t lo = byte & 0x0F;
                    if (((hi >= 1 && hi <= 4) || hi == 6) && lo <= DIR_RIGHT) {
                        ghost_sync_id    = hi;
                        ghost_sync_dir   = (Direction) lo;
                        ghost_sync_state = 1;
                    } else if (byte <= DIR_RIGHT) {
                        Direction dir = (Direction) byte;
                        if (model.serial_is_pacman) model.blinky.next_dir = dir;
                        else                        model.pacman.next_dir  = dir;
                    }
                }
                break;
        }
    }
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
        default: break;
    }

    model.mouse_lb_prev = pp->lb;
}
