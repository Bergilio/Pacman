#ifndef UI_H
#define UI_H

#include <lcom/lcf.h>

/**
 * @file ui.h
 * @brief UI/navigation state: the active screen and per-screen selections.
 */

/** @brief The active screen; the controller dispatches input/rendering on this. */
typedef enum {
    STATE_MENU,           /**< Main menu. */
    STATE_PLAYING,        /**< In-game. */
    STATE_PAUSED,         /**< Pause overlay. */
    STATE_SETTINGS,       /**< Settings screen. */
    STATE_WIN,            /**< Win end-screen. */
    STATE_LOSE,           /**< Lose end-screen. */
    STATE_MP_SETUP,       /**< Serial multiplayer setup/handshake. */
    STATE_WAIT_REMATCH,   /**< Waiting for the peer to accept a rematch. */
    STATE_LEADERBOARD     /**< Leaderboard screen. */
} GameState;

/** @brief Main-menu options, in display order. */
typedef enum {
    MENU_SINGLEPLAYER = 0,
    MENU_MULTIPLAYER,
    MENU_SERIAL,
    MENU_SETTINGS,
    MENU_LEADERBOARD,
    MENU_EXIT,
    MENU_OPTION_COUNT
} MenuOption;

/** @brief Pause-menu options, in display order. */
typedef enum {
    PAUSE_MENU_OPTION_RESUME = 0,
    PAUSE_MENU_OPTION_RESTART,
    PAUSE_MENU_OPTION_EXIT,
    PAUSE_MENU_OPTION_COUNT
} PauseMenuOption;

/** @brief End-screen (win/lose) options, in display order. */
typedef enum {
    END_OPT_PLAY_AGAIN = 0,
    END_OPT_MENU,
    END_OPT_COUNT
} EndOption;

/** @brief All UI/navigation state — which screen is active, what's selected, cursor. */
typedef struct {
    GameState       state;             /**< The active screen. */
    MenuOption      menu_selected;     /**< Highlighted main-menu option. */
    PauseMenuOption pause_selected;    /**< Highlighted pause-menu option. */
    EndOption       end_selected;      /**< Highlighted end-screen option. */
    int             mp_setup_cursor;   /**< 0 or 1, row in the mp-setup grid. */
    int16_t         mouse_x, mouse_y;  /**< Current cursor position (pixels). */
    bool            mouse_lb_prev;     /**< Left button state last frame, for edge detection. */
} UiState;

#endif
