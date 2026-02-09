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

#ifndef HAL_I2C_IOCTL_RDWR_H
#define HAL_I2C_IOCTL_RDWR_H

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

#include "es_types.h"
#include "i2c_interface.h"
#include "log.h"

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
// i2c_ioctl_rdwr class
// ---------------------------------------------------------------------------
class i2c_ioctl_rdwr : public virtual hal::i2c_interface {
 public:
  // Constructors and Destructor ---------------------------------------------
  // -------------------------------------------------------------------------
  // i2c_ioctl_rdwr
  // -------------------------------------------------------------------------
  i2c_ioctl_rdwr() { mDevice = -1; }
  // -------------------------------------------------------------------------
  // ~i2c_ioctl_rdwr
  // -------------------------------------------------------------------------
  virtual ~i2c_ioctl_rdwr() { close(); }
  // Member functions --------------------------------------------------------
  // -------------------------------------------------------------------------
  // open
  // -------------------------------------------------------------------------
  virtual bool open(int inIndex) {
    char name[80];

    snprintf(name, sizeof(name), "/dev/i2c-%d", inIndex);
    mDevice = ::open(name, O_RDWR);
    if (mDevice < 0) {
      HAL_LOG_ERROR("::open(\"%s\", O_RDWR) returned error : %s", name,
                    strerror(errno));
      return false;
    }
    return true;
  }
  // -------------------------------------------------------------------------
  // close
  // -------------------------------------------------------------------------
  virtual bool close() {
    if (mDevice < 0) return false;
    ::close(mDevice);
    mDevice = -1;
    return true;
  }
  // -------------------------------------------------------------------------
  // write
  // -------------------------------------------------------------------------
  virtual bool write(uint16 inSlaveAddr, size_t inSize, const uint8 *inData) {
    if (mDevice < 0) {
      HAL_LOG_ERROR("mDevice < 0");
      return false;
    }

    struct i2c_msg msgs[1]          = {};
    struct i2c_rdwr_ioctl_data data = {};

    msgs[0].addr  = inSlaveAddr;
    msgs[0].flags = 0;
    msgs[0].len   = inSize;
    msgs[0].buf   = (uint8 *)inData;

    data.msgs  = msgs;
    data.nmsgs = 1;

    if (::ioctl(mDevice, I2C_RDWR, &data) < 0) {
      HAL_LOG_ERROR("::ioctl() returned error : %s", strerror(errno));
      HAL_LOG_DUMP(inData, inSize, "inSlaveAddr = 0x%02X", (int)inSlaveAddr);
      return false;
    }
    return true;
  }
  // -------------------------------------------------------------------------
  // read
  // -------------------------------------------------------------------------
  virtual bool read(uint16 inSlaveAddr, size_t inSize, uint8 *outData) {
    if (mDevice < 0) {
      HAL_LOG_ERROR("mDevice < 0");
      return false;
    }

    struct i2c_msg msgs[1]          = {};
    struct i2c_rdwr_ioctl_data data = {};

    msgs[0].addr  = inSlaveAddr;
    msgs[0].flags = I2C_M_RD;
    msgs[0].len   = inSize;
    msgs[0].buf   = outData;

    data.msgs  = msgs;
    data.nmsgs = 1;

    if (::ioctl(mDevice, I2C_RDWR, &data) < 0) {
      HAL_LOG_ERROR("::ioctl() returned error : %s", strerror(errno));
      return false;
    }
    return true;
  }
  // -------------------------------------------------------------------------
  // readWrite
  // -------------------------------------------------------------------------
  virtual bool readWrite(esI2C_Transaction *ioTransactions,
                         size_t inTransactionNum) {
    if (mDevice < 0) {
      HAL_LOG_ERROR("mDevice < 0");
      return false;
    }

    struct i2c_msg msgsBuf[32]      = {};
    struct i2c_msg *msgsPtr         = msgsBuf;
    struct i2c_rdwr_ioctl_data data = {};

    if (inTransactionNum > 32) {
      msgsPtr = new struct i2c_msg[inTransactionNum];
      if (msgsPtr == NULL) return false;
    }

    for (size_t i = 0; i < inTransactionNum; i++) {
      msgsPtr[i].addr = ioTransactions[i].address;
      if (ioTransactions[i].isRead)
        msgsPtr[i].flags = I2C_M_RD;
      else
        msgsPtr[i].flags = 0;
      msgsPtr[i].len = ioTransactions[i].size;
      msgsPtr[i].buf = ioTransactions[i].data;
    }

    data.msgs  = msgsPtr;
    data.nmsgs = inTransactionNum;

    if (::ioctl(mDevice, I2C_RDWR, &data) < 0) {
      HAL_LOG_ERROR("::ioctl() returned error : %s", strerror(errno));
      if (inTransactionNum > 32) delete msgsPtr;
      return false;
    }

    if (inTransactionNum > 32) delete msgsPtr;

    return true;
  }
  // -------------------------------------------------------------------------
  // readRegister
  // -------------------------------------------------------------------------
  virtual bool readRegister(uint16 inSlaveAddr, size_t inRegAddrSize,
                            uint8 *inRegAddr, size_t inSize, uint8 *outData) {
    if (mDevice < 0) {
      HAL_LOG_ERROR("mDevice < 0");
      return false;
    }

    struct i2c_msg msgs[2]          = {};
    struct i2c_rdwr_ioctl_data data = {};

    msgs[0].addr  = inSlaveAddr;
    msgs[0].flags = 0;
    msgs[0].len   = inRegAddrSize;
    msgs[0].buf   = inRegAddr;

    msgs[1].addr  = inSlaveAddr;
    msgs[1].flags = I2C_M_RD;
    msgs[1].len   = inSize;
    msgs[1].buf   = outData;

    data.msgs  = msgs;
    data.nmsgs = 2;

    if (::ioctl(mDevice, I2C_RDWR, &data) < 0) {
      HAL_LOG_ERROR("::ioctl() returned error : %s", strerror(errno));
      return false;
    }
    return true;
  }

 protected:
  // Member variables --------------------------------------------------------
  int mDevice;
};
};  // namespace hal

#endif  // #ifdef HAL_I2C_IOCTL_RDWR_H
