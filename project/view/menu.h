#ifndef MENU_H
#define MENU_H

#include <stdint.h>

typedef enum {
    PAUSE_MENU_OPTION_RESUME = 0,
    PAUSE_MENU_OPTION_RESTART,
    PAUSE_MENU_OPTION_EXIT,
    PAUSE_MENU_OPTION_COUNT
} PauseMenuOption;

void menu_draw_pause(int selected_option);

#endif
