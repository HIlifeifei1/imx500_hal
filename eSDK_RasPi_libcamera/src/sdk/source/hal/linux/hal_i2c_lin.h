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

#ifndef HAL_I2C_LIN_H_
#define HAL_I2C_LIN_H_

// Includes --------------------------------------------------------------------
#include "es_i2c.h"

// Implementation Functions ----------------------------------------------------
ES_API_ERROR _hal_I2C_Open(esModuleHandle inModule, int inI2C_Index,
                           int *outIndex);
ES_API_ERROR _hal_I2C_Close(int inIndex);
ES_API_ERROR _hal_I2C_GetName(esModuleHandle inModule, int inI2C_Index,
                              size_t *ioBufSize, char *outBuf);
ES_API_ERROR _hal_I2C_Read(int inIndex, uint16 inSlaveAddr, uint8 *outData,
                           size_t inByteCount);
ES_API_ERROR _hal_I2C_Write(int inIndex, uint16 inSlaveAddr,
                            const uint8 *inData, size_t inByteCount);
ES_API_ERROR _hal_I2C_ReadWrite(int inIndex, esI2C_Transaction *ioTransaction,
                                size_t inTransactionNum);
ES_API_ERROR _hal_I2C_ReadRegister(int inIndex, uint16 inSlaveAddr,
                                   uint32 inRegAddr, int8 inRegAddrSize,
                                   void *outData, int8 inSize);
ES_API_ERROR _hal_I2C_WriteRegister(int inIndex, uint16 inSlaveAddr,
                                    uint32 inRegAddr, int8 inRegAddrSize,
                                    const void *inData, int8 inSize);
ES_API_ERROR _hal_I2C_WaitRegister(int inIndex, uint16 inSlaveAddr,
                                   uint32 inRegAddr, int8 inRegAddrSize,
                                   const void *inData, int8 inSize,
                                   uint32 inTimeout, uint32 inInterval);
ES_API_ERROR _hal_I2C_WriteRegisterTable(int inIndex, uint16 inSlaveAddr,
                                         const esI2C_RegisterData *inTable,
                                         bool isA8);

// =============================================================================
// HalI2cLin class
// =============================================================================
//  Virtual testable interface class
//
class HalI2cLin {
 public:
  // Constructors and destructor -----------------------------------------------
  HalI2cLin(){};
  virtual ~HalI2cLin(){};

  // Member Functions ----------------------------------------------------------
  virtual ES_API_ERROR hal_I2C_Open(esModuleHandle inModule, int inI2C_Index,
                                    int *outIndex);
  virtual ES_API_ERROR hal_I2C_Close(int inIndex);
  virtual ES_API_ERROR hal_I2C_GetName(esModuleHandle inModule, int inI2C_Index,
                                       size_t *ioBufSize, char *outBuf);
  virtual ES_API_ERROR hal_I2C_Read(int inIndex, uint16 inSlaveAddr,
                                    uint8 *outData, size_t inByteCount);
  virtual ES_API_ERROR hal_I2C_Write(int inIndex, uint16 inSlaveAddr,
                                     const uint8 *inData, size_t inByteCount);
  virtual ES_API_ERROR hal_I2C_ReadWrite(int inIndex,
                                         esI2C_Transaction *ioTransaction,
                                         size_t inTransactionNum);
  virtual ES_API_ERROR hal_I2C_ReadRegister(int inIndex, uint16 inSlaveAddr,
                                            uint32 inRegAddr,
                                            int8 inRegAddrSize, void *outData,
                                            int8 inSize);
  virtual ES_API_ERROR hal_I2C_WriteRegister(int inIndex, uint16 inSlaveAddr,
                                             uint32 inRegAddr,
                                             int8 inRegAddrSize,
                                             const void *inData, int8 inSize);
  virtual ES_API_ERROR hal_I2C_WaitRegister(
      int inIndex, uint16 inSlaveAddr, uint32 inRegAddr, int8 inRegAddrSize,
      const void *inData, int8 inSize, uint32 inTimeout, uint32 inInterval);
  virtual ES_API_ERROR hal_I2C_WriteRegisterTable(
      int inIndex, uint16 inSlaveAddr, const esI2C_RegisterData *inTable,
      bool isA8);
};

#endif  // #ifdef HAL_I2C_LIN_H_
