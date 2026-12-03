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
    {PRIEST, "Cras 1", MAGE_STATISTICS, 255, { ITEM_ID_IRON_SWORD,ITEM_ID_IRON_SWORD,ITEM_ID_IRON_SWORD,ITEM_ID_IRON_SWORD }, 0, UNIT_TEAM_BLUE, {2, 2}},
    {PRIEST, "Cras 2", MAGE_STATISTICS, 255, { ITEM_ID_FIREBALL_STAFF, ITEM_ID_HEALING_POTION }, 0, UNIT_TEAM_BLUE, {3, 3}},
    {PRIEST, "Cras 3", MAGE_STATISTICS, 255, { ITEM_ID_FIREBALL_STAFF, ITEM_ID_HEALING_POTION }, 0, UNIT_TEAM_BLUE, {4, 4}},
    {PRIEST, "Cras 4", MAGE_STATISTICS, 255, { ITEM_ID_FIREBALL_STAFF, ITEM_ID_HEALING_POTION }, 0, UNIT_TEAM_BLUE, {5, 5}},
    {PRIEST, "Cras 5", MAGE_STATISTICS, 255, { ITEM_ID_FIREBALL_STAFF, ITEM_ID_HEALING_POTION }, 0, UNIT_TEAM_RED, {6, 6}},
    {PRIEST, "Cras 6", MAGE_STATISTICS, 255, { ITEM_ID_FIREBALL_STAFF, ITEM_ID_HEALING_POTION }, 0, UNIT_TEAM_RED, {7, 7}}
    }
};
#pragma rodata-name (pop)