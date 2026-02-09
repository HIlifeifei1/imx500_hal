/*
 * Copyright 2023 Sony Semiconductor Solutions Corporation.
 *
 * This is UNPUBLISHED PROPRIETARY SOURCE CODE of Sony Semiconductor
 * Solutions Corporation.
 * No part of this file may be copied, modified, sold, and distributed in any
 * form or by any means without prior explicit permission in writing from
 * Sony Semiconductor Solutions Corporation.
 *
 */

#ifndef HAL_MODULE_H_
#define HAL_MODULE_H_

// Includes --------------------------------------------------------------------
#include "es_device.h"
#include "es_module.h"

// Macros ----------------------------------------------------------------------
#define HAL_HANDLE_BASE_KEY   0x4C5544  // 'L', 'C', 'D'
#define HAL_MODULE_HANDLE_KEY ((HAL_HANDLE_BASE_KEY << 4) + 1)
#define HAL_MODULE_HANDLE_NUM 1
#define HAL_MODULE_CHECK_INDEX_RANGE(index)                      \
  {                                                              \
    if (index < 0) return ES_INVALID_PARAM_ERROR;                \
    if (index > HAL_MODULE_HANDLE_NUM) return ES_INTERNAL_ERROR; \
  }
#define HAL_MODULE_CHECK_HANDLE(handle, index)                              \
  {                                                                         \
    if (handle != &(gModuleHandles[0])) return ES_INVALID_PARAM_ERROR;      \
    *(index) = hal_CheckHandle(*((uint32 *)handle), HAL_MODULE_HANDLE_KEY); \
    HAL_MODULE_CHECK_INDEX_RANGE(*(index))                                  \
  }
#define HAL_MODULE_GET_HANDLE(handle, index) \
  { *(handle) = &(gModuleHandles[index]); }
#define HAL_MODULE_GET_HANDLE_NUM(num) \
  { *(num) = HAL_MODULE_HANDLE_NUM; }

// Global Variables ------------------------------------------------------------
extern const uint32 gModuleHandles[HAL_MODULE_HANDLE_NUM];

// Functions -------------------------------------------------------------------
int hal_CheckHandle(uint32 inHandle, uint32 inKEY);
ES_API_ERROR hal_CheckModuleHandle(esModuleHandle inModule, int *outIndex);
ES_API_ERROR hal_CheckModuleIndex(int inModuleIndex);
ES_API_ERROR hal_ModuleOpen(int inModuleIndex, int *outIndex);
ES_API_ERROR hal_ModuleClose(int inIndex);
ES_API_ERROR hal_ModuleAddDeviceHandle(esModuleHandle inModule,
                                       esDeviceHandle inDevice);
ES_API_ERROR hal_ModuleRemoveDeviceHandle(esModuleHandle inModule,
                                          esDeviceHandle inDevice);
ES_API_ERROR hal_ModuleGetType(int inModuleIndex, ES_MODULE_TYPE *outType);
ES_API_ERROR hal_ModuleGetName(int inModuleIndex, size_t *ioBufSize,
                               char *outBuf);
ES_API_ERROR hal_ModuleGetPowerState(int inIndex, ES_POWER_STATE *outState);
ES_API_ERROR hal_ModuleSetPowerState(int inIndex, ES_POWER_STATE inState);
ES_API_ERROR hal_ModuleReset(int inIndex);
ES_API_ERROR hal_ModuleGetLEDs(int inIndex, uint32 *outState);
ES_API_ERROR hal_ModuleSetLEDs(int inIndex, uint32 inState);

ES_API_ERROR hal_ModuleWriteEEPROM(int inIndex, uint32 inDeviceIndex,
                                   const uint8 *inData, size_t inOffset,
                                   size_t inByteCount);
ES_API_ERROR hal_ModuleReadEEPROM(int inIndex, uint32 inDeviceIndex,
                                  uint8 *outData, size_t inOffset,
                                  size_t inByteCount);
ES_API_ERROR hal_ModuleSetNotificationFunction(int inIndex,
                                               int (*inFunc)(void *, bool),
                                               void *inUserData);
ES_API_ERROR hol_ModuleGetInputPinStatus(int inIndex,
                                         ES_MODULE_INPUT_PIN inInputPin,
                                         bool *outStatus);
ES_API_ERROR hal_ModuleSetInputPinNotificationFunction(
    int inIndex, ES_MODULE_INPUT_PIN inInputPin,
    ES_MODULE_INPUT_INT_TYPE inIntType, int (*inFunc)(void *, bool),
    void *inUserData);

#endif  // #ifdef HAL_MODULE_H_
