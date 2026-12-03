#include "unit_order_choosing_target.h"
#include "../gt/banking.h"
#include "../gen/bank_nums.h"
#include "../camera.h"
#include "../cursor.h"
#include "../map/map_sprite_animation.h"
#include "game_state.h"
#include "../vector.h"

#define MAX_TARGET_COUNT    MAX_UNIT_COUNT // so we can theoretically target every unit on the map..  you never know..

enum TARGETTING_RESULT target_result;
Unit *resultingTargettedUnit;
vector_u8b targettable_tiles[MAX_TARGET_COUNT];
unsigned char current_targettable_tile_count;

#pragma code-name (push, "PROG0")
/*
This function will fill the "targettable_tiles" array with tiles that have units that can be targetted on them.
*/
static unsigned char calculate_targettable_tiles(enum TARGET_TYPE targetType, unsigned char target_range) {
    unsigned char i, target_count;
    int current_x, current_y;
    int distance_from_centre;

    target_count = 0;

    for (i = 0; i < MAX_UNIT_COUNT; ++i) {
        if (unit_array[i].unitJob == NULL){
            continue;
        }

        if(&unit_array[i] == currentSelectedUnit && targetType != TARGET_FRIENDLY_AND_SELF){
            // only add the current unit to the possible units if its allowed
            continue;
        }

        current_x = (int)unit_array[i].tile_position.x - (int)currentSelectedUnit->tile_position.x;
        current_y = (int)unit_array[i].tile_position.y - (int)currentSelectedUnit->tile_position.y;

        if (current_x < 0) {
            current_x = -current_x;
        }
        if (current_y < 0) {
            current_y = -current_y;
        }

        distance_from_centre = current_x + current_y;

        if (distance_from_centre <= target_range && target_count < MAX_TARGET_COUNT) {
            targettable_tiles[target_count] = unit_array[i].tile_position;
            ++target_count;
        }
    }

    return target_count;
}

static void private_create_targetting_parameters(enum TARGET_TYPE targetType, unsigned char targetRange, enum GAME_STATE return_to_game_state){
    // have to scan the tiles in the units targetRange for targettable units, and put them into an array (of the tile position, not the unit).
    // they should be placed in the array from left to right, top to bottom.
    // we will then use this array when the player presses LEFT or RIGHT, to move through the array.
    // Maybe if its targetting self and other friendlies, start the selection off at the current unit.
    current_targettable_tile_count = calculate_targettable_tiles(targetType, targetRange);

    if(targetType == TARGET_FRIENDLY_AND_SELF){
        // set cursor position to the current selected unit
        cursor_tile_position_x = currentSelectedUnit->tile_position.x;
        cursor_tile_position_y = currentSelectedUnit->tile_position.y;
    }
}

static void private_update(){
    update_camera();
    update_cursor();
    cursor_update_targetted_movement(targettable_tiles, current_targettable_tile_count);
    update_map_sprite_animation();

    
}

static void private_queue_draw(){
    draw_cursor_selecting();
}

#pragma code-name (pop)

void create_targetting_parameters(enum TARGET_TYPE targetType, unsigned char targetRange, enum GAME_STATE return_to_game_state){
    push_rom_bank();
    change_rom_bank(BANK_PROG0);
    private_create_targetting_parameters(targetType, targetRange, return_to_game_state);
    pop_rom_bank();
}

void initialize_state_choosing_target(){
    push_rom_bank();
    change_rom_bank(BANK_PROG0);
    
    pop_rom_bank();
}

void update_state_choosing_target(){
    push_rom_bank();
    change_rom_bank(BANK_PROG0);
    private_update();
    pop_rom_bank();
}

void queue_draw_state_choosing_target(){
    push_rom_bank();
    change_rom_bank(BANK_PROG0);
    private_queue_draw();
    pop_rom_bank();
}

void draw_state_choosing_target(){
    push_rom_bank();
    change_rom_bank(BANK_PROG0);
    
    pop_rom_bank();
}
