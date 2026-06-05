/**
 * @file leaderboardController.c
 * @brief Leaderboard-screen input: any confirm/back key or click returns to the menu.
 */
#include "controllerInternal.h"
#include "keys.h"

void leaderboard_handle_kbd(uint8_t scancode) {
    if (scancode == ESC_MAKE || scancode == ENTER_MAKE)
        ui_enter_menu();
}

void leaderboard_handle_mouse(struct packet *pp) {
    if (ui_clicked(pp))
        ui_enter_menu();
}
