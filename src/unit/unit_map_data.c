#include "unit_map_data.h"
#include "unit_defs.h"

#define UNIT_HP_FULL 255 // the game will auto convert 255 hp values to their statistical max value

#pragma rodata-name (push, "PROG0")
const Unit game_unit_array[MAP_COUNT][MAX_UNIT_COUNT] = {

    // FOR MAP 0
    {
        {
            &UNIT_DATABASE[UNIT_ID_JAMERO],
            UNIT_HP_FULL,
            {

            },
            EQUIP_NULL,
            UNIT_TEAM_BLUE, 
            {
                6, 6
            }
        }
    }
    
};
#pragma rodata-name (pop)