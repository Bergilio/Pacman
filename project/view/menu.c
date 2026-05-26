#include "menu.h"
#include "graphics/graphics.h"
#include "model/model.h"


void menu_draw_pause(int selected_option) {
    
    vg_draw_rectangle(80, 100, 200, 180, 0x111111);

    
    uint32_t colors[PAUSE_MENU_OPTION_COUNT];
    colors[PAUSE_MENU_OPTION_RESUME]  = (selected_option == PAUSE_MENU_OPTION_RESUME)  ? 0xFFFF00 : 0xFFFFFF;
    colors[PAUSE_MENU_OPTION_RESTART] = (selected_option == PAUSE_MENU_OPTION_RESTART) ? 0xFFFF00 : 0xFFFFFF;
    colors[PAUSE_MENU_OPTION_EXIT]    = (selected_option == PAUSE_MENU_OPTION_EXIT)    ? 0xFFFF00 : 0xFFFFFF;

    vg_draw_rectangle(130, 115, 100, 12, 0xFFFF00);

    vg_draw_rectangle(130, 145, 100, 10, colors[PAUSE_MENU_OPTION_RESUME]);
    vg_draw_rectangle(130, 165, 100, 10, colors[PAUSE_MENU_OPTION_RESTART]);
    vg_draw_rectangle(130, 185, 100, 10, colors[PAUSE_MENU_OPTION_EXIT]);
}
