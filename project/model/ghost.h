#ifndef GHOST_H
#define GHOST_H

#include "model.h"

/* Tile coordinates of the ghost house rendezvous point (inside the house). */
#define GHOST_HOUSE_ROW 13
#define GHOST_HOUSE_COL 13

bool ghost_is_inside_house(const Entity *ghost);
void ghost_move_towards(Entity *ghost, int target_row, int target_col, bool allow_ghost_door);
void ghost_move_random(Entity *ghost, bool allow_ghost_door);

#endif
