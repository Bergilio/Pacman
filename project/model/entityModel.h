#ifndef ENTITY_MODEL_H
#define ENTITY_MODEL_H

#include <lcom/lcf.h>

typedef enum {
    DIR_NONE,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef struct {
    int16_t x, y;
    Direction dir;
    Direction next_dir;
    Direction last_dir;
    bool eaten;
} Entity;

/* Row/column deltas indexed by Direction — eliminates repeated switch statements. */
extern const int DROW[5];   /* { 0, -1, +1,  0,  0 } */
extern const int DCOL[5];   /* { 0,  0,  0, -1, +1 } */

static inline Direction dir_opposite(Direction d) {
    static const Direction opp[] = { DIR_NONE, DIR_DOWN, DIR_UP, DIR_RIGHT, DIR_LEFT };
    return opp[d];
}

bool entity_is_at_decision_point(const Entity *entity);
bool entity_can_move(const Entity *entity, Direction dir, bool allow_ghost_door);
void entity_update_position(Entity *entity);
void entity_step_controlled(Entity *entity, bool allow_ghost_door);

#endif
