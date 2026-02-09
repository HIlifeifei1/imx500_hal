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

#ifndef HAL_I2C_INTERFACE_H
#define HAL_I2C_INTERFACE_H

// Includes --------------------------------------------------------------------
#include <stdio.h>

// Namespace -------------------------------------------------------------------
namespace hal {
// ===========================================================================
// ---------------------------------------------------------------------------
// Capture interface class
// ---------------------------------------------------------------------------
class i2c_interface {
 public:
  virtual ~i2c_interface(){};

  virtual bool open(int inIndex)                                       = 0;
  virtual bool close()                                                 = 0;
  virtual bool write(uint16 inSlaveAddr, size_t inSize,
                     const uint8 *inData)                              = 0;
  virtual bool read(uint16 inSlaveAddr, size_t inSize, uint8 *outData) = 0;
  virtual bool readWrite(esI2C_Transaction *ioTransactions,
                         size_t inTransactionNum)                      = 0;
  virtual bool readRegister(uint16 inSlaveAddr, size_t inRegAddrSize,
                            uint8 *inRegAddr, size_t inSize,
                            uint8 *outData)                            = 0;
};
};  // namespace hal

#endif  // #ifdef HAL_I2C_INTERFACE_H
