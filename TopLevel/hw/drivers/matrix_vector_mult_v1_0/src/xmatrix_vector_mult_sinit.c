// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2022.2 (64-bit)
// Tool Version Limit: 2019.12
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// ==============================================================
#ifndef __linux__

#include "xstatus.h"
#include "xparameters.h"
#include "xmatrix_vector_mult.h"

extern XMatrix_vector_mult_Config XMatrix_vector_mult_ConfigTable[];

XMatrix_vector_mult_Config *XMatrix_vector_mult_LookupConfig(u16 DeviceId) {
	XMatrix_vector_mult_Config *ConfigPtr = NULL;

	int Index;

	for (Index = 0; Index < XPAR_XMATRIX_VECTOR_MULT_NUM_INSTANCES; Index++) {
		if (XMatrix_vector_mult_ConfigTable[Index].DeviceId == DeviceId) {
			ConfigPtr = &XMatrix_vector_mult_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XMatrix_vector_mult_Initialize(XMatrix_vector_mult *InstancePtr, u16 DeviceId) {
	XMatrix_vector_mult_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XMatrix_vector_mult_LookupConfig(DeviceId);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XMatrix_vector_mult_CfgInitialize(InstancePtr, ConfigPtr);
}

#endif

