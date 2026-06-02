#include "model.h"

void serial_state_init(void) {
    model.serial.multiplayer      = false;
    model.serial.is_pacman        = true;
    model.serial.connected        = false;
    model.serial.remote_is_pacman = false;
    model.serial.remote_rematch   = false;
    model.serial.blinky_eaten     = false;
    model.serial.blinky_eat_cooldown = 0;
}

/* Leave serial mode: clear session flags so the next menu visit starts fresh. */
void serial_state_disconnect(void) {
    model.serial.multiplayer    = false;
    model.serial.connected      = false;
    model.serial.remote_rematch = false;
}

/* Reset only the per-game protocol artefacts (role and connection survive). */
void serial_state_start_game(void) {
    model.serial.remote_rematch      = false;
    model.serial.blinky_eaten        = false;
    model.serial.blinky_eat_cooldown = 0;
}
