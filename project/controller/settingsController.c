#include "controllerInternal.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"

void settings_handle_kbd(uint8_t scancode) {
    switch (scancode) {
        case LEFT_MAKE:
        case A_MAKE:
            model.settings.sp_input = (InputScheme)(((int)model.settings.sp_input - 1 + INPUT_SCHEME_COUNT) % INPUT_SCHEME_COUNT);
            break;
        case RIGHT_MAKE:
        case D_MAKE:
            model.settings.sp_input = (InputScheme)(((int)model.settings.sp_input + 1) % INPUT_SCHEME_COUNT);
            break;
        case ESC_MAKE:
        case ENTER_MAKE:
            ui_enter_menu();
            break;
        default: break;
    }
}

void settings_handle_mouse(struct packet *pp) {
    if (!(pp->lb && !model.ui.mouse_lb_prev)) return;
    if (model.ui.mouse_y >= GRID_START_Y && model.ui.mouse_y < GRID_START_Y + GRID_BTN_H) {
        for (int s = 0; s < INPUT_SCHEME_COUNT; s++) {
            int bx = GRID_BTNS_X + s * (GRID_BTN_W + GRID_BTN_GAP);
            if (model.ui.mouse_x >= bx && model.ui.mouse_x < bx + GRID_BTN_W)
                model.settings.sp_input = (InputScheme)s;
        }
    }
}
