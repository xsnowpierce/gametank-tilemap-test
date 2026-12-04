#include "unit_defs.h"

//                          STR     SPD     WIS     STA     MOVE_RANGE
#define KNIGHT_STATISTICS { 10,     4,      2,      7,      5 }
#define PRIEST_STATISTICS   { 3,      6,      8,      5,      4 }
#define WARLOCK_STATISTICS   { 3,      6,      8,      5,      4 }

unsigned char get_unit_max_health_value(const UnitStatistics *unitStats){
    unsigned char health_value = ((unitStats->strength >> 1) + unitStats->stamina);
    if(health_value < 99){
        return health_value;
    }
    return 99;
}

const UnitDefinition UNIT_DATABASE[UNIT_ID_MAX_VALUE] = {
    {
        "Jamero", 
        KNIGHT, 
        KNIGHT_STATISTICS
    },
    {
        "Cras",
        PRIEST,
        PRIEST_STATISTICS
    },
    {
        "Reodan",
        WARLOCK,
        WARLOCK_STATISTICS
    }
};

const char* get_job_name(enum UNIT_JOB job){
    switch(job){
        case KNIGHT:
            return "Knight";
        case PRIEST:
            return "Priest";
        case WARLOCK:
            return "Warlock";
        default:
            return "NULL";
    }
}

#define TEAM_SPRITE_PIXEL_OFFSET    64
#define KNIGHT_SPRITE_POINT_Y   0
#define PRIEST_SPRITE_POINT_Y   8
#define WARLOCK_SPRITE_POINT_Y  16
#define NULL_SPRITE_POINT_Y     120


vector_u8b get_unit_sprite_point(enum UNIT_JOB type, unsigned char team_id){
    vector_u8b return_vector;

    if(team_id == 1){
        return_vector.x = TEAM_SPRITE_PIXEL_OFFSET;
    }


    switch(type){
        case KNIGHT:
            return_vector.y = KNIGHT_SPRITE_POINT_Y;
            break;

        case PRIEST:
            return_vector.y = PRIEST_SPRITE_POINT_Y;
            break;
        
        case WARLOCK:
            return_vector.y = WARLOCK_SPRITE_POINT_Y;
            break;

        default:
            return_vector.y = NULL_SPRITE_POINT_Y;
            break;
    }

    return return_vector;
}