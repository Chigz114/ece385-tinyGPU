#include "renderer_3d_hw.h"
#include "xil_io.h"
#include "xil_printf.h"
#include "xil_cache.h"
#include <stdlib.h>

// Register Access Macros
#define TRI_HW_WRITE_REG(offset, value) \
    Xil_Out32(TRI_RENDERER_BASE + (offset), (value))

#define TRI_HW_READ_REG_VOLATILE(offset) \
    (*(volatile uint32_t *)(TRI_RENDERER_BASE + (offset)))

#define TRI_HW_READ_REG(offset) \
    Xil_In32(TRI_RENDERER_BASE + (offset))

// Initialization
void tri_hw_init(void) {
    xil_printf("Initializing hardware triangle renderer...\r\n");
    
    // Clear control register
    TRI_HW_WRITE_REG(REG_CTRL, 0);
    
    // Set default background color (black)
    tri_hw_set_bg_color(0x00, 0x00, 0x00);
    
    // Set triangle count to 0
    TRI_HW_WRITE_REG(REG_TRI_COUNT, 0);
    
    xil_printf("Hardware triangle renderer initialized.\r\n");
}

// Background Color
void tri_hw_set_bg_color(uint8_t r, uint8_t g, uint8_t b) {
    uint32_t color = ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
    TRI_HW_WRITE_REG(REG_BG_COLOR, color);
}

// Triangle Write
void tri_hw_write_triangle(uint16_t index, const Triangle_HW *tri) {
    if (index >= 256) {
        xil_printf("ERROR: Triangle index %d out of range (max 255)\r\n", index);
        return;
    }
    
    uint32_t base_addr = TRI_RENDERER_BASE + TRI_MEM_BASE + (index * TRI_SIZE_BYTES);
    union {
        uint32_t word;
        uint16_t half[2];
        uint8_t byte[4];
    } word0_pack;
    word0_pack.half[0] = (uint16_t)tri->x0;
    word0_pack.half[1] = (uint16_t)tri->y0;
    uint32_t word0 = word0_pack.word;
    Xil_Out32(base_addr + 0, word0);
    union { uint32_t word; uint16_t half[2]; } word1_pack;
    word1_pack.half[0] = (uint16_t)tri->x1;
    word1_pack.half[1] = (uint16_t)tri->y1;
    Xil_Out32(base_addr + 4, word1_pack.word);
    union { uint32_t word; uint16_t half[2]; } word2_pack;
    word2_pack.half[0] = (uint16_t)tri->x2;
    word2_pack.half[1] = (uint16_t)tri->y2;
    Xil_Out32(base_addr + 8, word2_pack.word);
    union { uint32_t word; uint8_t byte[4]; } word3_pack;
    word3_pack.byte[0] = tri->b;
    word3_pack.byte[1] = tri->g;
    word3_pack.byte[2] = tri->r;
    word3_pack.byte[3] = 0;
    Xil_Out32(base_addr + 12, word3_pack.word);
    union { uint32_t word; uint16_t half[2]; } word4_pack;
    word4_pack.half[0] = tri->depth;
    word4_pack.half[1] = 0;
    Xil_Out32(base_addr + 16, word4_pack.word);
    union { uint32_t word; uint16_t half[2]; } word5_pack;
    word5_pack.half[0] = (uint16_t)tri->y_min;
    word5_pack.half[1] = (uint16_t)tri->y_max;
    Xil_Out32(base_addr + 20, word5_pack.word);
    union { uint32_t word; uint16_t half[2]; } word6_pack;
    word6_pack.half[0] = (uint16_t)tri->x_min;
    word6_pack.half[1] = (uint16_t)tri->x_max;
    Xil_Out32(base_addr + 24, word6_pack.word);
    Xil_Out32(base_addr + 28, (uint32_t)tri->dz_dx);
    Xil_Out32(base_addr + 32, (uint32_t)tri->dz_dy);
    Xil_Out32(base_addr + 36, (uint32_t)tri->z_base);
    
    // Texture Parameters
    Xil_Out32(base_addr + 40, (uint32_t)tri->u_base);
    Xil_Out32(base_addr + 44, (uint32_t)tri->du_dx);
    Xil_Out32(base_addr + 48, (uint32_t)tri->du_dy);
    Xil_Out32(base_addr + 52, (uint32_t)tri->v_base);
    Xil_Out32(base_addr + 56, (uint32_t)tri->dv_dx);
    Xil_Out32(base_addr + 60, (uint32_t)tri->dv_dy);
}

