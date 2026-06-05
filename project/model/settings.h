#ifndef SETTINGS_H
#define SETTINGS_H

#include <lcom/lcf.h>

/**
 * @file settings.h
 * @brief User-configurable input schemes per game mode.
 */

/** @brief Control scheme a player can be bound to. */
typedef enum {
    INPUT_WASD = 0,      /**< W/A/S/D keys. */
    INPUT_ARROWS,        /**< Arrow keys. */
    INPUT_MOUSE,         /**< Mouse clicks (direction from click position). */
    INPUT_SCHEME_COUNT
} InputScheme;

/** @brief User preferences — the control scheme chosen for each role. */
typedef struct {
    InputScheme sp_input;         /**< Single-player Pacman (also the local serial player). */
    InputScheme mp_pacman_input;  /**< Local 2P: Pacman's scheme. */
    InputScheme mp_blinky_input;  /**< Local 2P: Blinky's scheme. */
} SettingsState;

#endif
