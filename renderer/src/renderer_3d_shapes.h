#ifndef RENDERER_3D_SHAPES_H
#define RENDERER_3D_SHAPES_H

#include <stdint.h>

void shape_renderer_begin_frame(void);
void shape_renderer_end_frame(void);

void demo_minecraft_steve(float time);
void demo_rotating_cube(float angle_x, float angle_y, float angle_z, float scale);

#endif
