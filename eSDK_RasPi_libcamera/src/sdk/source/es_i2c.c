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

// Includes --------------------------------------------------------------------
#include "es_i2c.h"

#include <stdio.h>
#include <string.h>

#include "hal_i2c.h"
#include "hal_module.h"

// Functions -------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  esI2C_Open
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_Open(esI2C_Handle *outI2C, esModuleHandle inModule,
                        int inIndex) {
  int index;
  ES_API_ERROR result = hal_CheckModuleHandle(inModule, &index);
  if (result != ES_SUCCESS) return result;

  result = hal_I2C_Open(inModule, inIndex, &index);
  if (result != ES_SUCCESS && result != ES_RESULT_HANDLE_ALREADY_OPENED)
    return result;

  HAL_I2C_GET_HANDLE(outI2C, index);

  return result;
}

// -----------------------------------------------------------------------------
//  esI2C_Close
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_Close(esI2C_Handle inI2C) {
  int index;
  HAL_I2C_CHECK_HANDLE(inI2C, &index);

  return hal_I2C_Close(index);
}

// -----------------------------------------------------------------------------
//  esI2C_GetNum
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_GetNum(esModuleHandle inModule, int *outNum) {
  int index;
  ES_API_ERROR result = hal_CheckModuleHandle(inModule, &index);
  if (result != ES_SUCCESS) return result;

  HAL_I2C_GET_HANDLE_NUM(inModule, outNum);
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esI2C_GetName
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_GetName(esModuleHandle inModule, int inIndex,
                           size_t *ioBufSize, char *outBuf) {
  int index;
  ES_API_ERROR result = hal_CheckModuleHandle(inModule, &index);
  if (result != ES_SUCCESS) return result;

  return hal_I2C_GetName(inModule, inIndex, ioBufSize, outBuf);
}

// -----------------------------------------------------------------------------
//  esI2C_Write
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_Write(esI2C_Handle inI2C, uint16 inSlaveAddr,
                         const uint8 *inData, size_t inByteCount) {
  int index;
  HAL_I2C_CHECK_HANDLE(inI2C, &index);

  return hal_I2C_Write(index, inSlaveAddr, inData, inByteCount);
}

// -----------------------------------------------------------------------------
//  esI2C_Read
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_Read(esI2C_Handle inI2C, uint16 inSlaveAddr, uint8 *outData,
                        size_t inByteCount) {
  int index;
  HAL_I2C_CHECK_HANDLE(inI2C, &index);

  return hal_I2C_Read(index, inSlaveAddr, outData, inByteCount);
}

// -----------------------------------------------------------------------------
//  esI2C_ReadWrite
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_ReadWrite(esI2C_Handle inI2C,
                             esI2C_Transaction *ioTransaction,
                             size_t inTransactionNum) {
  int index;
  HAL_I2C_CHECK_HANDLE(inI2C, &index);
  return hal_I2C_ReadWrite(index, ioTransaction, inTransactionNum);
}

// -----------------------------------------------------------------------------
//  esI2C_ReadRegister
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_ReadRegister(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                uint16 inRegAddr, uint8 *outData) {
  return esI2C_ReadRegisterEx(inI2C, inSlaveAddr, inRegAddr, 2, outData, 1);
}

// -----------------------------------------------------------------------------
//  esI2C_ReadRegister16
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_ReadRegister16(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                  uint16 inRegAddr, uint16 *outData) {
  return esI2C_ReadRegisterEx(inI2C, inSlaveAddr, inRegAddr, 2, outData, 2);
}

// -----------------------------------------------------------------------------
//  esI2C_ReadRegister32
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_ReadRegister32(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                  uint16 inRegAddr, uint32 *outData) {
  return esI2C_ReadRegisterEx(inI2C, inSlaveAddr, inRegAddr, 2, outData, 4);
}

// -----------------------------------------------------------------------------
//  esI2C_ReadRegisterA8
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_ReadRegisterA8(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                  uint8 inRegAddr, uint8 *outData) {
  return esI2C_ReadRegisterEx(inI2C, inSlaveAddr, inRegAddr, 1, outData, 1);
}

// -----------------------------------------------------------------------------
//  esI2C_ReadRegisterEx
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_ReadRegisterEx(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                  uint32 inRegAddr, int8 inRegAddrSize,
                                  void *outData, int8 inSize) {
  int index;
  HAL_I2C_CHECK_HANDLE(inI2C, &index);

  return hal_I2C_ReadRegister(index, inSlaveAddr, inRegAddr, inRegAddrSize,
                              outData, inSize);
}

// -----------------------------------------------------------------------------
//  esI2C_WriteRegister
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_WriteRegister(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                 uint16 inRegAddr, uint8 inData) {
  return esI2C_WriteRegisterEx(inI2C, inSlaveAddr, inRegAddr, 2, &inData, 1);
}

// -----------------------------------------------------------------------------
//  esI2C_WriteRegister16
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_WriteRegister16(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                   uint16 inRegAddr, uint16 inData) {
  return esI2C_WriteRegisterEx(inI2C, inSlaveAddr, inRegAddr, 2, &inData, 2);
}

// -----------------------------------------------------------------------------
//  esI2C_WriteRegister32
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_WriteRegister32(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                   uint16 inRegAddr, uint32 inData) {
  return esI2C_WriteRegisterEx(inI2C, inSlaveAddr, inRegAddr, 2, &inData, 4);
}

// -----------------------------------------------------------------------------
//  esI2C_WriteRegisterA8
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_WriteRegisterA8(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                   uint8 inRegAddr, uint8 inData) {
  return esI2C_WriteRegisterEx(inI2C, inSlaveAddr, inRegAddr, 1, &inData, 1);
}

// -----------------------------------------------------------------------------
//  esI2C_WriteRegisterEx
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_WriteRegisterEx(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                   uint32 inRegAddr, int8 inRegAddrSize,
                                   const void *inData, int8 inSize) {
  int index;
  HAL_I2C_CHECK_HANDLE(inI2C, &index);
  return hal_I2C_WriteRegister(index, inSlaveAddr, inRegAddr, inRegAddrSize,
                               inData, inSize);
}

// -----------------------------------------------------------------------------
//  esI2C_WaitRegister
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_WaitRegister(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                uint16 inRegAddr, uint8 inData,
                                uint32 inTimeout, uint32 inInterval) {
  return esI2C_WaitRegisterEx(inI2C, inSlaveAddr, inRegAddr, 2, &inData, 1,
                              inTimeout, inInterval);
}

// -----------------------------------------------------------------------------
//  esI2C_WaitRegisterA8
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_WaitRegisterA8(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                  uint8 inRegAddr, uint8 inData,
                                  uint32 inTimeout, uint32 inInterval) {
  return esI2C_WaitRegisterEx(inI2C, inSlaveAddr, inRegAddr, 1, &inData, 1,
                              inTimeout, inInterval);
}

// -----------------------------------------------------------------------------
//  esI2C_WaitRegisterEx
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_WaitRegisterEx(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                  uint32 inRegAddr, int8 inRegAddrSize,
                                  const void *inData, int8 inSize,
                                  uint32 inTimeout, uint32 inInterval) {
  int index;
  HAL_I2C_CHECK_HANDLE(inI2C, &index);

  return hal_I2C_WaitRegister(index, inSlaveAddr, inRegAddr, inRegAddrSize,
                              inData, inSize, inTimeout, inInterval);
}

// -----------------------------------------------------------------------------
//  esI2C_WriteRegisterTable
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_WriteRegisterTable(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                      const esI2C_RegisterData *inTable) {
  int index;
  HAL_I2C_CHECK_HANDLE(inI2C, &index);

  return hal_I2C_WriteRegisterTable(index, inSlaveAddr, inTable, false);
}

// -----------------------------------------------------------------------------
//  esI2C_WriteRegisterTableA8
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_WriteRegisterTableA8(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                        const esI2C_RegisterData *inTable) {
  int index;
  HAL_I2C_CHECK_HANDLE(inI2C, &index);

  return hal_I2C_WriteRegisterTable(index, inSlaveAddr, inTable, true);
}

// -----------------------------------------------------------------------------
//  hal_IMX500_DBG_SetNotificationFunctionDLog
// -----------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_DBG_SetNotificationFunctionDLog(
    void (*inFunc)(void *)) {
  hal_DBG_SetNotificationFunctionDLog(inFunc);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esI2C_DBG_SetPrintI2C
// -----------------------------------------------------------------------------
ES_API_ERROR esI2C_DBG_SetPrintI2C(bool isDbg) {
  hal_DBG_SetPrintI2C(isDbg);

  return ES_SUCCESS;
}
