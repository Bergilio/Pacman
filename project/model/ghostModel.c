#include "model.h"

bool ghost_is_inside_house(const Entity *ghost) {
    int col = pixel_to_col(ghost->x + 8);
    int row = pixel_to_row(ghost->y + 8);
    return (row >= 14 && row <= 16 && col >= 10 && col <= 17);
}

void ghost_move_towards(Entity *ghost, int target_row, int target_col, bool allow_ghost_door) {
    static const Direction dirs[4] = { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT };

    if (!entity_is_at_decision_point(ghost)) {
        entity_update_position(ghost);
        return;
    }

    Direction best_dir = DIR_NONE;
    int best_dist = 999999;

    for (int i = 0; i < 4; i++) {
        if (dirs[i] == dir_opposite(ghost->dir)) continue;
        if (!entity_can_move(ghost, dirs[i], allow_ghost_door)) continue;

        int new_row = pixel_to_row(ghost->y + 8) + DROW[dirs[i]];
        int new_col = pixel_to_col(ghost->x + 8) + DCOL[dirs[i]];

        int dr = new_row - target_row;
        int dc = new_col - target_col;
        int dist = dr*dr + dc*dc;

        if (dist < best_dist) {
            best_dist = dist;
            best_dir = dirs[i];
        }
    }

    if (best_dir != DIR_NONE)
        ghost->dir = best_dir;
    else if (entity_can_move(ghost, dir_opposite(ghost->dir), allow_ghost_door))
        ghost->dir = dir_opposite(ghost->dir);

    entity_update_position(ghost);
}

void ghost_move_random(Entity *ghost, bool allow_ghost_door) {
    static const Direction dirs[4] = { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT };

    if (!entity_is_at_decision_point(ghost)) {
        entity_update_position(ghost);
        return;
    }

    Direction best_dir = DIR_NONE;
    int best_dist = -1;
    int fake_target_row = pixel_to_row(model.pacman.y + 8);
    int fake_target_col = pixel_to_col(model.pacman.x + 8);

    int noise = (ghost->x * 7 + ghost->y * 13 + effect_timer(EFF_SCARED)) % 5;
    fake_target_row += noise;
    fake_target_col += noise;

    for (int i = 0; i < 4; i++) {
        if (dirs[i] == dir_opposite(ghost->dir)) continue;
        if (!entity_can_move(ghost, dirs[i], allow_ghost_door)) continue;

        int new_row = pixel_to_row(ghost->y + 8) + DROW[dirs[i]];
        int new_col = pixel_to_col(ghost->x + 8) + DCOL[dirs[i]];

        int dr = new_row - fake_target_row;
        int dc = new_col - fake_target_col;
        int dist = dr*dr + dc*dc;

        if (dist > best_dist) {
            best_dist = dist;
            best_dir = dirs[i];
        }
    }

    if (best_dir != DIR_NONE)
        ghost->dir = best_dir;
    else if (entity_can_move(ghost, dir_opposite(ghost->dir), allow_ghost_door))
        ghost->dir = dir_opposite(ghost->dir);

    entity_update_position(ghost);
}
