#include "controllerInternal.h"
#include "controller.h"
#include "model/model.h"
#include "mouse&keyboard/i8042.h"

static void activate_menu_option(void) {
    switch (model.menu_selected) {
        case MENU_SINGLEPLAYER:
            model.multiplayer = false;
            model_start_game();            
            break;
        case MENU_MULTIPLAYER:
            model.multiplayer = true;
            model.serial_multiplayer = false;
            model.mp_setup_cursor = 0;
            model.state = STATE_MP_SETUP;
            break;
        case MENU_SERIAL:
            model.serial_multiplayer = true;
            model.multiplayer = false;
            model.serial_is_pacman = true;
            model.serial_connected = false;
            model.mp_setup_cursor = 0;
            model.state = STATE_MP_SETUP;
            break;
        case MENU_SETTINGS:     
            model.state = STATE_SETTINGS; 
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
            if (model.menu_selected > 0) model.menu_selected--;
            break;
        case S_MAKE:
        case DOWN_MAKE:
            if (model.menu_selected < MENU_OPTION_COUNT - 1) model.menu_selected++;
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
    if (model.mouse_x >= MENU_OPT_X && model.mouse_x < MENU_OPT_X + MENU_OPT_W) {
        for (int i = 0; i < MENU_OPTION_COUNT; i++) {
            int y = MENU_OPT_Y0 + i * MENU_OPT_GAP;
            if (model.mouse_y >= y && model.mouse_y < y + MENU_OPT_H) {
                model.menu_selected = (MenuOption) i;
                break;
            }
        }
    }
    if (pp->lb && !model.mouse_lb_prev)
        activate_menu_option();
}
