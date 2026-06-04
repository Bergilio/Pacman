#ifndef SERIAL_MODEL_H
#define SERIAL_MODEL_H

#include <lcom/lcf.h>

/*
 * Serial session state — all fields that belong to the network/serial layer.
 * Defined here so serialModel.h can be included by model.h without a circular
 * dependency (same pattern as effects.h and fruits.h).
 */
typedef struct {
    bool     is_pacman;
    bool     connected;
    bool     remote_is_pacman;
    bool     remote_rematch;
    bool     blinky_eaten;           /* protocol artefact: host ate scared Blinky */
    uint32_t blinky_eat_cooldown;
    bool     local_ready;            /* local player confirmed role+controls with Enter */
    bool     remote_ready;           /* peer sent SERIAL_READY */
    uint32_t peer_silence;           /* frames since last byte from peer; presence timeout */
} SerialState;

/*
 * Serial session lifecycle:
 *   serial_state_init()        — full reset; called once by model_init.
 *   serial_state_disconnect()  — leave serial mode; called when going to menu.
 *   serial_state_start_game()  — reset protocol artefacts on each game start.
 */
void serial_state_init(void);
void serial_state_disconnect(void);
void serial_state_start_game(void);

#endif
