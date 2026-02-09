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

#ifndef HAL_SPI_LINUX_SPIDEV_H
#define HAL_SPI_LINUX_SPIDEV_H

// Includes --------------------------------------------------------------------
#include <errno.h>
#include <error.h>
#include <fcntl.h>
#include <linux/spi/spidev.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include "es_spi.h"
#include "es_types.h"
#include "esdk.h"
#include "log.h"
#include "spi_interface.h"

// Macros ----------------------------------------------------------------------
#ifdef SPI_LOG_TRACE_ENABLE
#define SPI_LOG_TRACE() HAL_LOG_TRACE()
#else
#define SPI_LOG_TRACE()
#endif

#define DEBUG_OUTPUT_8BIT

// Namespace -------------------------------------------------------------------
namespace hal {
// ===========================================================================
// ---------------------------------------------------------------------------
// spi_linux_spidev class
// ---------------------------------------------------------------------------
class spi_linux_spidev : public virtual hal::spi_interface {
 public:
  // Constructors and Destructor ---------------------------------------------
  // -------------------------------------------------------------------------
  // spi_linux_spidev
  // -------------------------------------------------------------------------
  spi_linux_spidev() {
    mDevice = -1;
    mBuf    = new uint8_t[kTransUnit + 4];
  }
  // -------------------------------------------------------------------------
  // ~spi_linux_spidev
  // -------------------------------------------------------------------------
  virtual ~spi_linux_spidev() {
    close();
    if (mBuf != NULL) delete[] mBuf;
  }
  // Member functions --------------------------------------------------------
  // -------------------------------------------------------------------------
  // open
  // -------------------------------------------------------------------------
  virtual bool open(int inIndex) {
    // Initialize parameters
    mMode  = SPI_MODE_3;
    mBits  = 32;
    mSpeed = 25 * 1000 * 1000;

    // Open device
    char name[80];
    snprintf(name, sizeof(name), "/dev/spidev2.%d", inIndex);
    mDevice = ::open(name, O_RDWR);
    if (mDevice < 0) {
      HAL_LOG_ERROR("::open(\"%s\", O_RDWR) returned error : %s", name,
                    strerror(errno));
      return false;
    }
    // SPI settings
    uint8_t mode = mMode;
    if (::ioctl(mDevice, SPI_IOC_WR_MODE, &mode) < 0) {
      HAL_LOG_ERROR("::ioctl(SPI_IOC_WR_MODE) returned error : %s",
                    strerror(errno));
      return false;
    }
    mode = mMode;
    if (::ioctl(mDevice, SPI_IOC_RD_MODE, &mode) <
        0)  // We will not use the RD mode though...
    {
      HAL_LOG_ERROR("::ioctl(SPI_IOC_RD_MODE) returned error : %s",
                    strerror(errno));
      return false;
    }
    uint8_t spiBits = mBits;
    if (::ioctl(mDevice, SPI_IOC_WR_BITS_PER_WORD, &spiBits) < 0) {
      HAL_LOG_ERROR("::ioctl(SPI_IOC_WR_BITS_PER_WORD) returned error : %s",
                    strerror(errno));
      return false;
    }
    spiBits = mBits;
    if (::ioctl(mDevice, SPI_IOC_RD_BITS_PER_WORD, &spiBits) < 0) {
      HAL_LOG_ERROR("::ioctl(SPI_IOC_RD_BITS_PER_WORD) returned error : %s",
                    strerror(errno));
      return false;
    }
    uint32_t spiSpeed = mSpeed;
    if (::ioctl(mDevice, SPI_IOC_WR_MAX_SPEED_HZ, &spiSpeed) < 0) {
      HAL_LOG_ERROR("::ioctl(SPI_IOC_WR_MAX_SPEED_HZ) returned error : %s",
                    strerror(errno));
      return false;
    }
    spiSpeed = mSpeed;
    if (::ioctl(mDevice, SPI_IOC_RD_MAX_SPEED_HZ, &spiSpeed) < 0) {
      HAL_LOG_ERROR("::ioctl(SPI_IOC_RD_MAX_SPEED_HZ) returned error : %s",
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
    if (mBuf == NULL) {
      HAL_LOG_ERROR("Internal Error : mBuf == NULL");
      return false;
    }
    struct spi_ioc_transfer trans;
    memset(&trans, 0, sizeof(struct spi_ioc_transfer));
    trans.tx_buf        = (__u64)mBuf;
    trans.speed_hz      = mSpeed;
    trans.bits_per_word = mBits;
    trans.delay_usecs   = 0;
    trans.cs_change     = 0;

    while (inSize != 0) {
      size_t len;
      if (inSize > kTransUnit)
        len = kTransUnit;
      else
        len = inSize;
      inSize -= len;

      memcpy(mBuf, inData, len);
      trans.len = len;

      if (::ioctl(mDevice, SPI_IOC_MESSAGE(1), &trans) < 1) {
        HAL_LOG_ERROR("::ioctl(SPI_IOC_WR_BITS_PER_WORD) returned error : %s",
                      strerror(errno));
        return false;
      }
      inData += len;
    }
    return true;
  }
  // -------------------------------------------------------------------------
  // read
  // -------------------------------------------------------------------------
  virtual bool read(size_t inSize, uint8 *outData) { return false; }

 protected:
  // Member variables --------------------------------------------------------
  int mDevice;
  uint8_t mBits;
  uint8_t mMode;
  uint32_t mSpeed;
  uint8_t *mBuf;
  const size_t kTransUnit = 4096;
};
};  // namespace hal

#endif  // #ifdef HAL_SPI_LINUX_SPIDEV_H
