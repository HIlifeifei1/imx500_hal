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
#include "hal_spi.h"

#include <string.h>
#include <syslog.h>
#include "es_i2c.h"
#include "hal_globals.h"
#include "hal_module.h"
#include "spi_linux_spidev.h"
#include "spi_via_i2c.h"

// Macros ----------------------------------------------------------------------
#define HAL_SPI_HANDLE_KEY0  ((HAL_SPI_HANDLE_KEY << 4) + 0)
#define HAL_SPI_HANDLE_KEY1  ((HAL_SPI_HANDLE_KEY << 4) + 1)
#define HAL_SPI_DEVICE_INDEX 0
#define HAL_SPI_CHECK_IS_OPEND(index)                                    \
  {                                                                      \
    if (gSPIStates[index].openCount == 0) return ES_INVALID_PARAM_ERROR; \
    if (gSPIStates[index].spi == NULL) return ES_INTERNAL_ERROR;         \
  }

// Typedefs --------------------------------------------------------------------
typedef struct {
  uint32  openCount;
  esI2C_Handle    i2cHandle;
  hal::spi_interface  *spi;
  int slave_fd;
} esSPIHandleState;

// Macros ----------------------------------------------------------------------
#define SPI_SLAVE_IOCTL_SIZE (512)

#define IMX500SF_SPI_DRV_MAX_SPEED  1000000
#define IMX500SF_SPI_DRV_MODE       SPI_MODE_3
#define IMX500SF_SPI_DRV_TRANS_BIT_WIDTH    8
#define IMX500SF_SPI_DRV_DELAY              0
#define IMX500SF_SPI_CS_CHANGE              0

// Global Variables ------------------------------------------------------------
const uint32        gSPIHandles[HAL_SPI_HANDLE_NUM] = {HAL_SPI_HANDLE_KEY0};
esSPIHandleState    gSPIStates[HAL_SPI_HANDLE_NUM] = {{0, NULL, NULL}};
const char          *gSPIName = "/dev/spidev0.0";
static const char   *slaveSPIName = "/dev/spidev1.0";

void (*gCallback)(void *, size_t, void *) = NULL;
void *gCallbackUserData                   = NULL;

