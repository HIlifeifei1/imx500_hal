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

#ifndef HAL_SPI_I2C_BRIDGE_H
#define HAL_SPI_I2C_BRIDGE_H

// Includes --------------------------------------------------------------------
#include <errno.h>
#include <error.h>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include "es_i2c.h"
#include "es_types.h"
#include "esdk.h"
#include "log.h"
#include "spi_interface.h"

// Macros ----------------------------------------------------------------------
#ifdef I2C_LOG_TRACE_ENABLE
#define I2C_LOG_TRACE() HAL_LOG_TRACE()
#else
#define I2C_LOG_TRACE()
#endif

#define DEBUG_OUTPUT_8BIT

// Namespace -------------------------------------------------------------------
namespace hal {
// ===========================================================================
// ---------------------------------------------------------------------------
// spi_via_i2c class
// ---------------------------------------------------------------------------
class spi_via_i2c : public virtual hal::spi_interface {
 public:
  // Constructors and Destructor ---------------------------------------------
  // -------------------------------------------------------------------------
  // spi_via_i2c
  // -------------------------------------------------------------------------
  spi_via_i2c(esI2C_Handle inHandle) {
    mHandle = inHandle;
    mBuf    = new unsigned char[kTransUnit + 2];
  }
  // -------------------------------------------------------------------------
  // ~spi_via_i2c
  // -------------------------------------------------------------------------
  virtual ~spi_via_i2c() {
    close();
    if (mBuf != NULL) delete mBuf;
  }
  // Member functions --------------------------------------------------------
  // -------------------------------------------------------------------------
  // open
  // -------------------------------------------------------------------------
  virtual bool open(int inIndex) { return true; }
  // -------------------------------------------------------------------------
  // close
  // -------------------------------------------------------------------------
  virtual bool close() { return true; }
  // -------------------------------------------------------------------------
  // getSS
  // -------------------------------------------------------------------------
  virtual bool getSS(bool *outSS) { return false; }
  // -------------------------------------------------------------------------
  // setSS
  // -------------------------------------------------------------------------
  virtual bool setSS(bool inSS) { return false; }
  // -------------------------------------------------------------------------
  // write
  // -------------------------------------------------------------------------
  virtual bool write(size_t inSize, const uint8 *inData) {
    size_t transLen;

    while (inSize != 0) {
      if (inSize > kTransUnit)
        transLen = kTransUnit;
      else
        transLen = inSize;
      inSize -= transLen;

      if (i2c_trans(transLen, inData) == false) return false;
      inData += transLen;
    }
    return true;
  }
  // -------------------------------------------------------------------------
  // read
  // -------------------------------------------------------------------------
  virtual bool read(size_t inSize, uint8 *outData) { return false; }

 protected:
  // Member variables --------------------------------------------------------
  esI2C_Handle mHandle;
  unsigned char *mBuf;
  const size_t kTransUnit = 4096;

  // -------------------------------------------------------------------------
  // i2c_trans
  // -------------------------------------------------------------------------
  virtual bool i2c_trans(size_t inSize, const uint8 *inData) {
    if (mBuf == NULL) {
      HAL_LOG_ERROR("Couldn't allocate buffer : %d", kTransUnit);
      return false;
    }
    if (inSize > kTransUnit) {
      HAL_LOG_ERROR("Internal Error (inSize > kTransUnit) : %d", inSize);
      return false;
    }

    size_t trasLen = inSize + 2;
    mBuf[0]        = 0x00;
    mBuf[1]        = 0x08;  // RegAddr 0x08 (FPGA)
    memcpy(&mBuf[2], inData, inSize);

    ES_API_ERROR result;
    result = esI2C_WriteRegister(mHandle, 0x40, 0x07, 0x10);
    if (result != ES_SUCCESS) {
      HAL_LOG_ERROR("::esI2C_WriteRegister() returned error : %s",
                    esGetErrorStr(result));
      return false;
    }
    result = esI2C_Write(mHandle, 0x40, mBuf, trasLen);
    if (result != ES_SUCCESS) {
      HAL_LOG_ERROR("::esI2C_Write() returned error : %s",
                    esGetErrorStr(result));
      return false;
    }
    result = esI2C_WriteRegister(mHandle, 0x40, 0x07, 0x00);
    if (result != ES_SUCCESS) {
      HAL_LOG_ERROR("::esI2C_WriteRegister() returned error : %s",
                    esGetErrorStr(result));
      return false;
    }
    return true;
  }
};
};  // namespace hal

#endif  // #ifdef HAL_SPI_I2C_BRIDGE_H
