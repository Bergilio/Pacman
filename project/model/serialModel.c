/**
 * @file serialModel.c
 * @brief Lifecycle of the serial session state (SerialState): init, disconnect, per-game reset.
 */
#include "model.h"

void serial_state_init(void) {
    model.serial.is_pacman        = true;
    model.serial.connected        = false;
    model.serial.remote_is_pacman = false;
    model.serial.remote_rematch   = false;
    model.serial.blinky_eaten        = false;
    model.serial.blinky_eat_cooldown = 0;
    model.serial.local_ready         = false;
    model.serial.remote_ready        = false;
    model.serial.peer_silence        = 0;
}

/* Leave serial mode: clear session flags so the next menu visit starts fresh. */
void serial_state_disconnect(void) {
    model.mode                   = MODE_SINGLE;
    model.serial.connected       = false;
    model.serial.remote_rematch  = false;
    model.serial.local_ready     = false;
    model.serial.remote_ready    = false;
}

/* Reset only the per-game protocol artefacts (role and connection survive). */
void serial_state_start_game(void) {
    model.serial.remote_rematch      = false;
    model.serial.blinky_eaten        = false;
    model.serial.blinky_eat_cooldown = 0;
}
