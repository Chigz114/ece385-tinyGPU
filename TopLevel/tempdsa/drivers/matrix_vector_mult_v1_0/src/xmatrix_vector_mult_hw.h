// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2022.2 (64-bit)
// Tool Version Limit: 2019.12
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// ==============================================================
// CTRL
// 0x00 : Control signals
//        bit 0  - ap_start (Read/Write/COH)
//        bit 1  - ap_done (Read/COR)
//        bit 2  - ap_idle (Read)
//        bit 3  - ap_ready (Read/COR)
//        bit 7  - auto_restart (Read/Write)
//        bit 9  - interrupt (Read)
//        others - reserved
// 0x04 : Global Interrupt Enable Register
//        bit 0  - Global Interrupt Enable (Read/Write)
//        others - reserved
// 0x08 : IP Interrupt Enable Register (Read/Write)
//        bit 0 - enable ap_done interrupt (Read/Write)
//        bit 1 - enable ap_ready interrupt (Read/Write)
//        others - reserved
// 0x0c : IP Interrupt Status Register (Read/TOW)
//        bit 0 - ap_done (Read/TOW)
//        bit 1 - ap_ready (Read/TOW)
//        others - reserved
// 0x10 ~
// 0x1f : Memory 'vec_in' (3 * 32b)
//        Word n : bit [31:0] - vec_in[n]
// 0x20 ~
// 0x2f : Memory 'vec_out' (3 * 32b)
//        Word n : bit [31:0] - vec_out[n]
// 0x40 ~
// 0x7f : Memory 'mat' (16 * 32b)
//        Word n : bit [31:0] - mat[n]
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XMATRIX_VECTOR_MULT_CTRL_ADDR_AP_CTRL      0x00
#define XMATRIX_VECTOR_MULT_CTRL_ADDR_GIE          0x04
#define XMATRIX_VECTOR_MULT_CTRL_ADDR_IER          0x08
#define XMATRIX_VECTOR_MULT_CTRL_ADDR_ISR          0x0c
#define XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_BASE  0x10
#define XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_HIGH  0x1f
#define XMATRIX_VECTOR_MULT_CTRL_WIDTH_VEC_IN      32
#define XMATRIX_VECTOR_MULT_CTRL_DEPTH_VEC_IN      3
#define XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_BASE 0x20
#define XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_HIGH 0x2f
#define XMATRIX_VECTOR_MULT_CTRL_WIDTH_VEC_OUT     32
#define XMATRIX_VECTOR_MULT_CTRL_DEPTH_VEC_OUT     3
#define XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_BASE     0x40
#define XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_HIGH     0x7f
#define XMATRIX_VECTOR_MULT_CTRL_WIDTH_MAT         32
#define XMATRIX_VECTOR_MULT_CTRL_DEPTH_MAT         16

