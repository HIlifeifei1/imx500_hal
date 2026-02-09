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
#include "hal_i2c_lin.h"

#include "hal_i2c.h"

// =============================================================================
// HalI2cLin class
// =============================================================================
// Member Functions ------------------------------------------------------------
// -----------------------------------------------------------------------------
//  hal_I2C_Open
// -----------------------------------------------------------------------------
ES_API_ERROR HalI2cLin::hal_I2C_Open(esModuleHandle inModule, int inI2C_Index,
                                     int *outIndex) {
  return _hal_I2C_Open(inModule, inI2C_Index, outIndex);
}

// -----------------------------------------------------------------------------
//  hal_I2C_Close
// -----------------------------------------------------------------------------
ES_API_ERROR HalI2cLin::hal_I2C_Close(int inIndex) {
  return _hal_I2C_Close(inIndex);
}

// -----------------------------------------------------------------------------
//  hal_I2C_GetName
// -----------------------------------------------------------------------------
ES_API_ERROR HalI2cLin::hal_I2C_GetName(esModuleHandle inModule,
                                        int inI2C_Index, size_t *ioBufSize,
                                        char *outBuf) {
  return _hal_I2C_GetName(inModule, inI2C_Index, ioBufSize, outBuf);
}

// -----------------------------------------------------------------------------
//  hal_I2C_Read
// -----------------------------------------------------------------------------
ES_API_ERROR HalI2cLin::hal_I2C_Read(int inIndex, uint16 inSlaveAddr,
                                     uint8 *outData, size_t inByteCount) {
  return _hal_I2C_Read(inIndex, inSlaveAddr, outData, inByteCount);
}

// -----------------------------------------------------------------------------
//  hal_I2C_Write
// -----------------------------------------------------------------------------
ES_API_ERROR HalI2cLin::hal_I2C_Write(int inIndex, uint16 inSlaveAddr,
                                      const uint8 *inData, size_t inByteCount) {
  return _hal_I2C_Write(inIndex, inSlaveAddr, inData, inByteCount);
}

// -----------------------------------------------------------------------------
//  hal_I2C_ReadWrite
// -----------------------------------------------------------------------------
ES_API_ERROR HalI2cLin::hal_I2C_ReadWrite(int inIndex,
                                          esI2C_Transaction *ioTransaction,
                                          size_t inTransactionNum) {
  return _hal_I2C_ReadWrite(inIndex, ioTransaction, inTransactionNum);
}

// -----------------------------------------------------------------------------
//  hal_I2C_ReadRegister
// -----------------------------------------------------------------------------
ES_API_ERROR HalI2cLin::hal_I2C_ReadRegister(int inIndex, uint16 inSlaveAddr,
                                             uint32 inRegAddr,
                                             int8 inRegAddrSize, void *outData,
                                             int8 inSize) {
  return _hal_I2C_ReadRegister(inIndex, inSlaveAddr, inRegAddr, inRegAddrSize,
                               outData, inSize);
}

// -----------------------------------------------------------------------------
//  hal_I2C_WriteRegister
// -----------------------------------------------------------------------------
ES_API_ERROR HalI2cLin::hal_I2C_WriteRegister(int inIndex, uint16 inSlaveAddr,
                                              uint32 inRegAddr,
                                              int8 inRegAddrSize,
                                              const void *inData, int8 inSize) {
  return _hal_I2C_WriteRegister(inIndex, inSlaveAddr, inRegAddr, inRegAddrSize,
                                inData, inSize);
}

// -----------------------------------------------------------------------------
//  hal_I2C_WaitRegister
// -----------------------------------------------------------------------------
ES_API_ERROR HalI2cLin::hal_I2C_WaitRegister(
    int inIndex, uint16 inSlaveAddr, uint32 inRegAddr, int8 inRegAddrSize,
    const void *inData, int8 inSize, uint32 inTimeout, uint32 inInterval) {
  return _hal_I2C_WaitRegister(inIndex, inSlaveAddr, inRegAddr, inRegAddrSize,
                               inData, inSize, inTimeout, inInterval);
}

// -----------------------------------------------------------------------------
//  hal_I2C_WriteRegisterTable
// -----------------------------------------------------------------------------
ES_API_ERROR HalI2cLin::hal_I2C_WriteRegisterTable(
    int inIndex, uint16 inSlaveAddr, const esI2C_RegisterData *inTable,
    bool isA8) {
  return _hal_I2C_WriteRegisterTable(inIndex, inSlaveAddr, inTable, isA8);
}
