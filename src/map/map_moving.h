#ifndef MAP_MOVING_H
#define MAP_MOVING_H

#include "../vector.h"




#define MAX_REACHABLE_TILES (2 * UNIT_MOVE_LIMIT * UNIT_MOVE_LIMIT + 2 * UNIT_MOVE_LIMIT + 1)
#define UNIT_MOVE_LIMIT 8

typedef struct Unit Unit;

void calculate_reachable_tiles(unsigned char map_id, Unit *target_unit, Unit *unit_array);
void calculate_unit_path_to_tile(Unit *unit, vector_u8b destination);

// checks whether a unit is on the given tile.
// Returns with 0 if there are none. Returns with 1 or 2 if there is, and the given team ID
// of the unit.
unsigned char is_unit_on_tile(vector_u8b tile_position, Unit *unit_array);

extern vector_u8b current_reachable_tiles[MAX_REACHABLE_TILES];
extern unsigned char current_reachable_tiles_count;

extern vector_u8b target_movement_path[UNIT_MOVE_LIMIT + 1];
extern unsigned char target_movement_path_length;

#endif