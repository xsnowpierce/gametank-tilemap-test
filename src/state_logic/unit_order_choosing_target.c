#include "unit_order_choosing_target.h"
#include "../gt/banking.h"
#include "../gen/bank_nums.h"
#include "../camera.h"
#include "../cursor.h"
#include "../map/map_sprite_animation.h"
#include "game_state.h"
#include "unit_selected_flicker.h"
#include "../gt/input.h"
#include "../unit/unit_drawing.h"

#define MAX_TARGET_COUNT    MAX_UNIT_COUNT // so we can theoretically target every unit on the map..  you never know..

enum TARGETTING_RESULT target_result;
Unit *resultingTargettedUnit;
vector_u8b targettable_tiles[MAX_TARGET_COUNT];
unsigned char current_targettable_tile_count;

enum GAME_STATE return_to_game_state;

#pragma code-name (push, "PROG0")
static void private_create_targetting_parameters(enum TARGET_TYPE targetType, vector_u8b unit_position, unsigned char targetRange, enum GAME_STATE from_game_state){
    unsigned char i;
    int current_x, current_y;
    int distance_from_centre;
    // have to scan the tiles in the units targetRange for targettable units, and put them into an array (of the tile position, not the unit).
    // they should be placed in the array from left to right, top to bottom.
    // we will then use this array when the player presses LEFT or RIGHT, to move through the array.
    // Maybe if its targetting self and other friendlies, start the selection off at the current unit.

    current_targettable_tile_count = 0;

    for (i = 0; i < MAX_UNIT_COUNT; ++i) {
        if (unit_array[i].unitDef->unitJob == NULL){
            continue;
        }

        current_x = (int) unit_array[i].tile_position.x - (int) unit_position.x;
        current_y = (int) unit_array[i].tile_position.y - (int) unit_position.y;

        if(&unit_array[i] == currentSelectedUnit){
            if(targetType == TARGET_FRIENDLY_AND_SELF){
                // unit should be added to the array.
                // just add the unit's tile automatically, from unit_position, rather than the unit->tile_position
                targettable_tiles[current_targettable_tile_count] = unit_position;
                ++current_targettable_tile_count;
            }

            // this unit will be handled in this if statement, so skip the rest of the function here.
            continue;
        }

        if (current_x < 0) {
            current_x = -current_x;
        }
        if (current_y < 0) {
            current_y = -current_y;
        }

        distance_from_centre = current_x + current_y;

        if (distance_from_centre <= targetRange && current_targettable_tile_count < MAX_TARGET_COUNT) {
            targettable_tiles[current_targettable_tile_count] = unit_array[i].tile_position;
            ++current_targettable_tile_count;
        }
    }

    if(targetType == TARGET_FRIENDLY_AND_SELF){
        // set cursor position to the current selected unit
        cursor_tile_position_x = unit_position.x;
        cursor_tile_position_y = unit_position.y;
    }

    return_to_game_state = from_game_state;
}

static void cancel_selection_menu(){
    target_result = TARGET_RESULT_CANCELLED;
    //change_game_state(return_to_game_state);

    // ignoring the requested game state for now, because I think its cleaner to just go back to the main
    // unit order menu instead.
    change_game_state(UNIT_ORDER_MENU);
}

static void private_update(){
    update_camera();
    update_cursor();
    cursor_update_targetted_movement(targettable_tiles, current_targettable_tile_count);
    update_map_sprite_animation();

    if(player1_new_buttons & INPUT_MASK_B){
        // cancel out of menu
        cancel_selection_menu();
    }
}

static void draw_unit(){
    vector_u8b draw_position;

    draw_position.x = temporary_unit_tile_position.x << 3;
    draw_position.y = temporary_unit_tile_position.y << 3;
    
    if(unit_flicker_do_draw_unit){
        direct_draw_unit_at_position(currentSelectedUnit, 
            get_current_map_frame_index(), draw_position);
        await_drawing();
    }
}

static void private_queue_draw(){
    draw_unit();
    draw_cursor_selecting();
}
#pragma code-name (pop)

void create_targetting_parameters(enum TARGET_TYPE targetType, vector_u8b unit_position, unsigned char targetRange, unsigned char from_game_state){
    push_rom_bank();
    change_rom_bank(BANK_PROG0);
    private_create_targetting_parameters(targetType, unit_position, targetRange, from_game_state);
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