// Batch Cache Flush
void tri_hw_flush_triangles(uint16_t triangle_count) {
    if (triangle_count == 0) return;
    
    uint32_t base_addr = TRI_RENDERER_BASE + TRI_MEM_BASE;
    uint32_t total_bytes = triangle_count * TRI_SIZE_BYTES;
    
    Xil_DCacheFlushRange(base_addr, total_bytes);
}

// Frame Control
void tri_hw_start_frame(uint16_t triangle_count) {
    TRI_HW_WRITE_REG(REG_TRI_COUNT, triangle_count);
    TRI_HW_WRITE_REG(REG_CTRL, CTRL_FRAME_START);
    for (volatile int i = 0; i < 10; i++) {}
}

void tri_hw_wait_frame_done(void) {
    uint32_t iterations = 0;
    uint32_t ctrl_addr = TRI_RENDERER_BASE + REG_CTRL;
    
    while (1) {
        if ((iterations % 10000) == 0) {
            Xil_DCacheInvalidateRange(ctrl_addr & ~0x1F, 32);
        }
        
        volatile uint32_t *ctrl_ptr = (volatile uint32_t *)ctrl_addr;
        uint32_t ctrl = *ctrl_ptr;
        
        if (ctrl & CTRL_FRAME_DONE) {
            break;
        }
        
        iterations++;
        if (iterations > 50000000) {
            xil_printf("TIMEOUT after %lu iterations! CTRL=0x%02lX\r\n", 
                      (unsigned long)iterations, (unsigned long)ctrl);
            break;
        }
    }
}

// Helper Functions
void tri_hw_calc_bbox(Triangle_HW *tri) {
    tri->x_min = tri->x0;
    if (tri->x1 < tri->x_min) tri->x_min = tri->x1;
    if (tri->x2 < tri->x_min) tri->x_min = tri->x2;
    
    tri->x_max = tri->x0;
    if (tri->x1 > tri->x_max) tri->x_max = tri->x1;
    if (tri->x2 > tri->x_max) tri->x_max = tri->x2;
    
    tri->y_min = tri->y0;
    if (tri->y1 < tri->y_min) tri->y_min = tri->y1;
    if (tri->y2 < tri->y_min) tri->y_min = tri->y2;
    
    tri->y_max = tri->y0;
    if (tri->y1 > tri->y_max) tri->y_max = tri->y1;
    if (tri->y2 > tri->y_max) tri->y_max = tri->y2;
    if (tri->x_min < 0) tri->x_min = 0;
    if (tri->x_max >= 640) tri->x_max = 639;
    if (tri->y_min < 0) tri->y_min = 0;
    if (tri->y_max >= 480) tri->y_max = 479;
}

// Fixed-point division: (n * 65536) / d using 32-bit shift-based division
int32_t soft_div_shift16(int32_t n, int32_t d) {
    if (d == 0) return 0;
    
    int sign = 1;
    if (n < 0) { n = -n; sign = -sign; }
    if (d < 0) { d = -d; sign = -sign; }
    
    uint64_t u_n_shifted = ((uint64_t)n) << 16;
    uint32_t u_d = (uint32_t)d;
    
    uint64_t q = 0;
    uint64_t r = 0;
    
    for (int i = 47; i >= 0; i--) {
        r = (r << 1) | ((u_n_shifted >> i) & 1);
        if (r >= u_d) {
            r -= u_d;
            q |= (1ULL << i);
        }
    }
    
    return (sign > 0) ? (int32_t)q : -(int32_t)q;
}

