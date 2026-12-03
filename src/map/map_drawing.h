#ifndef MAP_DRAWING_H
#define MAP_DRAWING_H

void load_map_id(unsigned char map_id);
void draw_level_map();
void redraw_tile(unsigned char tile_x, unsigned char tile_y, unsigned char map_id, unsigned char target_quadrant);

#endif