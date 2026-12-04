#include "unit_data.h"
#include "../units.h"

#pragma rodata-name (push, "PROG0")
const Unit game_unit_array[MAP_COUNT][MAX_UNIT_COUNT] = {
{
    {
        KNIGHT, 
        "Jamero", 
        
        KNIGHT_STATISTICS, 
        255,
        { 
            ITEM_ID_IRON_SWORD 
        }, 
        0, 
        UNIT_TEAM_BLUE, 
        {1, 1}
    },
    {PRIEST, "Cras 1", PRIEST_STATISTICS, 255, { ITEM_ID_IRON_SWORD,ITEM_ID_IRON_SWORD,ITEM_ID_IRON_SWORD,ITEM_ID_IRON_SWORD }, 0, UNIT_TEAM_BLUE, {2, 2}},
    {PRIEST, "Cras 2", PRIEST_STATISTICS, 255, { ITEM_ID_FIREBALL_STAFF, ITEM_ID_HEALING_POTION }, 0, UNIT_TEAM_BLUE, {3, 3}},
    {WIZARD, "Cras 3", WIZARD_STATISTICS, 255, { ITEM_ID_FIREBALL_STAFF, ITEM_ID_HEALING_POTION }, 0, UNIT_TEAM_BLUE, {4, 4}},
    {PRIEST, "Cras 4", PRIEST_STATISTICS, 255, { ITEM_ID_FIREBALL_STAFF, ITEM_ID_HEALING_POTION }, 0, UNIT_TEAM_BLUE, {5, 5}},
    {PRIEST, "Cras 5", PRIEST_STATISTICS, 255, { ITEM_ID_FIREBALL_STAFF, ITEM_ID_HEALING_POTION }, 0, UNIT_TEAM_RED, {6, 6}},
    {WIZARD, "Cras 6", WIZARD_STATISTICS, 255, { ITEM_ID_FIREBALL_STAFF, ITEM_ID_HEALING_POTION }, 0, UNIT_TEAM_RED, {7, 7}}
    }
};
#pragma rodata-name (pop)