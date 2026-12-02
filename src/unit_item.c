#include "unit_item.h"

// ITEM NAME MAX CHARACTER NAME LIMIT IS 8
#define ITEM_NAME_MAX_CHARACTER_LIMIT 8

const Item ITEM_DATABASE[ITEM_ID_MAX_COUNT_END] = {
    { ITEM_EMPTY,  "--------",       0,  0,  0 , 0},
    { ITEM_WEAPON, "Sword", 12, 50,  1 , 0},
    { ITEM_POTION, "Potion",      0,  0, 1, 25 },
    { ITEM_WEAPON, "Fireball",      0,  0, 2 , 0}
};