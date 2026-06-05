#ifndef CONTROLLER_INTERNAL_H
#define CONTROLLER_INTERNAL_H

#include <lcom/lcf.h>
#include "view/layout.h"
#include "model/serialModel.h"

void ui_enter_menu(void);
void ui_enter_paused(void);
void ui_enter_playing(void);
void ui_enter_settings(void);
void ui_enter_mp_setup(void);
void ui_enter_wait_rematch(void);
void ui_enter_win(void);
void ui_enter_lose(void);
void ui_enter_leaderboard(void);

/* Shared menu-list widget helpers (defined in controller.c). */
int  ui_list_hit(int opt_x, int opt_w, int base_y, int gap, int opt_h, int count);
void ui_clamp_panel(int x, int y, int w, int h);
bool ui_clicked(const struct packet *pp);
int  ui_nav(int sel, int delta, int count);

void menu_handle_kbd(uint8_t scancode);
void menu_handle_mouse(struct packet *pp);

void pause_handle_kbd(uint8_t scancode);
void pause_handle_mouse(struct packet *pp);

void settings_handle_kbd(uint8_t scancode);
void settings_handle_mouse(struct packet *pp);

void game_handle_kbd(uint8_t scancode);
void game_handle_mouse(struct packet *pp);

void endscreen_handle_kbd(uint8_t scancode);
void endscreen_handle_mouse(struct packet *pp);

void wait_rematch_handle_kbd(uint8_t scancode);
void wait_rematch_handle_mouse(struct packet *pp);

void mp_setup_handle_kbd(uint8_t scancode);
void mp_setup_handle_mouse(struct packet *pp);

void leaderboard_handle_kbd(uint8_t scancode);
void leaderboard_handle_mouse(struct packet *pp);

#endif
