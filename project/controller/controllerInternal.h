#ifndef CONTROLLER_INTERNAL_H
#define CONTROLLER_INTERNAL_H

#include <lcom/lcf.h>

void menu_handle_kbd(uint8_t scancode);
void menu_handle_mouse(struct packet *pp);

void pause_handle_kbd(uint8_t scancode);
void pause_handle_mouse(struct packet *pp);

void settings_handle_kbd(uint8_t scancode);
void settings_handle_mouse(struct packet *pp);

void game_handle_kbd(uint8_t scancode);

void pacman_update(void);
void ghost_update_all(void);
void blinky_drive(void);

void endscreen_handle_kbd(uint8_t scancode);
void endscreen_handle_mouse(struct packet *pp);

void wait_rematch_handle_kbd(uint8_t scancode);
void wait_rematch_handle_mouse(struct packet *pp);

void mp_setup_handle_kbd(uint8_t scancode);
void mp_setup_handle_mouse(struct packet *pp);

#endif
