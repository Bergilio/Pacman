#ifndef SETTINGS_H
#define SETTINGS_H

#include <lcom/lcf.h>

typedef enum {
    INPUT_WASD = 0,
    INPUT_ARROWS,
    INPUT_MOUSE,
    INPUT_SCHEME_COUNT
} InputScheme;

/* User preferences — control schemes for each game mode. */
typedef struct {
    InputScheme sp_input;
    InputScheme mp_pacman_input;
    InputScheme mp_blinky_input;
} SettingsState;

#endif
