#ifndef MOUSE_H
#define MOUSE_H

#include <lcom/lcf.h>

int (mouse_subscribe_int)(uint8_t *bit_no);

int (mouse_unsubscribe_int)();

void (mouse_ih)();

bool mouse_packet_ready();

void mouse_get_packet(struct packet *pp);

int (mouse_disable_data_report)();

int (mouse_enable_data_report)();

void parse_packet(uint8_t bytes[3], struct packet *pp);

#endif
