#ifndef GAME_H
#define GAME_H

#include <lcom/lcf.h>

typedef enum {
    STATE_MENU,
    STATE_PLAYING,
    STATE_WIN,
    STATE_LOSE
} GameState;

typedef enum {
    DIR_NONE,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

extern GameState current_state;
extern bool exit_game;

void game_init(void);
void game_handle_input(uint8_t scancode);
void game_update(void);
void game_render(void);

#endif
