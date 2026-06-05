/**
 * @file endController.c
 * @brief End-screen and waiting-for-rematch input: play again or return to the menu,
 *        coordinating the rematch handshake over serial.
 */
#include "controllerInternal.h"
#include "model/model.h"
#include "keys.h"
#include "serial/serial.h"
#include "serial/uart.h"

/** @brief Return to the main menu; in serial, tell the opponent to leave too. */
static void go_to_menu(void) {
    if (mode_is_serial())
        serial_send(SERIAL_MENU);
    serial_state_disconnect();   /* also drops the mode back to single-player */
    ui_enter_menu();
}

/** @brief Restart the match: solo restarts now; serial negotiates a rematch; local 2P reconfigures. */
static void play_again(void) {
    if (mode_is_serial()) {
        serial_send(SERIAL_REMATCH);
        if (model.serial.remote_rematch) {
            /* opponent already asked — restart together right away */
            serial_send(SERIAL_START);
            model_start_game();
        } else {
            ui_enter_wait_rematch();
        }
    } else if (mode_is_local_2p()) {
        /* local 2-player: back to the setup screen to reconfigure controls */
        ui_enter_mp_setup();
    } else {
        model_start_game();
    }
}

/** @brief Run the highlighted end-screen option (play again or back to menu). */
static void activate_end_option(void) {
    if (model.ui.end_selected == END_OPT_PLAY_AGAIN)
        play_again();
    else
        go_to_menu();
}

void endscreen_handle_kbd(uint8_t scancode) {
    switch (scancode) {
        case W_MAKE:
        case UP_MAKE:
            model.ui.end_selected = (EndOption) ui_nav(model.ui.end_selected, -1, END_OPT_COUNT);
            break;
        case S_MAKE:
        case DOWN_MAKE:
            model.ui.end_selected = (EndOption) ui_nav(model.ui.end_selected, +1, END_OPT_COUNT);
            break;
        case ENTER_MAKE:
            activate_end_option();
            break;
        case ESC_MAKE:
            go_to_menu();
            break;
        default: break;
    }
}

void endscreen_handle_mouse(struct packet *pp) {
    ui_clamp_panel(END_PANEL_X, END_PANEL_Y, END_PANEL_W, END_PANEL_H);

    int hit = ui_list_hit(END_OPT_X, END_OPT_W, END_OPT_Y0, END_OPT_GAP, END_OPT_H, END_OPT_COUNT);
    if (hit >= 0) model.ui.end_selected = (EndOption) hit;
    if (ui_clicked(pp)) activate_end_option();
}

/* Waiting for the opponent to accept a rematch: the only action is to cancel,
 * which drops both machines back to the menu. */
void wait_rematch_handle_kbd(uint8_t scancode) {
    if (scancode == ESC_MAKE || scancode == ENTER_MAKE)
        go_to_menu();
}

void wait_rematch_handle_mouse(struct packet *pp) {
    if (ui_clicked(pp))
        go_to_menu();
}
