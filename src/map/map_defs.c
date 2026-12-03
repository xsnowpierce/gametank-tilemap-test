#include "map_defs.h"
#include "map_data.h"

#include "../gt/banking.h" //Banking API
#include "../gen/bank_nums.h"

enum TILE get_tile_from_point(unsigned char map_id, vector_u8b point){
    unsigned char return_value;

    push_rom_bank();
    change_rom_bank(BANK_PROG0);
    return_value = game_level_array[map_id][((point.y << 5) + point.x)];
    pop_rom_bank();

    return return_value;
}


const char * get_tile_name_from_id(enum TILE tile_id){
    switch(tile_id){
        case TILE_BLACK:
            return "VOID";
        case TILE_GRASS:
            return "GRASS";
        case TILE_DIRT:
            return "DIRT";
        case TILE_BUSH:
            return "BUSH";
        case TILE_TREE:
            return "TREE";
        case TILE_WATER:
            return "WATER";
        case TILE_TALL_GRASS:
            return "GRASS";
        case TILE_FLOWER_GRASS:
            return "GRASS";
        case TILE_MOUNTAIN:
            return "HEIGHT";
        default:
            return "NULL";
    }
}

unsigned char get_tile_is_passable(enum TILE tile_id) {
    return tile_id != TILE_BLACK
        && tile_id != TILE_TREE
        && tile_id != TILE_MOUNTAIN
        && tile_id != TILE_WATER;
}