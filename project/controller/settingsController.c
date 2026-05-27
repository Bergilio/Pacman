#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"

void settings_handle_kbd(uint8_t scancode) {
    switch (scancode) {
        case LEFT_MAKE:
        case A_MAKE:     model.use_arrows = false;  break;
        case RIGHT_MAKE:
        case D_MAKE:     model.use_arrows = true;   break;
        case ESC_MAKE:
        case ENTER_MAKE: model.state = STATE_MENU;  break;
        default: break;
    }
}

void settings_handle_mouse(struct packet *pp) {
    (void) pp;
    if (model.mouse_y >= SETTINGS_BTN_Y && model.mouse_y < SETTINGS_BTN_Y + SETTINGS_BTN_H) {
        if (model.mouse_x >= SETTINGS_WASD_X && model.mouse_x < SETTINGS_WASD_X + SETTINGS_BTN_W)
            model.use_arrows = false;
        else if (model.mouse_x >= SETTINGS_ARR_X && model.mouse_x < SETTINGS_ARR_X + SETTINGS_BTN_W)
            model.use_arrows = true;
    }
}
