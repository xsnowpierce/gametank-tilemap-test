#ifndef UNIT_DEFS_H
#define UNIT_DEFS_H

#define UNIT_TEAM_RED 1
#define UNIT_TEAM_BLUE 0

#define UNIT_INVENTORY_SIZE 5
#define EQUIP_NULL 255

#include "../vector.h"

enum UNIT_JOB {
    NULL = 0, KNIGHT = 1, PRIEST = 2, WARLOCK = 3
};

typedef struct UnitStatistics {
    unsigned char strength;
    unsigned char speed;
    unsigned char wisdom;
    unsigned char stamina;
    unsigned char movementRange;
} UnitStatistics;

typedef struct UnitDefinition {
    const char* unitName;
    enum UNIT_JOB unitJob;
    UnitStatistics unitStats;
} UnitDefinition;

typedef struct UnitInventory {
    unsigned char slots[UNIT_INVENTORY_SIZE];
} UnitInventory;

typedef struct Unit {
    // UNIT INFORMATION
    const UnitDefinition *unitDef; 
    unsigned char currentHealthPoints;
    /*
    
    */
    UnitInventory inventory;
    /*
    The current equpped slot ID from the inventory.
    255 or EQUIP_NULL is the equivalent of nothing being equipped.
    In normal operation, it should be a number between 0 and 7, as per UNIT_INVENTORY_SIZE
    */
    unsigned char equipped_inventory_slot;

    unsigned char unit_team_id;

    // UNIT PROGRAMMING
    vector_u8b tile_position;

    // SYSTEM VALUES
    unsigned char currentQuadrant;
    unsigned char has_finished_turn;
} Unit;

typedef enum {
    UNIT_ID_UNINITIALIZED, // Leave this first

    // 

    UNIT_ID_JAMERO,
    UNIT_ID_CRAS,
    UNIT_ID_REDORAN,
    
    
    UNIT_ID_MAX_VALUE // Leave this last
} UNIT_ID;

const char* get_job_name(enum UNIT_JOB job);
vector_u8b get_unit_sprite_point(enum UNIT_JOB type, unsigned char team_id);

unsigned char get_unit_max_health_value(const UnitStatistics *unitStats);

extern const UnitDefinition UNIT_DATABASE[UNIT_ID_MAX_VALUE];

#endif