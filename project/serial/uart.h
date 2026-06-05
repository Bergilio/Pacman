#ifndef UART_H
#define UART_H

/**
 * @file uart.h
 * @brief UART (16550) register map plus the game's serial protocol byte definitions.
 *
 * The first half defines the COM1 hardware: register offsets, line/interrupt control
 * bits and the 115200-baud divisor. The second half (the big comment block below the
 * registers) specifies the application protocol — packet headers, the STATE/MAP/ENTITY
 * payloads and the one-byte command codes — shared by both machines.
 */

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
 * Packets = 1 header byte + a fixed payload whose length depends on the type
 * (see the parser in controller.c).  Everything that can be expressed as state
 * travels every frame (by level, self-healing); only true one-shots are events.
 *
 * 0x00-0x04  Direction bytes (DIR_NONE..DIR_RIGHT) — legacy, unused
 *
 * 0x05       SERIAL_STATE — header + 5-byte payload, every frame from host:
 *              score_hi | score_lo | lives | flags | fruit_vis
 *              flags:     bit0=scared bit1=speed bit2=freeze bit3=wall_break
 *                         bit4=invisible bit5=pinky_eaten bit6=inky_eaten bit7=clyde_eaten
 *              fruit_vis: bit0=cherry bit1=strawberry bit2=apple bit3=melon
 *                         bit4=galaxian  (1 = sprite visible on the board)
 *
 * 0x0C       SERIAL_MAP_DELTA — header + 3-byte payload: row | col | new_tile
 *
 * One-byte host events (true one-shots, not carried as state):
 *              0x06 SERIAL_LIFE_LOST    — Pacman died, client resets positions
 *              0x0D SERIAL_BLINKY_EATEN — host ate scared Blinky, client sends it home
 *
 * 0x10-0x60  Entity position packets — header + 4-byte payload x_hi|x_lo|y_hi|y_lo.
 *              header high nibble = id, low nibble = Direction | (eaten<<3).
 *              Pinky=0x1?, Inky=0x2?, Clyde=0x3?, Pacman=0x4? (host), Blinky=0x6? (client)
 *              Blinky's low nibble also carries bit3=eaten so the host can draw eyes.
 *
 * 0x45+      Protocol letters (ASCII) — control commands, both machines.
 */
#define SERIAL_STATE            0x05

#define SERIAL_MAP_DELTA        0x0C  /* tile change: row(1) + col(1) + new_value(1) */
#define SERIAL_LIFE_LOST        0x06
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
#define SERIAL_READY        'Y'  /* setup: local player confirmed role+controls, waiting for peer */
#define SERIAL_UNREADY      'N'  /* setup: local player cancelled their ready confirmation */

#endif
