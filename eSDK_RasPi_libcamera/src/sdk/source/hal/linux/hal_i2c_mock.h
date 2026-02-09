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

#ifndef HAL_I2C_MOCK_H_
#define HAL_I2C_MOCK_H_

// Includes --------------------------------------------------------------------
#include "gmock/gmock.h"  // Brings in Google Mock.
#include "hal_i2c_lin.h"

// =============================================================================
// MockHalI2cLin class
// =============================================================================
//
class MockHalI2cLin : public HalI2cLin {
 public:
  MOCK_METHOD3(hal_I2C_Open, ES_API_ERROR(esModuleHandle inModule,
                                          int inI2C_Index, int *outIndex));
  MOCK_METHOD1(hal_I2C_Close, ES_API_ERROR(int inIndex));
  MOCK_METHOD4(hal_I2C_GetName,
               ES_API_ERROR(esModuleHandle inModule, int inI2C_Index,
                            size_t *ioBufSize, char *outBuf));
  MOCK_METHOD4(hal_I2C_Read, ES_API_ERROR(int inIndex, uint16 inSlaveAddr,
                                          uint8 *outData, size_t inByteCount));
  MOCK_METHOD4(hal_I2C_Write,
               ES_API_ERROR(int inIndex, uint16 inSlaveAddr,
                            const uint8 *inData, size_t inByteCount));
  MOCK_METHOD3(hal_I2C_ReadWrite,
               ES_API_ERROR(int inIndex, esI2C_Transaction *ioTransaction,
                            size_t inTransactionNum));
  MOCK_METHOD6(hal_I2C_ReadRegister,
               ES_API_ERROR(int inIndex, uint16 inSlaveAddr, uint32 inRegAddr,
                            int8 inRegAddrSize, void *outData, int8 inSize));
  MOCK_METHOD6(hal_I2C_WriteRegister,
               ES_API_ERROR(int inIndex, uint16 inSlaveAddr, uint32 inRegAddr,
                            int8 inRegAddrSize, const void *inData,
                            int8 inSize));
  MOCK_METHOD8(hal_I2C_WaitRegister,
               ES_API_ERROR(int inIndex, uint16 inSlaveAddr, uint32 inRegAddr,
                            int8 inRegAddrSize, const void *inData, int8 inSize,
                            uint32 inTimeout, uint32 inInterval));
  MOCK_METHOD4(hal_I2C_WriteRegisterTable,
               ES_API_ERROR(int inIndex, uint16 inSlaveAddr,
                            const esI2C_RegisterData *inTable, bool isA8));
};

#endif  // #ifdef HAL_I2C_MOCK_H_
