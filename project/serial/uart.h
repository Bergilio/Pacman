#ifndef UART_H
#define UART_H

/* COM1: base address + IRQ */
#define COM1_BASE   0x3F8
#define COM1_IRQ    4

/* Register offsets from base */
#define UART_RBR    0   /* Receive Buffer  (DLAB=0, read)  */
#define UART_THR    0   /* Transmit Hold   (DLAB=0, write) */
#define UART_DLL    0   /* Baud LSB        (DLAB=1)        */
#define UART_IER    1   /* Interrupt Enable(DLAB=0)        */
#define UART_DLM    1   /* Baud MSB        (DLAB=1)        */
#define UART_IIR    2   /* Interrupt ID    (read)          */
#define UART_FCR    2   /* FIFO Control    (write)         */
#define UART_LCR    3   /* Line Control                    */
#define UART_LSR    5   /* Line Status                     */

/* LCR bits */
#define UART_LCR_8BIT   0x03
#define UART_LCR_DLAB   0x80

/* IER bits */
#define UART_IER_RX     0x01

/* IIR bits */
#define UART_IIR_NOINT  0x01
#define UART_IIR_ID     0x0E
#define UART_IIR_RX     0x04
#define UART_IIR_TIMEOUT 0x0C

/* LSR bits */
#define UART_LSR_RX_RDY 0x01
#define UART_LSR_TX_RDY 0x20

/* FCR */
#define UART_FCR_INIT   0x07

/* Baud rate 115200 */
#define UART_BAUD_DLL   0x01
#define UART_BAUD_DLM   0x00

/*
 * Serial protocol — byte value map
 *
 * 0x00-0x04  Direction bytes (DIR_NONE..DIR_RIGHT) — input from either machine
 *
 * 0x05       SERIAL_STATE header — starts a 5-byte packet sent every frame by host:
 *              score_hi | score_lo | lives | flags
 *              flags: bit0=ghosts_scared  bit1=scatter_mode  bit2=speed_boost
 *                     bit3=freeze_active  bit4=wall_break    bit5=invisibility_active
 *
 * 0x06-0x0B  One-byte host events (sent when something happens on Pacman machine):
 *              0x06 SERIAL_LIFE_LOST        — Pacman died, client resets positions
 *              0x07 SERIAL_FRUIT_CHERRY     — speed boost activated
 *              0x08 SERIAL_FRUIT_STRAWBERRY — freeze activated
 *              0x09 SERIAL_FRUIT_APPLE      — extra life (lives already in state packet)
 *              0x0A SERIAL_FRUIT_MELON      — wall break activated
 *              0x0B SERIAL_FRUIT_INVIS      — invisibility activated
 *              0x0D SERIAL_BLINKY_EATEN     — host ate scared Blinky, client resets it to the house
 *
 * 0x10-0x34  Ghost position packets — sent every frame by host, 5 bytes each:
 *              header (high nibble = ghost id 1-3, low nibble = Direction)
 *              x_hi | x_lo | y_hi | y_lo
 *              Pinky=0x1?, Inky=0x2?, Clyde=0x3?
 *
 * 0x45+      Protocol letters (ASCII) — control commands, both machines:
 */
#define SERIAL_STATE            0x05

#define SERIAL_MAP_DELTA        0x0C  /* tile change: row(1) + col(1) + new_value(1) + pad(1) */
#define SERIAL_LIFE_LOST        0x06
#define SERIAL_FRUIT_CHERRY     0x07
#define SERIAL_FRUIT_STRAWBERRY 0x08
#define SERIAL_FRUIT_APPLE      0x09
#define SERIAL_FRUIT_MELON      0x0A
#define SERIAL_FRUIT_INVIS      0x0B
#define SERIAL_BLINKY_EATEN     0x0D

#define SERIAL_BLINKY_POS       0x60  /* id=6 — sent by Ghost machine every frame */
#define SERIAL_PACMAN_POS       0x40  /* id=4 — sent by Pacman machine every frame */
#define SERIAL_GHOST_PINKY      0x10  /* id=1 */
#define SERIAL_GHOST_INKY       0x20  /* id=2 */
#define SERIAL_GHOST_CLYDE      0x30  /* id=3 */

#define SERIAL_ROLE_PACMAN  'P'
#define SERIAL_ROLE_GHOST   'G'
#define SERIAL_START        'S'
#define SERIAL_PAUSE        'E'
#define SERIAL_RESUME       'U'
#define SERIAL_RESTART      'T'
#define SERIAL_MENU         'M'
#define SERIAL_WIN          'W'
#define SERIAL_LOSE         'L'
#define SERIAL_REMATCH      'R'  /* end screen: "play again" request; both → restart */

#endif
