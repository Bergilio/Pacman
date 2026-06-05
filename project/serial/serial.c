/**
 * @file serial.c
 * @brief UART (COM1) transport: interrupt-driven receive into a ring buffer, blocking send.
 *
 * Received bytes are pushed by serial_ih() into a fixed ring buffer and consumed by
 * the game loop. Transmission busy-waits (bounded) on the THR-empty status bit. See
 * the public API contract in serial.h.
 */
#include "serial.h"
#include "uart.h"

static int     serial_hook_id = COM1_IRQ;

#define RX_BUF_SIZE 64
static uint8_t rx_buf[RX_BUF_SIZE];
static uint8_t rx_head = 0;
static uint8_t rx_tail = 0;

int serial_subscribe_int(uint8_t *bit_no) {
    *bit_no = (uint8_t) serial_hook_id;
    return sys_irqsetpolicy(COM1_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &serial_hook_id);
}

int serial_unsubscribe_int(void) {
    return sys_irqrmpolicy(&serial_hook_id);
}

void serial_init(void) {
    sys_outb(COM1_BASE + UART_IER, 0x00);            /* 1. desliga interrupções enquanto configura   */

    sys_outb(COM1_BASE + UART_LCR, UART_LCR_DLAB);  /* 2. liga DLAB para aceder ao baud rate        */
    sys_outb(COM1_BASE + UART_DLL, UART_BAUD_DLL);  /* 3. escreve divisor LSB (1 para 115200 baud)  */
    sys_outb(COM1_BASE + UART_DLM, UART_BAUD_DLM);  /* 4. escreve divisor MSB (0)                   */

    sys_outb(COM1_BASE + UART_LCR, UART_LCR_8BIT);  /* 5. desliga DLAB + define 8N1                 */
    sys_outb(COM1_BASE + UART_FCR, UART_FCR_INIT);  /* 6. activa FIFO e limpa os buffers            */
    sys_outb(COM1_BASE + UART_IER, UART_IER_RX);    /* 7. activa interrupção de receção             */
}

/* Bounded spin so a stalled link can never hang the game loop forever.  At
 * 115200 baud a byte drains in ~87us, so this is orders of magnitude of slack;
 * if it ever expires the link is dead and we drop the byte instead of blocking. */
#define SERIAL_TX_MAX_SPINS 100000

void serial_send(uint8_t byte) {
    uint32_t lsr;
    for (uint32_t spins = 0; spins < SERIAL_TX_MAX_SPINS; spins++) {
        sys_inb(COM1_BASE + UART_LSR, &lsr);
        if (lsr & UART_LSR_TX_RDY) {
            sys_outb(COM1_BASE + UART_THR, byte);
            return;
        }
    }
}

void serial_ih(void) {
    uint32_t iir, lsr, data;

    sys_inb(COM1_BASE + UART_IIR, &iir);
    if (iir & UART_IIR_NOINT) return;  /* bit 0 = 1 → sem interrupção pendente */

    switch (iir & UART_IIR_ID) {
        case UART_IIR_RX:       /* byte(s) disponíveis no FIFO */
        case UART_IIR_TIMEOUT:  /* FIFO tem bytes mas não chegaram mais */
            sys_inb(COM1_BASE + UART_LSR, &lsr);
            while (lsr & UART_LSR_RX_RDY) {
                sys_inb(COM1_BASE + UART_RBR, &data);
                uint8_t next = (rx_tail + 1) % RX_BUF_SIZE;
                if (next != rx_head) {   /* drop byte if buffer full */
                    rx_buf[rx_tail] = (uint8_t) data;
                    rx_tail = next;
                }
                sys_inb(COM1_BASE + UART_LSR, &lsr);
            }
            break;
        default:
            break;
    }
}

bool serial_has_data(void) {
    return rx_head != rx_tail;
}

uint8_t serial_get_byte(void) {
    uint8_t b = rx_buf[rx_head];
    rx_head = (rx_head + 1) % RX_BUF_SIZE;
    return b;
}
