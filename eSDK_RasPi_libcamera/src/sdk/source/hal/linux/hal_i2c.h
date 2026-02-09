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

#ifndef HAL_I2C_H_
#define HAL_I2C_H_

// Includes --------------------------------------------------------------------
#include "es_i2c.h"

// Macros ----------------------------------------------------------------------
#define HAL_I2C_HANDLE_KEY ((HAL_HANDLE_BASE_KEY << 4) + 4)
#define HAL_I2C_HANDLE_NUM 1
#define HAL_I2C_CHECK_INDEX_RANGE(index)                      \
  {                                                           \
    if (index < 0) return ES_INVALID_PARAM_ERROR;             \
    if (index > HAL_I2C_HANDLE_NUM) return ES_INTERNAL_ERROR; \
  }
#define HAL_I2C_CHECK_HANDLE(handle, index)                              \
  {                                                                      \
    if (handle != &(gI2CHandles[0])) return ES_INVALID_PARAM_ERROR;      \
    *(index) = hal_CheckHandle(*((uint32 *)handle), HAL_I2C_HANDLE_KEY); \
    HAL_I2C_CHECK_INDEX_RANGE(*(index))                                  \
  }
#define HAL_I2C_GET_HANDLE(handle, index) \
  { *(handle) = &(gI2CHandles[index]); }
#define HAL_I2C_GET_HANDLE_NUM(handle, num) \
  { *(num) = HAL_I2C_HANDLE_NUM; }

// Testing Helper Functions ----------------------------------------------------
// we want these functions opaque so c compilation units work correctly
ES_API_ERROR InjectI2cInterface(void *pInterface);

// Global Variables ------------------------------------------------------------
extern const uint32 gI2CHandles[HAL_I2C_HANDLE_NUM];

// Functions -------------------------------------------------------------------
ES_API_ERROR hal_I2C_Open(esModuleHandle inModule, int inI2C_Index,
                          int *outIndex);
ES_API_ERROR hal_I2C_Close(int inIndex);
ES_API_ERROR hal_I2C_GetName(esModuleHandle inModule, int inI2C_Index,
                             size_t *ioBufSize, char *outBuf);
ES_API_ERROR hal_I2C_Read(int inIndex, uint16 inSlaveAddr, uint8 *outData,
                          size_t inByteCount);
ES_API_ERROR hal_I2C_Write(int inIndex, uint16 inSlaveAddr, const uint8 *inData,
                           size_t inByteCount);
ES_API_ERROR hal_I2C_ReadWrite(int inIndex, esI2C_Transaction *ioTransaction,
                               size_t inTransactionNum);
ES_API_ERROR hal_I2C_ReadRegister(int inIndex, uint16 inSlaveAddr,
                                  uint32 inRegAddr, int8 inRegAddrSize,
                                  void *outData, int8 inSize);
ES_API_ERROR hal_I2C_WriteRegister(int inIndex, uint16 inSlaveAddr,
                                   uint32 inRegAddr, int8 inRegAddrSize,
                                   const void *inData, int8 inSize);
ES_API_ERROR hal_I2C_WaitRegister(int inIndex, uint16 inSlaveAddr,
                                  uint32 inRegAddr, int8 inRegAddrSize,
                                  const void *inData, int8 inSize,
                                  uint32 inTimeout, uint32 inInterval);
ES_API_ERROR hal_I2C_WriteRegisterTable(int inIndex, uint16 inSlaveAddr,
                                        const esI2C_RegisterData *inTable,
                                        bool isA8);
ES_API_ERROR hal_DBG_SetNotificationFunctionDLog(void (*inFunc)(void *));
ES_API_ERROR hal_DBG_SetPrintI2C(bool isDbg);
#endif  // #ifdef HAL_I2C_H_
