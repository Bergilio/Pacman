#include "controllerInternal.h"
#include "controller.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"

static void activate_menu_option(void) {
    switch (model.ui.menu_selected) {
        case MENU_SINGLEPLAYER:
            model.multiplayer = false;
            model_start_game();            
            break;
        case MENU_MULTIPLAYER:
            model.multiplayer = true;
            model.serial.multiplayer = false;
            ui_enter_mp_setup();
            break;
        case MENU_SERIAL:
            serial_state_init();
            model.serial.multiplayer = true;
            model.multiplayer = false;
            ui_enter_mp_setup();
            break;
        case MENU_SETTINGS:
            ui_enter_settings(); 
            break;
        case MENU_EXIT:         
            exit_game = true;              
            break;
        default:                                               
            break;
    }
}

void menu_handle_kbd(uint8_t scancode) {
    switch (scancode) {
        case W_MAKE:
        case UP_MAKE:
            if (model.ui.menu_selected > 0) model.ui.menu_selected--;
            break;
        case S_MAKE:
        case DOWN_MAKE:
            if (model.ui.menu_selected < MENU_OPTION_COUNT - 1) model.ui.menu_selected++;
            break;
        case ENTER_MAKE:
            activate_menu_option();
            break;
        case ESC_MAKE:
            exit_game = true;
            break;
        default: break;
    }
}

void menu_handle_mouse(struct packet *pp) {
    if (model.ui.mouse_x >= MENU_OPT_X && model.ui.mouse_x < MENU_OPT_X + MENU_OPT_W) {
        for (int i = 0; i < MENU_OPTION_COUNT; i++) {
            int y = MENU_OPT_Y0 + i * MENU_OPT_GAP;
            if (model.ui.mouse_y >= y && model.ui.mouse_y < y + MENU_OPT_H) {
                model.ui.menu_selected = (MenuOption) i;
                break;
            }
        }
    }
    if (pp->lb && !model.ui.mouse_lb_prev)
        activate_menu_option();
}
