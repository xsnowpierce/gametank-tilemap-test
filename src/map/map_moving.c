#include "map_moving.h"
#include "map_defs.h"
#include "../unit/unit_defs.h"
#include "../gt/gametank.h"

// choosing 17 here because 8x8, but have to add one cause of
// the centre that the unit starts from
#define MOVE_WINDOW_WIDTH 17
#define MOVE_WINDOW_HEIGHT 17

#define NODE_COUNT (MOVE_WINDOW_WIDTH * MOVE_WINDOW_HEIGHT)

#define MAX_REACHABLE_TILES (2 * UNIT_MOVE_LIMIT * UNIT_MOVE_LIMIT + 2 * UNIT_MOVE_LIMIT + 1)

#define TILE_UNVISITED 255
#define TILE_OFF_MAP   254

static unsigned char node_distance_map[NODE_COUNT];

// this is basically just the unit's position. The centre of the movement window, which will always be the unit's position.
static vector_u8b window_origin;

vector_u8b current_reachable_tiles[MAX_REACHABLE_TILES];
unsigned char current_reachable_tiles_count;

vector_u8b target_movement_path[UNIT_MOVE_LIMIT + 1];
unsigned char target_movement_path_length;

static int node_map_x(unsigned int n) {
    return (int) window_origin.x + (int)(n % MOVE_WINDOW_WIDTH) - UNIT_MOVE_LIMIT;
}

static int node_map_y(unsigned int n) {
    return (int) window_origin.y + (int)(n / MOVE_WINDOW_WIDTH) - UNIT_MOVE_LIMIT;
}

static vector_u8b node_to_pos(unsigned int n) {
    vector_u8b position;
    position.x = (unsigned char) node_map_x(n);
    position.y = (unsigned char) node_map_y(n);
    return position;
}

#pragma code-name (push, "PROG0")
static void try_expanding_range(unsigned int target_node, unsigned char next_distance, unsigned char unit_team_id, unsigned char map_id, Unit *unit_array) {
    vector_u8b position;
    unsigned char unit_on_tile_id;

    if (node_distance_map[target_node] != TILE_UNVISITED) {
        // not a reachable tile, don't add the tile
        return;
    }

    position = node_to_pos(target_node);
    unit_on_tile_id = is_unit_on_tile(position, unit_array);

    if (unit_on_tile_id != 0 && unit_on_tile_id != unit_team_id) {
        // an enemy is here, so don't add the tile
        return;
    }

    if (!get_tile_is_passable(get_tile_from_point(map_id, position))) {
        return;
    }

    node_distance_map[target_node] = next_distance;
    current_reachable_tiles[current_reachable_tiles_count++] = position;
}

static void expand_from_tile(unsigned int current_node, unsigned char next_distance, unsigned char unit_team_id, unsigned char map_id, Unit *unit_array) {
    unsigned int x = current_node % MOVE_WINDOW_WIDTH, y = current_node / MOVE_WINDOW_WIDTH;

    if (x > 0) {
        try_expanding_range(current_node - 1, next_distance, unit_team_id, map_id, unit_array);
    }
    if (x + 1 < MOVE_WINDOW_WIDTH) {
        try_expanding_range(current_node + 1, next_distance, unit_team_id, map_id, unit_array);
    }
    if (y > 0) {
        try_expanding_range(current_node - MOVE_WINDOW_WIDTH, next_distance, unit_team_id, map_id, unit_array);
    }
    if (y + 1 < MOVE_WINDOW_HEIGHT) {
        try_expanding_range(current_node + MOVE_WINDOW_WIDTH, next_distance, unit_team_id, map_id, unit_array);
    }
}

static unsigned char is_node_on_map(unsigned int node) {
    int x = node_map_x(node), y = node_map_y(node);
    
    return x >= 0 && x < MAP_WIDTH 
        && y >= 0 && y < MAP_HEIGHT;
}

