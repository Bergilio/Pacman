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
#define UART_LCR_8BIT   0x03  /* 8 data bits, no parity, 1 stop bit */
#define UART_LCR_DLAB   0x80  /* enable access to baud rate divisors */

/* IER bits */
#define UART_IER_RX     0x01  /* enable received-data interrupt */

/* IIR bits */
#define UART_IIR_NOINT  0x01  /* bit 0 = 1 means NO interrupt pending */
#define UART_IIR_ID     0x0E  /* bits 3:1 = interrupt cause */
#define UART_IIR_RX     0x04  /* received data available */
#define UART_IIR_TIMEOUT 0x0C /* character timeout (FIFO) */

/* LSR bits */
#define UART_LSR_RX_RDY 0x01  /* received byte ready to read */
#define UART_LSR_TX_RDY 0x20  /* THR empty — safe to write */

/* FCR: enable FIFO + clear both buffers on init */
#define UART_FCR_INIT   0x07

/* Baud rate 115200 → divisor = 1 (115200 / 115200) */
#define UART_BAUD_DLL   0x01
#define UART_BAUD_DLM   0x00

/* Protocol bytes — all > DIR_RIGHT(4) so no clash with direction values */
#define SERIAL_ROLE_PACMAN  'P'   /* 0x50 — heartbeat: I am Pacman      */
#define SERIAL_ROLE_GHOST   'G'   /* 0x47 — heartbeat: I am Ghost       */
#define SERIAL_START        'S'   /* 0x53 — start game                  */
#define SERIAL_PAUSE        'E'   /* 0x45 — pause game                  */
#define SERIAL_RESUME       'U'   /* 0x55 — resume game                 */
#define SERIAL_RESTART      'T'   /* 0x54 — restart game                */
#define SERIAL_MENU         'M'   /* 0x4D — exit to menu                */
#define SERIAL_WIN          'W'   /* 0x57 — game won                    */
#define SERIAL_LOSE         'L'   /* 0x4C — game lost                   */

#endif