// Functions -------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  hal_SPI_Open
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_Open(esModuleHandle inModule, int inSPI_Index,
                          int *outIndex) {
  HAL_SPI_CHECK_INDEX_RANGE(inSPI_Index)

  if (gSPIStates[inSPI_Index].openCount != 0) {
    gSPIStates[inSPI_Index].openCount++;
    *outIndex = inSPI_Index;
    return ES_RESULT_HANDLE_ALREADY_OPENED;
  }

  if (gSPIStates[inSPI_Index].spi != NULL) return ES_INTERNAL_ERROR;

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  result = esI2C_Open(&i2cHandle, inModule, 0);
  if (result != ES_SUCCESS && result != ES_RESULT_HANDLE_ALREADY_OPENED)
    return result;

  if (gSDKParams.platform_type == ES_RASPI_LUCID_TYPE2A)
    gSPIStates[inSPI_Index].spi = new hal::spi_via_i2c(i2cHandle);
  else
    gSPIStates[inSPI_Index].spi = new hal::spi_linux_spidev();
  if (gSPIStates[inSPI_Index].spi == NULL) return ES_INTERNAL_ERROR;
  if (gSPIStates[inSPI_Index].spi->open(HAL_SPI_DEVICE_INDEX) == false) {
    delete gSPIStates[inSPI_Index].spi;
    gSPIStates[inSPI_Index].spi = NULL;
    return ES_OS_ERROR;
  }
  int fd = open(slaveSPIName, O_RDWR);
  if (fd < 0) {
    return ES_OS_ERROR;
  }
  int ret;
  uint8_t spi_mode        = SPI_MODE_3;
  uint8_t bits            = IMX500SF_SPI_DRV_TRANS_BIT_WIDTH;
  uint32_t spi_speed      = IMX500SF_SPI_DRV_MAX_SPEED;
  ret = ioctl(fd, SPI_IOC_WR_MODE, &spi_mode);
  if (ret != 0) {
    return ES_OS_ERROR;
  }
  ret = ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits);
  if (ret != 0) {
    return ES_OS_ERROR;
  }
  ret = ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &spi_speed);
  if (ret != 0) {
    return ES_OS_ERROR;
  }

  gSPIStates[inSPI_Index].slave_fd = fd;

  gSPIStates[inSPI_Index].i2cHandle = i2cHandle;
  gSPIStates[inSPI_Index].openCount = 1;
  *outIndex                         = inSPI_Index;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_SPI_Close
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_Close(int inIndex) {
  HAL_SPI_CHECK_IS_OPEND(inIndex);

  if (gSPIStates[inIndex].openCount != 1) {
    gSPIStates[inIndex].openCount--;
    return ES_SUCCESS;
  }
  close(gSPIStates[inIndex].slave_fd);

  delete gSPIStates[inIndex].spi;
  esI2C_Close(gSPIStates[inIndex].i2cHandle);

  gSPIStates[inIndex].i2cHandle = NULL;
  gSPIStates[inIndex].spi       = NULL;
  gSPIStates[inIndex].openCount = 0;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_SPI_GetName
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_GetName(esModuleHandle inModule, int inSPI_Index,
                             size_t *ioBufSize, char *outBuf) {
  HAL_SPI_CHECK_INDEX_RANGE(inSPI_Index)

  size_t len = strlen(gSPIName) + 1;
  if (outBuf == NULL) {
    *ioBufSize = len;
    return ES_SUCCESS;
  }
  if (*ioBufSize < len) return ES_INVALID_PARAM_ERROR;

  memcpy(outBuf, gSPIName, len);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_SPI_GetSS
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_GetSS(int inIndex, bool *outSS) {
  HAL_SPI_CHECK_IS_OPEND(inIndex);
  return ES_NOT_SUPPORTED;
}

// -----------------------------------------------------------------------------
//  hal_SPI_SetSS
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_SetSS(int inIndex, bool inSS) {
  HAL_SPI_CHECK_IS_OPEND(inIndex);
  return ES_NOT_SUPPORTED;
}

// -----------------------------------------------------------------------------
//  hal_SPI_SetCallback
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_SetCallback(int inIndex,
                                 void (*inCallback)(void *, size_t, void *),
                                 void *inCallbackUserData)
{
  gCallback         = inCallback;
  gCallbackUserData = inCallbackUserData;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_SPI_SetAsyncCallback
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_SetAsyncCallback(int inIndex, void (*inCallback)(void *)) {
  HAL_SPI_CHECK_IS_OPEND(inIndex);
  return ES_NOT_SUPPORTED;
}

// -----------------------------------------------------------------------------
//  hal_SPI_GetReadTimeout
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_GetReadTimeout(int inIndex, int *outReadTimeout) {
  HAL_SPI_CHECK_IS_OPEND(inIndex);
  return ES_NOT_SUPPORTED;
}

// -----------------------------------------------------------------------------
//  hal_SPI_SetReadTimeout
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_SetReadTimeout(int inIndex, int inReadTimeout) {
  HAL_SPI_CHECK_IS_OPEND(inIndex);
  return ES_NOT_SUPPORTED;
}

// -----------------------------------------------------------------------------
//  hal_SPI_Write
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_Write(int inIndex, size_t *ioDataSize,
                           const void *inData) {
  HAL_SPI_CHECK_IS_OPEND(inIndex);

  if (gSPIStates[inIndex].spi->write(*ioDataSize, (const uint8 *)inData) ==
      false)
    return ES_OS_ERROR;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_SPI_Read
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_Read(int inIndex, size_t *ioDataSize, void *outData) {
  HAL_SPI_CHECK_IS_OPEND(inIndex);
  size_t received = 0;
  while (received < *ioDataSize) {
    unsigned int remain = *ioDataSize - received;
    unsigned int len = 0;
    if (SPI_SLAVE_IOCTL_SIZE <= remain) {
      len = SPI_SLAVE_IOCTL_SIZE;
    } else {
      len = remain;
    }
    int fd = gSPIStates[inIndex].slave_fd;

    struct spi_ioc_transfer tr;
    memset(&tr, 0, sizeof(struct spi_ioc_transfer));
    tr.tx_buf        = (unsigned long)NULL;
    tr.rx_buf        = (unsigned long)outData + received;
    tr.len           = len;
    tr.delay_usecs   = IMX500SF_SPI_DRV_DELAY;
    tr.speed_hz      = IMX500SF_SPI_DRV_MAX_SPEED;
    tr.bits_per_word = IMX500SF_SPI_DRV_TRANS_BIT_WIDTH;
    tr.cs_change     = IMX500SF_SPI_CS_CHANGE;

    int ret = ioctl(fd, SPI_IOC_MESSAGE(1), &tr);
    if (ret < 1) {
      syslog(LOG_ERR, "%s %d ret:%d\n", __func__, __LINE__, ret);
      return ES_OS_ERROR;
    }
    if (gCallback) {
      gCallback(NULL, 0, gCallbackUserData); // for IMX500 handshake
    }
    received += len;
    syslog(LOG_INFO, "%s received:%zu/%zu\n", __func__, received, *ioDataSize);
  }
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_SPI_AsyncRead
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_AsyncRead(int inIndex, void *inBufPtr, size_t inBufSize,
                               void *inCallbackUserData) {
  HAL_SPI_CHECK_IS_OPEND(inIndex);
  return ES_NOT_SUPPORTED;
}

// -----------------------------------------------------------------------------
//  hal_SPI_AsyncWait
// -----------------------------------------------------------------------------
ES_API_ERROR hal_SPI_AsyncWait(int inIndex, size_t *outDataSize,
                               int32 inTimeout) {
  HAL_SPI_CHECK_IS_OPEND(inIndex);
  return ES_NOT_SUPPORTED;
}
