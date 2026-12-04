#ifndef UNIT_ORDER_CHOOSING_TARGET_H
#define UNIT_ORDER_CHOOSING_TARGET_H

// the purpose of this file is to allow the player to target a unit for any reason.
// we should be able to specify from outside the reason for targetting
// i.e. targetting enemy for attack / targetting friendly to heal
// we should also be able to give a range to target from.
// somehow, the reason for opening the target menu should be stored so that we can return to the calling point after a target is chosen.

//#include "game_state.h"
#include "../vector.h"

typedef struct Unit Unit;

enum TARGET_TYPE {
    TARGET_ENEMIES, TARGET_FRIENDLY, TARGET_FRIENDLY_AND_SELF, TARGET_ANY
};

enum TARGETTING_RESULT {
    TARGET_RESULT_NONE, TARGET_RESULT_CHOSEN, TARGET_RESULT_CANCELLED
};


void create_targetting_parameters(enum TARGET_TYPE targetType, vector_u8b unit_position, unsigned char targetRange, unsigned char from_game_state);

extern enum TARGETTING_RESULT target_result;

extern Unit *resultingTargettedUnit;

void initialize_state_choosing_target();
void update_state_choosing_target();
void queue_draw_state_choosing_target();
void draw_state_choosing_target();



#endif