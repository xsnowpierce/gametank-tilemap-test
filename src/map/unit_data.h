#ifndef UNIT_DATA_H
#define UNIT_DATA_H

#include "../units.h"

#define MAP_COUNT 1
#define MAX_UNIT_COUNT 30


//                          STR     SPD     WIS     STA     MOVE_RANGE
#define KNIGHT_STATISTICS { 10,     4,      2,      7,      5 }
#define PRIEST_STATISTICS   { 3,      6,      8,      5,      4 }
#define WIZARD_STATISTICS   { 3,      6,      8,      5,      4 }



extern const Unit game_unit_array[MAP_COUNT][MAX_UNIT_COUNT];

#endif