#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <lcom/lcf.h>

extern bool exit_game;
extern int pause_selected;

void controller_handle_kbd(uint8_t scancode);
void controller_handle_mouse(struct packet *pp);
void controller_update_game(void);

#endif
