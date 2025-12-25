#include <hls_math.h>

//==============================================================================
// Matrix-Vector Multiplication and Perspective Division HLS IP
//==============================================================================
// This module performs the transformation of a 3D vertex using a 4x4 MVP matrix,
// followed by perspective division (w-divide) to produce Normalized Device Coordinates (NDC).
//
// Interfaces:
// - AXI4-Lite Slave (CTRL): Used for passing arguments and control signals (Start/Done).
//
// Operation:
// 1. Write 4x4 Matrix (MVP) to 'mat' registers (Row-major).
// 2. Write Input Vector (x, y, z) to 'vec_in' registers (w is implicitly 1.0).
// 3. Set 'ap_start' bit in Control Register.
// 4. Wait for 'ap_done' bit.
// 5. Read Output Vector (x_ndc, y_ndc, z_ndc) from 'vec_out' registers.

void matrix_vector_mult(
    float mat[16],      // 4x4 MVP Matrix (Input, Row-major)
    float vec_in[3],    // Input Vertex [x, y, z] (w=1.0 assumed)
    float vec_out[3]    // Output Vertex [x/w, y/w, z/w] (NDC)
) {
    // =========================================================
    // Interface Definition: Map ports to AXI4-Lite bundle 'CTRL'
    // =========================================================
    // 'return' port controls the block-level protocol (ap_start, ap_done, ap_idle)
    #pragma HLS INTERFACE s_axilite port=return bundle=CTRL
    
    // Map array arguments to AXI4-Lite memory-mapped registers
    #pragma HLS INTERFACE s_axilite port=mat    bundle=CTRL
    #pragma HLS INTERFACE s_axilite port=vec_in bundle=CTRL
    #pragma HLS INTERFACE s_axilite port=vec_out bundle=CTRL

    // Local buffers to optimize access and timing
    float M[4][4];
    float V[4];     // Homogeneous coordinate [x, y, z, 1.0]
    float Res[4];   // Result vector [rx, ry, rz, rw]

    //==========================================================
    // 1. Load Data
    //==========================================================
    
    // Load Matrix (Row-major)
    // PIPELINE pragma allows burst-like behavior if supported, or efficient pipelining
    Load_Matrix_Row: for(int i=0; i<4; i++) {
        Load_Matrix_Col: for(int j=0; j<4; j++) {
            #pragma HLS PIPELINE
            M[i][j] = mat[i*4 + j];
        }
    }

    // Load Input Vector and augment with w=1.0
    V[0] = vec_in[0];
    V[1] = vec_in[1];
    V[2] = vec_in[2];
    V[3] = 1.0f;

    //==========================================================
    // 2. Matrix-Vector Multiplication (Res = M * V)
    //==========================================================
    Calc_Row: for(int i=0; i<4; i++) {
        float sum = 0.0f;
        
        // Unroll inner loop to perform 4 multiplications in parallel (uses DSP slices)
        Calc_Col: for(int j=0; j<4; j++) {
            #pragma HLS UNROLL
            sum += M[i][j] * V[j];
        }
        Res[i] = sum;
    }

    //==========================================================
    // 3. Perspective Division (NDC Calculation)
    //==========================================================
    // Perform w-divide: x_ndc = x/w, y_ndc = y/w, z_ndc = z/w
    // Floating point division is expensive (latency), handled by DSP cores
    
    float w = Res[3];
    float inv_w;

    // Avoid division by zero
    if (w != 0.0f) {
        inv_w = 1.0f / w;
        vec_out[0] = Res[0] * inv_w;
        vec_out[1] = Res[1] * inv_w;
        vec_out[2] = Res[2] * inv_w; 
    } else {
        // Fallback (should not happen with valid projection matrix)
        vec_out[0] = Res[0];
        vec_out[1] = Res[1];
        vec_out[2] = Res[2];
    }
}
