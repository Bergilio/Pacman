#ifndef MENU_H
#define MENU_H

#include <stdint.h>

typedef enum {
    MENU_OPTION_RESUME = 0,
    MENU_OPTION_RESTART,
    MENU_OPTION_EXIT,
    MENU_OPTION_COUNT
} PauseMenuOption;

void menu_draw_pause(int selected_option);

#endif
