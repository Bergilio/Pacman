#include "model.h"
#include "sprites/map.h"
#include <string.h>

GameModel model;

void model_init(void) {
    model.state = STATE_MENU;
    model.menu_selected = MENU_SINGLEPLAYER;
    model.pause_selected = 0;
    model.mouse_x = SCREEN_W / 2;
    model.mouse_y = SCREEN_H / 2;
    model.mouse_lb_prev = false;
    model.sp_input = INPUT_WASD;
    model.mp_pacman_input = INPUT_WASD;
    model.mp_blinky_input = INPUT_ARROWS;
    model.multiplayer = false;
    model.mp_setup_cursor = 0;
    model.serial_multiplayer = false;
    model.serial_is_pacman = true;
    model.serial_connected = false;
    model.serial_remote_is_pacman = false;
    model.serial_remote_rematch = false;
    model.end_selected = 0;
    model.galaxian_active = false;
    model.galaxian_used = false;
    model.invisibility_active = false;
    model.invis_timer = 0;
    model.animation_tick = 0;
    model.score = 0;
    model.lives = 3;
    model_reset_positions();
    memcpy(model.map, initial_map, sizeof(initial_map));
}

void model_start_game(void) {
    model.state = STATE_PLAYING;
    model.animation_tick = 0;
    model.ghost_release_timer = 0;
    model.scatter_mode = true;
    model.mode_timer = 0;
    model.score = 0;
    model.lives = 3;
    model.cherry_active = false;
    model.cherry_used = false;
    model.speed_boost = false;
    model.speed_timer = 0;
    model.strawberry_active = false;
    model.strawberry_used = false;
    model.freeze_active = false;
    model.freeze_timer = 0;
    model.apple_active = false;
    model.apple_used = false;
    model.melon_active = false;
    model.melon_used = false;
    model.wall_break = false;
    model.wall_break_timer = 0;
    model.life_gained = false;
    model.life_timer = 0;
    model.galaxian_active = false;
    model.galaxian_used = false;
    model.invisibility_active = false;
    model.invis_timer = 0;
    model.blinky_eaten = false;
    model.blinky_eat_cooldown = 0;
    model.serial_remote_rematch = false;
    model.end_selected = 0;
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
    if(model.multiplayer || model.serial_multiplayer){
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

    model.ghosts_scared = false;
    model.scared_timer = 0;
    model.ghost_release_timer = 0;
    model.scatter_mode = true;
    model.mode_timer = 0;
}
