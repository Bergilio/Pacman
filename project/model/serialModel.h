#ifndef SERIAL_MODEL_H
#define SERIAL_MODEL_H

#include <lcom/lcf.h>

/**
 * @file serialModel.h
 * @brief Serial session state — all fields belonging to the network/serial layer.
 *
 * Split out so it can be included by model.h without a circular dependency (same
 * pattern as effects.h and fruits.h).
 */

/** @brief Per-session serial state: roles, connection, readiness and protocol artefacts. */
typedef struct {
    bool     is_pacman;              /**< This machine is the Pacman (host). */
    bool     connected;             /**< Peer is present (heartbeat seen). */
    bool     remote_is_pacman;      /**< The peer announced the Pacman role. */
    bool     remote_rematch;        /**< Peer requested a rematch. */
    bool     blinky_eaten;          /**< Protocol artefact: host ate the scared Blinky this frame. */
    uint32_t blinky_eat_cooldown;   /**< Frames Blinky stays un-eatable, bridging the serial round-trip. */
    bool     local_ready;           /**< Local player confirmed role+controls with Enter. */
    bool     remote_ready;          /**< Peer sent SERIAL_READY. */
    uint32_t peer_silence;          /**< Frames since the last byte from the peer; presence timeout. */
} SerialState;

/** @brief Full reset of the serial state; called once by model_init. */
void serial_state_init(void);

/** @brief Leave serial mode and clear the session; called when returning to the menu. */
void serial_state_disconnect(void);

/** @brief Reset per-game protocol artefacts (cooldowns, flags) on each game start. */
void serial_state_start_game(void);

#endif
