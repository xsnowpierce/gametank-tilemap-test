#ifndef UNIT_STATS_H
#define UNIT_STATS_H

typedef struct {
    unsigned char strength;
    unsigned char speed;
    unsigned char wisdom;
    unsigned char stamina;
    unsigned char movementRange;
} Statistics;

inline unsigned char get_unit_max_health_value(Statistics *unitStats){
    unsigned char health_value = ((unitStats->strength >> 1) + unitStats->stamina);
    if(health_value < 99){
        return health_value;
    }
    return 99;
}

#endif