// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2022.2 (64-bit)
// Tool Version Limit: 2019.12
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// ==============================================================
/***************************** Include Files *********************************/
#include "xmatrix_vector_mult.h"

/************************** Function Implementation *************************/
#ifndef __linux__
int XMatrix_vector_mult_CfgInitialize(XMatrix_vector_mult *InstancePtr, XMatrix_vector_mult_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->Ctrl_BaseAddress = ConfigPtr->Ctrl_BaseAddress;
    InstancePtr->IsReady = XIL_COMPONENT_IS_READY;

    return XST_SUCCESS;
}
#endif

void XMatrix_vector_mult_Start(XMatrix_vector_mult *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XMatrix_vector_mult_ReadReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_AP_CTRL) & 0x80;
    XMatrix_vector_mult_WriteReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_AP_CTRL, Data | 0x01);
}

u32 XMatrix_vector_mult_IsDone(XMatrix_vector_mult *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XMatrix_vector_mult_ReadReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_AP_CTRL);
    return (Data >> 1) & 0x1;
}

u32 XMatrix_vector_mult_IsIdle(XMatrix_vector_mult *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XMatrix_vector_mult_ReadReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_AP_CTRL);
    return (Data >> 2) & 0x1;
}

u32 XMatrix_vector_mult_IsReady(XMatrix_vector_mult *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XMatrix_vector_mult_ReadReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_AP_CTRL);
    // check ap_start to see if the pcore is ready for next input
    return !(Data & 0x1);
}

void XMatrix_vector_mult_EnableAutoRestart(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XMatrix_vector_mult_WriteReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_AP_CTRL, 0x80);
}

void XMatrix_vector_mult_DisableAutoRestart(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XMatrix_vector_mult_WriteReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_AP_CTRL, 0);
}

u32 XMatrix_vector_mult_Get_vec_in_BaseAddress(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_BASE);
}

u32 XMatrix_vector_mult_Get_vec_in_HighAddress(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_HIGH);
}

u32 XMatrix_vector_mult_Get_vec_in_TotalBytes(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_BASE + 1);
}

u32 XMatrix_vector_mult_Get_vec_in_BitWidth(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XMATRIX_VECTOR_MULT_CTRL_WIDTH_VEC_IN;
}

u32 XMatrix_vector_mult_Get_vec_in_Depth(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XMATRIX_VECTOR_MULT_CTRL_DEPTH_VEC_IN;
}

u32 XMatrix_vector_mult_Write_vec_in_Words(XMatrix_vector_mult *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XMatrix_vector_mult_Read_vec_in_Words(XMatrix_vector_mult *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_BASE + (offset + i)*4);
    }
    return length;
}

u32 XMatrix_vector_mult_Write_vec_in_Bytes(XMatrix_vector_mult *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XMatrix_vector_mult_Read_vec_in_Bytes(XMatrix_vector_mult *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_IN_BASE + offset + i);
    }
    return length;
}

u32 XMatrix_vector_mult_Get_vec_out_BaseAddress(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_BASE);
}

u32 XMatrix_vector_mult_Get_vec_out_HighAddress(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_HIGH);
}

u32 XMatrix_vector_mult_Get_vec_out_TotalBytes(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_BASE + 1);
}

u32 XMatrix_vector_mult_Get_vec_out_BitWidth(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XMATRIX_VECTOR_MULT_CTRL_WIDTH_VEC_OUT;
}

u32 XMatrix_vector_mult_Get_vec_out_Depth(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XMATRIX_VECTOR_MULT_CTRL_DEPTH_VEC_OUT;
}

u32 XMatrix_vector_mult_Write_vec_out_Words(XMatrix_vector_mult *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XMatrix_vector_mult_Read_vec_out_Words(XMatrix_vector_mult *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_BASE + (offset + i)*4);
    }
    return length;
}

u32 XMatrix_vector_mult_Write_vec_out_Bytes(XMatrix_vector_mult *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XMatrix_vector_mult_Read_vec_out_Bytes(XMatrix_vector_mult *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_VEC_OUT_BASE + offset + i);
    }
    return length;
}

u32 XMatrix_vector_mult_Get_mat_BaseAddress(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_BASE);
}

u32 XMatrix_vector_mult_Get_mat_HighAddress(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_HIGH);
}

u32 XMatrix_vector_mult_Get_mat_TotalBytes(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_BASE + 1);
}

u32 XMatrix_vector_mult_Get_mat_BitWidth(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XMATRIX_VECTOR_MULT_CTRL_WIDTH_MAT;
}

u32 XMatrix_vector_mult_Get_mat_Depth(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XMATRIX_VECTOR_MULT_CTRL_DEPTH_MAT;
}

u32 XMatrix_vector_mult_Write_mat_Words(XMatrix_vector_mult *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XMatrix_vector_mult_Read_mat_Words(XMatrix_vector_mult *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_BASE + (offset + i)*4);
    }
    return length;
}

u32 XMatrix_vector_mult_Write_mat_Bytes(XMatrix_vector_mult *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XMatrix_vector_mult_Read_mat_Bytes(XMatrix_vector_mult *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_HIGH - XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Ctrl_BaseAddress + XMATRIX_VECTOR_MULT_CTRL_ADDR_MAT_BASE + offset + i);
    }
    return length;
}

void XMatrix_vector_mult_InterruptGlobalEnable(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XMatrix_vector_mult_WriteReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_GIE, 1);
}

void XMatrix_vector_mult_InterruptGlobalDisable(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XMatrix_vector_mult_WriteReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_GIE, 0);
}

void XMatrix_vector_mult_InterruptEnable(XMatrix_vector_mult *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XMatrix_vector_mult_ReadReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_IER);
    XMatrix_vector_mult_WriteReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_IER, Register | Mask);
}

void XMatrix_vector_mult_InterruptDisable(XMatrix_vector_mult *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XMatrix_vector_mult_ReadReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_IER);
    XMatrix_vector_mult_WriteReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_IER, Register & (~Mask));
}

void XMatrix_vector_mult_InterruptClear(XMatrix_vector_mult *InstancePtr, u32 Mask) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XMatrix_vector_mult_WriteReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_ISR, Mask);
}

u32 XMatrix_vector_mult_InterruptGetEnabled(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XMatrix_vector_mult_ReadReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_IER);
}

u32 XMatrix_vector_mult_InterruptGetStatus(XMatrix_vector_mult *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XMatrix_vector_mult_ReadReg(InstancePtr->Ctrl_BaseAddress, XMATRIX_VECTOR_MULT_CTRL_ADDR_ISR);
}

