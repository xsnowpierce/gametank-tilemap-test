#ifndef UNIT_ITEM_H
#define UNIT_ITEM_H

#define UNIT_INVENTORY_SIZE 8

// The type of item it is. This will determine how the item will be handled by the program.
typedef enum {
    ITEM_EMPTY,
    ITEM_WEAPON,
    ITEM_POTION
} ITEM_TYPE;

typedef struct {
    ITEM_TYPE type;
    const char *itemName;

    // sword values
    unsigned char strength;
    unsigned char accuracy;

    // the distance (in tiles) from the unit in which the item can be used.
    unsigned char target_range;
    
    // potion values
    int healing;
} Item;

typedef struct {
    unsigned char slots[UNIT_INVENTORY_SIZE];
} Inventory;

typedef enum {
    ITEM_ID_EMPTY, // Leave this first

    // From here, all items are tied to actual items listed in the ITEM_DATABASE.
    // Tied to the order of that database. These are just an alias for the items in there.
    // This allows for easy and clean initialization of unit inventories.
    // The order of this must be exactly like the ITEM_DATABASE.

    ITEM_ID_IRON_SWORD,
    ITEM_ID_HEALING_POTION,
    ITEM_ID_FIREBALL_STAFF,
    
    
    
    ITEM_ID_MAX_COUNT_END // Leave this last
} ITEM_ID;

// ITEM NAME MAX CHARACTER NAME LIMIT IS 8
#define ITEM_NAME_MAX_CHARACTER_LIMIT 8

static const Item ITEM_DATABASE[ITEM_ID_MAX_COUNT_END] = {
    { ITEM_EMPTY,  "--------",       0,  0,  0 , 0},
    { ITEM_WEAPON, "Sword", 12, 50,  1 , 0},
    { ITEM_POTION, "Potion",      0,  0, 1, 25 },
    { ITEM_WEAPON, "Fireball",      0,  0, 2 , 0}
};

#endif
