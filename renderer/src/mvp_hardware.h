#ifndef MVP_HARDWARE_H
#define MVP_HARDWARE_H

#include "xil_io.h"
#include "xparameters.h"

// HLS Matrix Multiplier Driver
#ifndef XPAR_MATRIX_VECTOR_MULT_0_S_AXI_CTRL_BASEADDR
    #define MVP_HW_BASE 0x44B00000 // User-specified Address
#else
    #define MVP_HW_BASE XPAR_MATRIX_VECTOR_MULT_0_S_AXI_CTRL_BASEADDR
#endif

// Register Offsets (Standard HLS AXI-Lite Slave)
#define MVP_REG_CTRL        0x00
#define REG_GIE         0x04
#define REG_IER         0x08
#define REG_ISR         0x0C

// Argument Offsets
// vec_in[3]  : 0x10 ~ 0x1F (3 x 32-bit floats)
// vec_out[3] : 0x20 ~ 0x2F (3 x 32-bit floats)
// mat[16]    : 0x40 ~ 0x7F (16 x 32-bit floats)
#define REG_VEC_IN_0    0x10  // vec_in[0]
#define REG_VEC_OUT_0   0x20  // vec_out[0]
#define REG_MAT_0       0x40  // mat[0]

// Control Bits
#define CTRL_START      (1 << 0)
#define CTRL_DONE       (1 << 1)
#define CTRL_IDLE       (1 << 2)
#define CTRL_READY      (1 << 3)

// Helper for float <-> u32 bit casting
static inline u32 float_to_u32(float f) {
    return *((u32*)&f);
}

static inline float u32_to_float(u32 u) {
    return *((float*)&u);
}

// Initialize
static inline void mvp_hw_init() {
    // Ensure IP is not running
    Xil_Out32(MVP_HW_BASE + MVP_REG_CTRL, 0);
}

// Update MVP Matrix (Call this only once per frame)
static inline void mvp_hw_set_matrix(float *mat) {
    for(int i = 0; i < 16; i++) {
        Xil_Out32(MVP_HW_BASE + REG_MAT_0 + (i * 4), float_to_u32(mat[i]));
    }
}

// Transform a single vertex
// Returns: Transformed NDC vertex in vec_out
static inline void mvp_hw_transform(float x, float y, float z, float *out_x, float *out_y, float *out_z) {
    // 1. Write Input
    Xil_Out32(MVP_HW_BASE + REG_VEC_IN_0 + 0, float_to_u32(x));
    Xil_Out32(MVP_HW_BASE + REG_VEC_IN_0 + 4, float_to_u32(y));
    Xil_Out32(MVP_HW_BASE + REG_VEC_IN_0 + 8, float_to_u32(z));
    
    // 2. Start (AP_START = 1)
    Xil_Out32(MVP_HW_BASE + MVP_REG_CTRL, 1);
    
    // 3. Poll for Done
    while( !(Xil_In32(MVP_HW_BASE + MVP_REG_CTRL) & CTRL_DONE) );
    
    // 4. Read Output
    *out_x = u32_to_float(Xil_In32(MVP_HW_BASE + REG_VEC_OUT_0 + 0));
    *out_y = u32_to_float(Xil_In32(MVP_HW_BASE + REG_VEC_OUT_0 + 4));
    *out_z = u32_to_float(Xil_In32(MVP_HW_BASE + REG_VEC_OUT_0 + 8));
}

#endif // MVP_HARDWARE_H
