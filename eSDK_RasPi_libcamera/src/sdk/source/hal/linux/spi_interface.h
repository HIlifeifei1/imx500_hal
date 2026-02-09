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

#ifndef HAL_SPI_INTERFACE_H
#define HAL_SPI_INTERFACE_H

// Includes --------------------------------------------------------------------
#include <stdio.h>

// Namespace -------------------------------------------------------------------
namespace hal {
// ===========================================================================
// ---------------------------------------------------------------------------
// Capture interface class
// ---------------------------------------------------------------------------
class spi_interface {
 public:
  virtual ~spi_interface(){};

  virtual bool open(int inIndex)                         = 0;
  virtual bool close()                                   = 0;
  virtual bool getSS(bool *outSS)                        = 0;
  virtual bool setSS(bool inSS)                          = 0;
  virtual bool write(size_t inSize, const uint8 *inData) = 0;
  virtual bool read(size_t inSize, uint8 *outData)       = 0;
};
};  // namespace hal

#endif  // #ifdef HAL_SPI_INTERFACE_H
