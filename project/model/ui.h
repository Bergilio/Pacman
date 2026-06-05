#ifndef UI_H
#define UI_H

#include <lcom/lcf.h>

typedef enum {
    STATE_MENU,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_SETTINGS,
    STATE_WIN,
    STATE_LOSE,
    STATE_MP_SETUP,
    STATE_WAIT_REMATCH,
    STATE_LEADERBOARD
} GameState;

typedef enum {
    MENU_SINGLEPLAYER = 0,
    MENU_MULTIPLAYER,
    MENU_SERIAL,
    MENU_SETTINGS,
    MENU_LEADERBOARD,
    MENU_EXIT,
    MENU_OPTION_COUNT
} MenuOption;

typedef enum {
    PAUSE_MENU_OPTION_RESUME = 0,
    PAUSE_MENU_OPTION_RESTART,
    PAUSE_MENU_OPTION_EXIT,
    PAUSE_MENU_OPTION_COUNT
} PauseMenuOption;

typedef enum {
    END_OPT_PLAY_AGAIN = 0,
    END_OPT_MENU,
    END_OPT_COUNT
} EndOption;

/* All UI/navigation state — which screen is active, what's selected, cursor. */
typedef struct {
    GameState       state;
    MenuOption      menu_selected;
    PauseMenuOption pause_selected;
    EndOption       end_selected;
    int             mp_setup_cursor;   /* 0 or 1, row in the mp-setup grid */
    int16_t         mouse_x, mouse_y;
    bool            mouse_lb_prev;
} UiState;

#endif
