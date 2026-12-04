#ifndef UNIT_DRAWING_H
#define UNIT_DRAWING_H

#include "unit_defs.h"
#include "../vector.h"

void draw_unit_sprites_into_sram(Unit* unit_array, unsigned char array_size);
void draw_unit_into_sram(Unit *unit);

void direct_draw_unit(Unit *unit, unsigned char spriteFrame);
void direct_draw_unit_at_position(Unit *unit, unsigned char spriteFrame, vector_u8b position);

#endif