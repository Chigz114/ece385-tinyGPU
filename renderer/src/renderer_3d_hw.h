#ifndef RENDERER_3D_HW_H
#define RENDERER_3D_HW_H

#include <stdint.h>

// Hardware Multi-Triangle Renderer Driver

#define TRI_RENDERER_BASE  0x44A20000u
#define REG_CTRL           0x000u
#define REG_TRI_COUNT      0x004u
#define REG_BG_COLOR       0x008u
#define TRI_MEM_BASE       0x1000u

#define CTRL_FRAME_START   (1 << 0)
#define CTRL_FRAME_DONE    (1 << 1)
#define TRI_SIZE_BYTES     64
#define TRI_SIZE_WORDS     16

// Triangle Structure
typedef struct {
    int16_t x0, y0;
    int16_t x1, y1;
    int16_t x2, y2;
    uint8_t r, g, b;
    uint16_t depth;
    int16_t x_min, x_max;
    int16_t y_min, y_max;
    int32_t dz_dx;    // Z gradient in X (16.16 fixed point)
    int32_t dz_dy;    // Z gradient in Y (16.16 fixed point)
    int32_t z_base;   // Base Z at (x_min, y_min) (16.16 fixed point)
    
    // Texture Coordinates (16.16 fixed point)
    int32_t u_base, v_base;
    int32_t du_dx, du_dy;
    int32_t dv_dx, dv_dy;
} Triangle_HW;

// API Functions
void tri_hw_init(void);
void tri_hw_test_division(void);
void tri_hw_set_bg_color(uint8_t r, uint8_t g, uint8_t b);
void tri_hw_write_triangle(uint16_t index, const Triangle_HW *tri);
void tri_hw_flush_triangles(uint16_t triangle_count);
void tri_hw_start_frame(uint16_t triangle_count);
void tri_hw_wait_frame_done(void);

// Helper Functions
void tri_hw_calc_bbox(Triangle_HW *tri);
void tri_hw_create_triangle(Triangle_HW *tri,
                            int16_t x0, int16_t y0, uint16_t z0,
                            int16_t x1, int16_t y1, uint16_t z1,
                            int16_t x2, int16_t y2, uint16_t z2,
                            uint8_t r, uint8_t g, uint8_t b);

void tri_hw_create_triangle_textured(Triangle_HW *tri,
                                     int16_t x0, int16_t y0, uint16_t z0, float u0, float v0,
                                     int16_t x1, int16_t y1, uint16_t z1, float u1, float v1,
                                     int16_t x2, int16_t y2, uint16_t z2, float u2, float v2,
                                     uint8_t r, uint8_t g, uint8_t b);

void tri_hw_calc_z_gradients(Triangle_HW *tri,
                             int16_t x0, int16_t y0, uint16_t z0,
                             int16_t x1, int16_t y1, uint16_t z1,
                             int16_t x2, int16_t y2, uint16_t z2);

void tri_hw_calc_uv_gradients(Triangle_HW *tri,
                              int16_t x0, int16_t y0, float u0, float v0,
                              int16_t x1, int16_t y1, float u1, float v1,
                              int16_t x2, int16_t y2, float u2, float v2);

#endif // RENDERER_3D_HW_H
