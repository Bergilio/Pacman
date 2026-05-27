#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"

void endscreen_handle_kbd(uint8_t scancode) {
    if (scancode == ENTER_MAKE || scancode == ESC_MAKE) {
        model.state = STATE_MENU;
        model.menu_selected = MENU_SINGLEPLAYER;
    }
}
