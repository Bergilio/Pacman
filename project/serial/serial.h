#ifndef SERIAL_H
#define SERIAL_H

#include <lcom/lcf.h>

int     serial_subscribe_int(uint8_t *bit_no);
int     serial_unsubscribe_int(void);
void    serial_init(void);
void    serial_send(uint8_t byte);
void    serial_ih(void);
bool    serial_has_data(void);
uint8_t serial_get_byte(void);

#endif
