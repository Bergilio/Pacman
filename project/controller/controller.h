#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <lcom/lcf.h>

extern bool exit_game;

void controller_handle_kbd(uint8_t scancode);
void controller_handle_mouse(struct packet *pp);
void controller_handle_serial(uint8_t byte);
void controller_update_game(void);

#endif