// Calculate Z-gradients and Z-base using 32-bit arithmetic
void tri_hw_calc_z_gradients(Triangle_HW *tri,
                             int16_t x0, int16_t y0, uint16_t z0,
                             int16_t x1, int16_t y1, uint16_t z1,
                             int16_t x2, int16_t y2, uint16_t z2) {
    int32_t dx1 = x1 - x0, dy1 = y1 - y0, dz1 = (int32_t)z1 - (int32_t)z0;
    int32_t dx2 = x2 - x0, dy2 = y2 - y0, dz2 = (int32_t)z2 - (int32_t)z0;
    int32_t det = dx1 * dy2 - dx2 * dy1;
    
    if (det == 0) {
        tri->dz_dx = 0;
        tri->dz_dy = 0;
        tri->z_base = (int32_t)z0 << 16;
        return;
    }
    
    // Calculate cross products for gradients using 64-bit math to prevent overflow
    int32_t dz1_32 = (int32_t)dz1;
    int32_t dz2_32 = (int32_t)dz2;
    int32_t dx1_32 = (int32_t)dx1;
    int32_t dx2_32 = (int32_t)dx2;
    int32_t dy1_32 = (int32_t)dy1;
    int32_t dy2_32 = (int32_t)dy2;
    
    int64_t cross_x = (int64_t)dz1_32 * dy2_32 - (int64_t)dz2_32 * dy1_32;
    int64_t cross_y = (int64_t)dz2_32 * dx1_32 - (int64_t)dz1_32 * dx2_32;
    
    // Calculate gradients: dz/dx = cross_x / det, dz/dy = cross_y / det
    // Result is in 16.16 fixed point
    tri->dz_dx = soft_div_shift16((int32_t)cross_x, det);
    tri->dz_dy = soft_div_shift16((int32_t)cross_y, det);
    
    // Clamp gradients to prevent hardware register overflow
    const int32_t MAX_GRAD = 20000000;
    if (tri->dz_dx > MAX_GRAD) tri->dz_dx = MAX_GRAD;
    if (tri->dz_dx < -MAX_GRAD) tri->dz_dx = -MAX_GRAD;
    if (tri->dz_dy > MAX_GRAD) tri->dz_dy = MAX_GRAD;
    if (tri->dz_dy < -MAX_GRAD) tri->dz_dy = -MAX_GRAD;
    
    // Calculate Z-base at bounding box origin (x_min, y_min)
    // z_base = z0 + dz_dx * (x_min - x0) + dz_dy * (y_min - y0)
    int32_t z0_shifted = ((int32_t)z0) << 16;
    int32_t term_x = tri->dz_dx * ((int32_t)tri->x_min - (int32_t)x0);
    int32_t term_y = tri->dz_dy * ((int32_t)tri->y_min - (int32_t)y0);
    
    tri->z_base = z0_shifted + term_x + term_y;
}