void calculate_reachable_tiles(unsigned char map_id, Unit *target_unit, Unit *unit_array) {
    unsigned int i;
    unsigned int start_node = UNIT_MOVE_LIMIT + UNIT_MOVE_LIMIT * MOVE_WINDOW_WIDTH;
    unsigned char distance;
    unsigned char movement_range;
    unsigned char tiles_before;
    
    movement_range = target_unit->unitDef->unitStats.movementRange;
    if (movement_range > UNIT_MOVE_LIMIT) {
        movement_range = UNIT_MOVE_LIMIT;
    }

    window_origin = target_unit->tile_position;
    current_reachable_tiles_count = 0;

    // go through each tile and mark them as unvisited (ready to compute!) or ineligible due to being out of the map.
    for (i = 0; i < NODE_COUNT; ++i) {
        if (is_node_on_map(i)) {
            node_distance_map[i] = TILE_UNVISITED;
        } else {
            node_distance_map[i] = TILE_OFF_MAP;
        }
    }

    // make sure the starting position is within the map. Shouldn't ever happen, but do it anyways
    if (node_distance_map[start_node] == TILE_OFF_MAP) {
        return;
    }

    node_distance_map[start_node] = 0;
    current_reachable_tiles[current_reachable_tiles_count++] = window_origin;

    for (distance = 0; distance < movement_range; ++distance) {
        tiles_before = current_reachable_tiles_count;

        for (i = 0; i < NODE_COUNT; ++i) {
            if (node_distance_map[i] == distance) {
                expand_from_tile(i, distance + 1, target_unit->unit_team_id + 1, map_id, unit_array);
            }
        }

        if (current_reachable_tiles_count == tiles_before) {
            break;
        }
    }
}
#pragma code-name (pop)

#pragma code-name (push, "PROG0")
static unsigned int find_previous_node(unsigned int current_node, unsigned char target_distance) {
    unsigned int x = current_node % MOVE_WINDOW_WIDTH, y = current_node / MOVE_WINDOW_WIDTH;

    if (x > 0 && node_distance_map[current_node - 1] == target_distance)
        return current_node - 1;
    if (x + 1 < MOVE_WINDOW_WIDTH && node_distance_map[current_node + 1] == target_distance)
        return current_node + 1;
    if (y > 0 && node_distance_map[current_node - MOVE_WINDOW_WIDTH] == target_distance)
        return current_node - MOVE_WINDOW_WIDTH;

    return current_node + MOVE_WINDOW_WIDTH;
}

void calculate_unit_path_to_tile(vector_u8b destination){
    int current_window_x, current_window_y;
    unsigned int current_node, i;
    unsigned char current_node_distance;

    __asm__("SEI");

    PROFILER_START(1);
    current_window_x = (int) destination.x - (int) window_origin.x + UNIT_MOVE_LIMIT;
    current_window_y = (int) destination.y - (int) window_origin.y + UNIT_MOVE_LIMIT;
    target_movement_path_length = 0;

    if (current_window_x < 0 || current_window_x >= MOVE_WINDOW_WIDTH || current_window_y < 0 || current_window_y >= MOVE_WINDOW_HEIGHT) {
        return;
    }

    current_node = (unsigned int) current_window_y * MOVE_WINDOW_WIDTH + (unsigned int) current_window_x;
    current_node_distance = node_distance_map[current_node];

    for (i = current_node_distance; i > 0; --i) {
        target_movement_path[i] = node_to_pos(current_node);
        current_node = find_previous_node(current_node, (unsigned char)(i - 1));
    }

    // the last node that is reached should the start tile
    target_movement_path[0] = node_to_pos(current_node);
    target_movement_path_length = current_node_distance + 1;
    PROFILER_END(1);
    __asm__("CLI");
}
#pragma code-name (pop)

// checks whether a unit is on the given tile.
// Returns with 0 if there are none. Returns with 1 or 2 if there is, and the given team ID
// of the unit.
unsigned char is_unit_on_tile(vector_u8b tile_position, Unit *unit_array){
    unsigned char i;
    for(i = 0; i < MAX_UNIT_COUNT; ++i){
        if(unit_array[i].unitDef->unitJob == NULL){
            // unit is not real, skip
            continue;
        }

        if(unit_array[i].tile_position.x == tile_position.x 
            && unit_array[i].tile_position.y == tile_position.y)
        {
            // there is a unit here
            return unit_array[i].unit_team_id + 1; // adding one because 0 is no units
        }
    }

    // no units found
    return 0;
}
