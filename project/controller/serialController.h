#ifndef SERIAL_CONTROLLER_H
#define SERIAL_CONTROLLER_H

#include <lcom/lcf.h>

/**
 * @file serialController.h
 * @brief Serial protocol controller: encodes/decodes game state over the UART link.
 *
 * Bridges the raw UART transport (serial/serial.c) to the game model: it encodes the
 * host's per-frame game state into packets and decodes incoming packets back into the
 * model — the serial analogue of controller_handle_kbd/mouse. The two machines are
 * asymmetric: the Pacman machine is the host (full authority, streams state), the Ghost
 * machine is the client (drives only Blinky, receives everything else). See the parser
 * comment in serialController.c for the on-the-wire packet format.
 */

/**
 * @brief Pre-update snapshot the host captures so it can diff against post-update state.
 *
 * Taken before model_game_update() runs, it lets the host emit only deltas: a life-lost
 * event (lives dropped) and a map-tile change (a pellet was eaten under Pacman).
 */
typedef struct {
    int  lives;              /**< Lives before the update — compared to detect a life lost. */
    int  pac_row, pac_col;   /**< Pacman's tile before the update — the cell to diff for a map delta. */
    char map_tile;           /**< Tile value at (pac_row, pac_col) before the update. */
} SerialSnapshot;

/**
 * @brief Receive side: feed one incoming byte to the protocol decoder.
 * @param byte The raw byte read from the UART RX buffer.
 */
void serial_sync_handle_byte(uint8_t byte);

/**
 * @brief Host side: capture the pre-update snapshot used to build this frame's deltas.
 * @return The snapshot to pass to serial_sync_send_host_frame() after the update.
 */
SerialSnapshot serial_sync_snapshot(void);

/**
 * @brief Host side: stream this frame's authoritative state to the client.
 * @param before The snapshot taken by serial_sync_snapshot() before the update ran.
 */
void serial_sync_send_host_frame(SerialSnapshot before);

/**
 * @brief Client side (Ghost machine): ship Blinky's position and eaten flag to the host.
 */
void serial_sync_send_blinky(void);

#endif