// Calculate UV-gradients and UV-base using 32-bit arithmetic
void tri_hw_calc_uv_gradients(Triangle_HW *tri,
                              int16_t x0, int16_t y0, float u0, float v0,
                              int16_t x1, int16_t y1, float u1, float v1,
                              int16_t x2, int16_t y2, float u2, float v2) {
    int32_t dx1 = x1 - x0, dy1 = y1 - y0;
    int32_t dx2 = x2 - x0, dy2 = y2 - y0;
    int32_t det = dx1 * dy2 - dx2 * dy1;
    
    // Convert UV floats to 16.16 fixed point integers
    // The hardware will extract bits [15:8] for the texture address.
    int32_t iu0 = (int32_t)(u0 * 65536.0f);
    int32_t iv0 = (int32_t)(v0 * 65536.0f);
    int32_t iu1 = (int32_t)(u1 * 65536.0f);
    int32_t iv1 = (int32_t)(v1 * 65536.0f);
    int32_t iu2 = (int32_t)(u2 * 65536.0f);
    int32_t iv2 = (int32_t)(v2 * 65536.0f);
    
    int32_t du1 = iu1 - iu0;
    int32_t dv1 = iv1 - iv0;
    int32_t du2 = iu2 - iu0;
    int32_t dv2 = iv2 - iv0;
    
    if (det == 0) {
        tri->du_dx = 0; tri->du_dy = 0; tri->u_base = iu0;
        tri->dv_dx = 0; tri->dv_dy = 0; tri->v_base = iv0;
        return;
    }
    
    // Cross products
    int32_t cross_u_x = du1 * dy2 - du2 * dy1;
    int32_t cross_u_y = du2 * dx1 - du1 * dx2;
    int32_t cross_v_x = dv1 * dy2 - dv2 * dy1;
    int32_t cross_v_y = dv2 * dx1 - dv1 * dx2;
    
    // Fix: soft_div_shift16 would shift them left by another 16 bits, causing a huge scale error.
    if (det != 0) {
        tri->du_dx = cross_u_x / det;
        tri->du_dy = cross_u_y / det;
        tri->dv_dx = cross_v_x / det;
        tri->dv_dy = cross_v_y / det;
    } else {
        tri->du_dx = 0; tri->du_dy = 0;
        tri->dv_dx = 0; tri->dv_dy = 0;
    }
    
    // Calculate Bases at (x_min, y_min)
    // base = i0 + grad_x * (xmin - x0) + grad_y * (ymin - y0)
    int32_t dx_min = (int32_t)tri->x_min - (int32_t)x0;
    int32_t dy_min = (int32_t)tri->y_min - (int32_t)y0;
    
    tri->u_base = iu0 + tri->du_dx * dx_min + tri->du_dy * dy_min;
    tri->v_base = iv0 + tri->dv_dx * dx_min + tri->dv_dy * dy_min;
}

void tri_hw_create_triangle(Triangle_HW *tri,
                            int16_t x0, int16_t y0, uint16_t z0,
                            int16_t x1, int16_t y1, uint16_t z1,
                            int16_t x2, int16_t y2, uint16_t z2,
                            uint8_t r, uint8_t g, uint8_t b) {
    // Compress Z to 14-bit for stability
    z0 = z0 >> 2;
    z1 = z1 >> 2;
    z2 = z2 >> 2;

    tri->x0 = x0;
    tri->y0 = y0;
    tri->x1 = x1;
    tri->y1 = y1;
    tri->x2 = x2;
    tri->y2 = y2;
    tri->r = r;
    tri->g = g;
    tri->b = b;
    tri->depth = z0;
    
    // Default UVs to 0
    tri->u_base = 0; tri->v_base = 0;
    tri->du_dx = 0; tri->du_dy = 0;
    tri->dv_dx = 0; tri->dv_dy = 0;
    
    tri_hw_calc_bbox(tri);
    tri_hw_calc_z_gradients(tri, x0, y0, z0, x1, y1, z1, x2, y2, z2);
}

void tri_hw_create_triangle_textured(Triangle_HW *tri,
                                     int16_t x0, int16_t y0, uint16_t z0, float u0, float v0,
                                     int16_t x1, int16_t y1, uint16_t z1, float u1, float v1,
                                     int16_t x2, int16_t y2, uint16_t z2, float u2, float v2,
                                     uint8_t r, uint8_t g, uint8_t b) {
    // Compress Z to 14-bit for stability
    z0 = z0 >> 2; z1 = z1 >> 2; z2 = z2 >> 2;

    tri->x0 = x0; tri->y0 = y0;
    tri->x1 = x1; tri->y1 = y1;
    tri->x2 = x2; tri->y2 = y2;
    tri->r = r; tri->g = g; tri->b = b;
    tri->depth = z0;
    
    tri_hw_calc_bbox(tri);
    tri_hw_calc_z_gradients(tri, x0, y0, z0, x1, y1, z1, x2, y2, z2);
    tri_hw_calc_uv_gradients(tri, x0, y0, u0, v0, x1, y1, u1, v1, x2, y2, u2, v2);
}
