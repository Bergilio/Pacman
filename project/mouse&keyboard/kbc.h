#ifndef KBC_H
#define KBC_H

#include <lcom/lcf.h>

extern uint8_t scancode;
extern bool scancode_ready;

int (kbd_subscribe_int)(uint8_t *bit_no);
int (kbd_unsubscribe_int)(void);
void (kbc_ih)(void);
int (kbd_enable_interrupts)(void);

#endif
