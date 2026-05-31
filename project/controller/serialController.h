#ifndef SERIAL_CONTROLLER_H
#define SERIAL_CONTROLLER_H

#include <lcom/lcf.h>

/*
 * Serial protocol controller.
 *
 * Bridges the raw UART transport (serial/serial.c) to the game model: it encodes
 * the host's per-frame game state into packets and decodes incoming packets back
 * into the model — the serial analogue of controller_handle_kbd/mouse.  See the
 * parser comment in serialController.c for the wire format.
 */

/* Pre-update state the host captures so it can diff and build a frame's deltas. */
typedef struct {
    int  lives;
    int  pac_row, pac_col;
    char map_tile;
} SerialSnapshot;

/* Receive side: feed one incoming byte to the protocol decoder. */
void serial_sync_handle_byte(uint8_t byte);

/* Send side — host (Pacman machine). */
SerialSnapshot serial_sync_snapshot(void);
void serial_sync_send_host_frame(SerialSnapshot before);

/* Send side — client (Ghost machine): ship Blinky's position. */
void serial_sync_send_blinky(void);

#endif
