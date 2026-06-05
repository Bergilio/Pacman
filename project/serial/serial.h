#ifndef SERIAL_H
#define SERIAL_H

#include <lcom/lcf.h>

/**
 * @file serial.h
 * @brief UART (COM1) transport layer: interrupt setup, raw byte I/O and an RX ring buffer.
 *
 * This is the lowest serial layer — it moves opaque bytes over the wire and knows
 * nothing about the game protocol. The protocol encoding/decoding lives one layer
 * up in serialController.c. Received bytes are buffered by the interrupt handler and
 * drained by the game loop via serial_has_data() / serial_get_byte().
 */

/**
 * @brief Subscribe to COM1 interrupts in exclusive, kernel-reenable mode.
 * @param bit_no Out-parameter set to the IRQ bit mask position for the interrupt loop.
 * @return 0 on success, non-zero on failure.
 */
int     serial_subscribe_int(uint8_t *bit_no);

/**
 * @brief Unsubscribe from COM1 interrupts.
 * @return 0 on success, non-zero on failure.
 */
int     serial_unsubscribe_int(void);

/**
 * @brief Configure the UART: 115200 baud, 8N1, FIFO enabled, RX interrupts on.
 */
void    serial_init(void);

/**
 * @brief Transmit one byte, busy-waiting (bounded) for the THR to be free.
 * @param byte The byte to send. Dropped silently if the link stalls past the spin cap.
 */
void    serial_send(uint8_t byte);

/**
 * @brief Interrupt handler: drains every ready byte from the RX FIFO into the ring buffer.
 */
void    serial_ih(void);

/**
 * @brief Whether the RX ring buffer holds at least one unread byte.
 * @return true if a byte is available to read.
 */
bool    serial_has_data(void);

/**
 * @brief Pop the oldest byte from the RX ring buffer.
 * @return The dequeued byte. Call only when serial_has_data() is true.
 */
uint8_t serial_get_byte(void);

#endif
