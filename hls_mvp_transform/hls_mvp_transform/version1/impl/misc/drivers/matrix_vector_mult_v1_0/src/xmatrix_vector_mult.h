// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2022.2 (64-bit)
// Tool Version Limit: 2019.12
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// ==============================================================
#ifndef XMATRIX_VECTOR_MULT_H
#define XMATRIX_VECTOR_MULT_H

#ifdef __cplusplus
extern "C" {
#endif

/***************************** Include Files *********************************/
#ifndef __linux__
#include "xil_types.h"
#include "xil_assert.h"
#include "xstatus.h"
#include "xil_io.h"
#else
#include <stdint.h>
#include <assert.h>
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stddef.h>
#endif
#include "xmatrix_vector_mult_hw.h"

/**************************** Type Definitions ******************************/
#ifdef __linux__
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
#else
typedef struct {
    u16 DeviceId;
    u64 Ctrl_BaseAddress;
} XMatrix_vector_mult_Config;
#endif

typedef struct {
    u64 Ctrl_BaseAddress;
    u32 IsReady;
} XMatrix_vector_mult;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XMatrix_vector_mult_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XMatrix_vector_mult_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XMatrix_vector_mult_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XMatrix_vector_mult_ReadReg(BaseAddress, RegOffset) \
    *(volatile u32*)((BaseAddress) + (RegOffset))

#define Xil_AssertVoid(expr)    assert(expr)
#define Xil_AssertNonvoid(expr) assert(expr)

#define XST_SUCCESS             0
#define XST_DEVICE_NOT_FOUND    2
#define XST_OPEN_DEVICE_FAILED  3
#define XIL_COMPONENT_IS_READY  1
#endif

/************************** Function Prototypes *****************************/
#ifndef __linux__
int XMatrix_vector_mult_Initialize(XMatrix_vector_mult *InstancePtr, u16 DeviceId);
XMatrix_vector_mult_Config* XMatrix_vector_mult_LookupConfig(u16 DeviceId);
int XMatrix_vector_mult_CfgInitialize(XMatrix_vector_mult *InstancePtr, XMatrix_vector_mult_Config *ConfigPtr);
#else
int XMatrix_vector_mult_Initialize(XMatrix_vector_mult *InstancePtr, const char* InstanceName);
int XMatrix_vector_mult_Release(XMatrix_vector_mult *InstancePtr);
#endif

void XMatrix_vector_mult_Start(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_IsDone(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_IsIdle(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_IsReady(XMatrix_vector_mult *InstancePtr);
void XMatrix_vector_mult_EnableAutoRestart(XMatrix_vector_mult *InstancePtr);
void XMatrix_vector_mult_DisableAutoRestart(XMatrix_vector_mult *InstancePtr);

u32 XMatrix_vector_mult_Get_vec_in_BaseAddress(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Get_vec_in_HighAddress(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Get_vec_in_TotalBytes(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Get_vec_in_BitWidth(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Get_vec_in_Depth(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Write_vec_in_Words(XMatrix_vector_mult *InstancePtr, int offset, word_type *data, int length);
u32 XMatrix_vector_mult_Read_vec_in_Words(XMatrix_vector_mult *InstancePtr, int offset, word_type *data, int length);
u32 XMatrix_vector_mult_Write_vec_in_Bytes(XMatrix_vector_mult *InstancePtr, int offset, char *data, int length);
u32 XMatrix_vector_mult_Read_vec_in_Bytes(XMatrix_vector_mult *InstancePtr, int offset, char *data, int length);
u32 XMatrix_vector_mult_Get_vec_out_BaseAddress(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Get_vec_out_HighAddress(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Get_vec_out_TotalBytes(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Get_vec_out_BitWidth(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Get_vec_out_Depth(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Write_vec_out_Words(XMatrix_vector_mult *InstancePtr, int offset, word_type *data, int length);
u32 XMatrix_vector_mult_Read_vec_out_Words(XMatrix_vector_mult *InstancePtr, int offset, word_type *data, int length);
u32 XMatrix_vector_mult_Write_vec_out_Bytes(XMatrix_vector_mult *InstancePtr, int offset, char *data, int length);
u32 XMatrix_vector_mult_Read_vec_out_Bytes(XMatrix_vector_mult *InstancePtr, int offset, char *data, int length);
u32 XMatrix_vector_mult_Get_mat_BaseAddress(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Get_mat_HighAddress(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Get_mat_TotalBytes(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Get_mat_BitWidth(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Get_mat_Depth(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_Write_mat_Words(XMatrix_vector_mult *InstancePtr, int offset, word_type *data, int length);
u32 XMatrix_vector_mult_Read_mat_Words(XMatrix_vector_mult *InstancePtr, int offset, word_type *data, int length);
u32 XMatrix_vector_mult_Write_mat_Bytes(XMatrix_vector_mult *InstancePtr, int offset, char *data, int length);
u32 XMatrix_vector_mult_Read_mat_Bytes(XMatrix_vector_mult *InstancePtr, int offset, char *data, int length);

void XMatrix_vector_mult_InterruptGlobalEnable(XMatrix_vector_mult *InstancePtr);
void XMatrix_vector_mult_InterruptGlobalDisable(XMatrix_vector_mult *InstancePtr);
void XMatrix_vector_mult_InterruptEnable(XMatrix_vector_mult *InstancePtr, u32 Mask);
void XMatrix_vector_mult_InterruptDisable(XMatrix_vector_mult *InstancePtr, u32 Mask);
void XMatrix_vector_mult_InterruptClear(XMatrix_vector_mult *InstancePtr, u32 Mask);
u32 XMatrix_vector_mult_InterruptGetEnabled(XMatrix_vector_mult *InstancePtr);
u32 XMatrix_vector_mult_InterruptGetStatus(XMatrix_vector_mult *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
