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

#ifndef HAL_DEVICE_H_
#define HAL_DEVICE_H_

// Includes --------------------------------------------------------------------
#include "device/es_imx500.h"
#include "es_device.h"
#include "es_i2c.h"
#include "es_spi.h"
#include "hal_module.h"

// Macros ----------------------------------------------------------------------
#define HAL_DEVICE_HANDLE_KEY ((HAL_HANDLE_BASE_KEY << 4) + 4)
#define HAL_DEVICE_HANDLE_NUM 1
#define HAL_DEVICE_CHECK_INDEX_RANGE(index)                      \
  {                                                              \
    if (index < 0) return ES_INVALID_PARAM_ERROR;                \
    if (index > HAL_DEVICE_HANDLE_NUM) return ES_INTERNAL_ERROR; \
  }
#define HAL_DEVICE_GET_HANDLE_INDEX(handle, index) \
  { *(index) = hal_CheckHandle(*((uint32 *)handle), HAL_DEVICE_HANDLE_KEY); }
#define HAL_DEVICE_CHECK_HANDLE(handle, index)                         \
  {                                                                    \
    if (handle != &(gDeviceHandles[0])) return ES_INVALID_PARAM_ERROR; \
    HAL_DEVICE_GET_HANDLE_INDEX(handle, index)                         \
    HAL_DEVICE_CHECK_INDEX_RANGE(*(index))                             \
  }
#define HAL_DEVICE_GET_HANDLE(handle, index) \
  { *(handle) = &(gDeviceHandles[index]); }
#define HAL_DEVICE_GET_HANDLE_NUM(handle, num) \
  { *(num) = HAL_DEVICE_HANDLE_NUM; }
#define HAL_DEVICE_CHECK_IS_OPEND(index)               \
  {                                                    \
    ES_API_ERROR M_result = hal_DeviceIsOpened(index); \
    if (M_result != ES_SUCCESS) return M_result;       \
  }
//
// IMX500 related macros
#define HAL_DEVICE_CHECK_IMX500(index)             \
  {                                                \
    if (index != 0) return ES_INVALID_PARAM_ERROR; \
  }
#define HAL_DEVICE_CHECK_IMX500_HANDLE(handle, index) \
  {                                                   \
    HAL_DEVICE_CHECK_HANDLE(handle, index)            \
    HAL_DEVICE_CHECK_IS_OPEND(*(index))               \
    HAL_DEVICE_CHECK_IMX500(*(index))                 \
  }
#define HAL_IMX500_GET_I2C_HANDLE(device, i2c)       \
  {                                                  \
    int index;                                       \
    ES_API_ERROR result;                             \
    HAL_DEVICE_CHECK_IMX500_HANDLE(device, &index);  \
    result = hal_DeviceGetI2C_Handle(index, i2c, 0); \
    HANDLE_ES_API_ERROR(result);                     \
  }

// For debugging (TODO : move the following definitions to another appropriate
// place)
#define HANDLE_ES_API_ERROR(result)          \
  {                                          \
    if (result != ES_SUCCESS) return result; \
  }
#define ES_API_ERROR_EXIT(proc)  \
  {                              \
    ES_API_ERROR result;         \
    result = proc;               \
    HANDLE_ES_API_ERROR(result); \
  }

#define _LOG_AT_STRINGIFY(x) #x
#define _LOG_AT_TOSTRING(x)  _LOG_AT_STRINGIFY(x)
#define _LOG_AT              _LOG_AT_TOSTRING(__FILE__) ":" _LOG_AT_TOSTRING(__LINE__)
#define _LOG_LOCATION_MACRO  "(" _LOG_AT ")"
#define _FUNC_NAME_MACRO     __PRETTY_FUNCTION__
#define _FUNC_CALL_LOG(FUNC_NAME, RESULT) \
  { printf(FUNC_NAME ", %d\n", RESULT); }

// Global Variables ------------------------------------------------------------
extern const uint32 gDeviceHandles[HAL_DEVICE_HANDLE_NUM];

// Functions -------------------------------------------------------------------
ES_API_ERROR hal_DeviceOpen(esModuleHandle inModule, int inDeviceIndex,
                            int *outIndex);
ES_API_ERROR hal_DeviceClose(int inIndex);
ES_API_ERROR hal_DeviceGetID(esModuleHandle inModule, int inDeviceIndex,
                             uint32 *outID);
ES_API_ERROR hal_DeviceGetType(esModuleHandle inModule, int inDeviceIndex,
                               ES_DEVICE_TYPE *outType);
ES_API_ERROR hal_DeviceGetName(esModuleHandle inModule, int inDeviceIndex,
                               size_t *ioBufSize, char *outBuf);
ES_API_ERROR hal_DeviceIsOpened(int inIndex);
ES_API_ERROR hal_DeviceGetModuleHandle(int inIndex, esModuleHandle *outModule);
ES_API_ERROR hal_DeviceGetI2C_Handle(int inIndex, esI2C_Handle *outI2C,
                                     int inI2C_Index);
ES_API_ERROR hal_DeviceGetSPI_Handle(int inIndex, esSPI_Handle *outSPI,
                                     int inSPI_Index);
ES_API_ERROR hal_DeviceGetCommandData(int inIndex, int *outCommandData);
ES_API_ERROR hal_DeviceSetCommandData(int inIndex, int inCommandData);
ES_API_ERROR hal_DeviceGetPowerState(int inIndex, ES_POWER_STATE *outState);
ES_API_ERROR hal_DeviceSetPowerState(int inIndex, ES_POWER_STATE inState);
ES_API_ERROR hal_DeviceSetSPIMode(int inIndex, bool isMaster);
ES_API_ERROR hal_DeviceReset(int inIndex);

//  IMX500 related
ES_API_ERROR hal_IMX500_Init(int inIndex, uint32 inINCK);
ES_API_ERROR hal_IMX500_ISP_Init(int inIndex, ES_IMX500_ISP_SETTING inSetting);
ES_API_ERROR hal_IMX500_GetImagingOnlyMode(int inIndex, bool *outEnable);
ES_API_ERROR hal_IMX500_SetImagingOnlyMode(int inIndex, bool inEnable);
ES_API_ERROR hal_IMX500_SetINCK(int inIndex, uint32 inINCK);
ES_API_ERROR hal_IMX500_GetINCK(int inIndex, uint32 *outINCK);

ES_API_ERROR hal_IMX500_WDT_SetNotificationFunction(int inIndex,
                                                    int (*inFunc)(void *),
                                                    void *inUserData);
ES_API_ERROR hal_IMX500_SPI_M_SetDivTransferSettings(int inIndex,
                                                     uint32 inTransMaxSize,
                                                     uint8 inResumeSkipCount);
ES_API_ERROR hal_IMX500_SPI_M_GetReadTimeout(int inIndex, int *outReadTimeout);
ES_API_ERROR hal_IMX500_SPI_M_SetReadTimeout(int inIndex, int inReadTimeout);

#ifdef HAL_USE_LIBCAMERA
ES_API_ERROR hal_IMX500_libcamera_SetEmbeddedLineHeight(int32 inHeight);
#endif

#endif  // #ifdef HAL_DEVICE_H_
