#include "model.h"
#include "sprites/map.h"
#include <string.h>

GameModel model;

void model_init(void) {
    model.ui.state = STATE_MENU;
    model.ui.menu_selected = MENU_SINGLEPLAYER;
    model.ui.pause_selected = 0;
    model.ui.mouse_x = SCREEN_W / 2;
    model.ui.mouse_y = SCREEN_H / 2;
    model.ui.mouse_lb_prev = false;
    model.settings.sp_input = INPUT_WASD;
    model.settings.mp_pacman_input = INPUT_WASD;
    model.settings.mp_blinky_input = INPUT_ARROWS;
    model.multiplayer = false;
    model.ui.mp_setup_cursor = 0;
    serial_state_init();
    model.ui.end_selected = 0;
    effects_clear_all();
    fruits_clear_all();
    model.animation_tick = 0;
    model.score = 0;
    model.lives = 3;
    model_reset_positions();
    memcpy(model.map, initial_map, sizeof(initial_map));
}

void model_start_game(void) {
    model.ui.state = STATE_PLAYING;
    model.animation_tick = 0;
    model.ghost_ai.release_timer = 0;
    model.ghost_ai.scatter_mode = true;
    model.ghost_ai.mode_timer = 0;
    model.score = 0;
    model.lives = 3;
    effects_clear_all();
    fruits_clear_all();
    serial_state_start_game();
    model.ui.end_selected = 0;
    model_reset_positions();
    memcpy(model.map, initial_map, sizeof(initial_map));

}

void model_reset_positions(void) {
    model.pacman.x = col_to_pixel(13) + 8;
    model.pacman.y = row_to_pixel(25);
    model.pacman.dir = DIR_NONE;
    model.pacman.next_dir = DIR_NONE;
    model.pacman.last_dir = DIR_RIGHT;

    model.blinky.x = col_to_pixel(13) + 8;
    model.blinky.y = row_to_pixel(13);
    if(model.multiplayer || model.serial.multiplayer){
        model.blinky.dir = DIR_NONE;
        model.blinky.next_dir = DIR_NONE;
        model.blinky.last_dir = DIR_RIGHT;
    }
    else{
        model.blinky.dir = DIR_LEFT;
        model.blinky.last_dir = DIR_LEFT;
    }

    model.pinky.x = col_to_pixel(13) + 8;
    model.pinky.y = row_to_pixel(16);
    model.pinky.dir = DIR_UP;
    model.pinky.last_dir = DIR_UP;

    model.inky.x = col_to_pixel(11) + 8;
    model.inky.y = row_to_pixel(16);
    model.inky.dir = DIR_UP;
    model.inky.last_dir = DIR_UP;

    model.clyde.x = col_to_pixel(15) + 8;
    model.clyde.y = row_to_pixel(16);
    model.clyde.dir = DIR_UP;
    model.clyde.last_dir = DIR_UP;

    effect_stop(EFF_SCARED);
    model.ghost_ai.release_timer = 0;
    model.ghost_ai.scatter_mode = true;
    model.ghost_ai.mode_timer = 0;
}
