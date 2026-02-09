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
#include <stdio.h>
#include <string.h>
#include <unistd.h>
//
#ifdef ESDK_RASPI
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdlib.h>
#include <unistd.h>

#include <thread>
#endif
//
#include "es_device.h"
#include "es_i2c.h"
#include "es_spi.h"
#include "hal_globals.h"
#include "hal_module.h"
#include "log.h"

// Macros ----------------------------------------------------------------------
#define HAL_MODULE_HANDLE_KEY0 ((HAL_MODULE_HANDLE_KEY << 4) + 0)
#define HAL_MODULE_HANDLE_KEY1 ((HAL_MODULE_HANDLE_KEY << 4) + 1)
#define HAL_MODULE_HANDLE_KEY2 ((HAL_MODULE_HANDLE_KEY << 4) + 2)
#define HAL_MODULE_HANDLE_KEY3 ((HAL_MODULE_HANDLE_KEY << 4) + 3)
#define HAL_MODULE_CHECK_IS_OPEND(index)                                    \
  {                                                                         \
    if (gModuleStates[index].openCount == 0) return ES_INVALID_PARAM_ERROR; \
  }
#define HAL_CM4_I2C_EXP_ADDR 0x20

#define HAL_M24128_SIZE  (16 * 1024)
#define HAL_M24128_ADDR0 0x51
#define HAL_M24128_ADDR1 0x00
//
#define HAL_M24256_SIZE  (32 * 1024)
#define HAL_M24256_ADDR0 0x50
#define HAL_M24256_ADDR1 0x58

// Typedefs --------------------------------------------------------------------
typedef struct {
  uint32 openCount;
  esDeviceHandle deviceHandle;
  uint32 ledStatus;
  //
#ifdef ESDK_RASPI
  int (*rst_callbackFunc)(void *, bool);
  void *rst_callbackUserData;
  bool rst_threadLoop;
  std::thread *rst_thread;
#endif

} esModuleHandleState;

// Local functions -------------------------------------------------------------
ES_API_ERROR hal_CheckEEPROM(int inIndex, uint32 inDeviceIndex, size_t inOffset,
                             size_t inByteCount, uint8 *outAddr0,
                             uint8 *outAddr1);
#ifdef ESDK_RASPI
ES_API_ERROR hal_raspi_gpio_RST_SetNotificationFunction(
    int inIndex, int (*inFunc)(void *, bool), void *inUserData);
void hal_raspi_gpio_rst_thread(int inIndex);
ES_API_ERROR hal_raspi_gpio_RST_Close();
#endif

// Global Variables ------------------------------------------------------------
const uint32 gModuleHandles[HAL_MODULE_HANDLE_NUM] = {HAL_MODULE_HANDLE_KEY0};
esModuleHandleState gModuleStates[HAL_MODULE_HANDLE_NUM] = {{0, NULL, 0}};
const char *gModuleName = "CPN0025-11 : IMX500 Module With RasPi Adapter Board";

// Functions -------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  hal_CheckHandle
// -----------------------------------------------------------------------------
int hal_CheckHandle(uint32 inHandle, uint32 inKEY) {
  if ((inHandle >> 4) != inKEY) return -1;
  return (inHandle & 0xF);
}

// -----------------------------------------------------------------------------
//  hal_CheckModuleHandle
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CheckModuleHandle(esModuleHandle inModule, int *outIndex) {
  HAL_MODULE_CHECK_HANDLE(inModule, outIndex);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CheckModuleIndex
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CheckModuleIndex(int inModuleIndex) {
  HAL_MODULE_CHECK_INDEX_RANGE(inModuleIndex);
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_ModuleOpen
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleOpen(int inModuleIndex, int *outIndex) {
  HAL_MODULE_CHECK_INDEX_RANGE(inModuleIndex)

  if (gSDKParams.platform_type == ES_PLATFORM_TYPE_UNKNOWN)
    return ES_SDK_NOT_INITIALIZED_ERROR;

  if (gModuleStates[inModuleIndex].openCount != 0) {
    gModuleStates[inModuleIndex].openCount++;
    *outIndex = inModuleIndex;
    return ES_RESULT_HANDLE_ALREADY_OPENED;
  }
  gModuleStates[inModuleIndex].openCount    = 1;
  gModuleStates[inModuleIndex].deviceHandle = NULL;
  gModuleStates[inModuleIndex].ledStatus    = 0;
  //
#ifdef ESDK_RASPI
  gModuleStates[inModuleIndex].rst_callbackFunc     = NULL;
  gModuleStates[inModuleIndex].rst_callbackUserData = NULL;
  gModuleStates[inModuleIndex].rst_threadLoop       = false;
  gModuleStates[inModuleIndex].rst_thread           = NULL;
#endif
  *outIndex = inModuleIndex;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_ModuleClose
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleClose(int inIndex) {
  HAL_MODULE_CHECK_IS_OPEND(inIndex);

  if (gModuleStates[inIndex].openCount != 1) {
    gModuleStates[inIndex].openCount--;
    return ES_SUCCESS;
  }

  // Terminate the RST thread first
#ifdef ESDK_RASPI
  gModuleStates[inIndex].rst_threadLoop = false;
  if (gModuleStates[inIndex].rst_thread != NULL) {
    gModuleStates[inIndex].rst_thread->join();
    delete gModuleStates[inIndex].rst_thread;
    gModuleStates[inIndex].rst_thread = NULL;
    if (gSDKParams.platform_type != ES_RASPI_LUCID_CM4)
      hal_raspi_gpio_RST_Close();
  }
  gModuleStates[inIndex].rst_callbackFunc     = NULL;
  gModuleStates[inIndex].rst_callbackUserData = NULL;
#endif

  if (gModuleStates[inIndex].deviceHandle != NULL)
    esDeviceClose(gModuleStates[inIndex].deviceHandle);

  gModuleStates[inIndex].openCount    = 0;
  gModuleStates[inIndex].deviceHandle = NULL;
  gModuleStates[inIndex].ledStatus    = 0;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_ModuleAddDeviceHandle
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleAddDeviceHandle(esModuleHandle inModule,
                                       esDeviceHandle inDevice) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  if (gModuleStates[index].deviceHandle != NULL) return ES_INTERNAL_ERROR;

  gModuleStates[index].deviceHandle = inDevice;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_ModuleRemoveDeviceHandle
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleRemoveDeviceHandle(esModuleHandle inModule,
                                          esDeviceHandle inDevice) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  if (gModuleStates[index].deviceHandle != inDevice) return ES_INTERNAL_ERROR;

  gModuleStates[index].deviceHandle = NULL;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_ModuleGetType
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleGetType(int inModuleIndex, ES_MODULE_TYPE *outType) {
  HAL_MODULE_CHECK_INDEX_RANGE(inModuleIndex)

  *outType = ES_MODULE_TYPE_IMX500_LUCID;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_ModuleGetName
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleGetName(int inModuleIndex, size_t *ioBufSize,
                               char *outBuf) {
  HAL_MODULE_CHECK_INDEX_RANGE(inModuleIndex)

  size_t len = strlen(gModuleName) + 1;
  if (outBuf == NULL) {
    *ioBufSize = len;
    return ES_SUCCESS;
  }
  if (*ioBufSize < len) return ES_INVALID_PARAM_ERROR;

  memcpy(outBuf, gModuleName, len);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_ModuleGetPowerState
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleGetPowerState(int inIndex, ES_POWER_STATE *outState) {
  HAL_MODULE_CHECK_IS_OPEND(inIndex);

  *outState = ES_POWER_ON;  // Always on since control is not supported
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_ModuleSetPowerState
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleSetPowerState(int inIndex, ES_POWER_STATE inState) {
  HAL_MODULE_CHECK_IS_OPEND(inIndex)
  return ES_NOT_SUPPORTED;
}

// -----------------------------------------------------------------------------
//  hal_ModuleReset
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleReset(int inIndex) {
  HAL_MODULE_CHECK_IS_OPEND(inIndex)
  return ES_NOT_SUPPORTED;
}

// -----------------------------------------------------------------------------
//  hal_ModuleGetLEDs
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleGetLEDs(int inIndex, uint32 *outState) {
  HAL_MODULE_CHECK_IS_OPEND(inIndex);
  if (gSDKParams.platform_type != ES_RASPI_LUCID_CM4) {
    HAL_MODULE_CHECK_IS_OPEND(inIndex);
    return ES_NOT_SUPPORTED;
  }

  *outState = (gModuleStates[inIndex].ledStatus & 0xFF);
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_ModuleSetLEDs
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleSetLEDs(int inIndex, uint32 inState) {
  HAL_MODULE_CHECK_IS_OPEND(inIndex);
  if (gSDKParams.platform_type != ES_RASPI_LUCID_CM4) {
    HAL_MODULE_CHECK_IS_OPEND(inIndex);
    return ES_NOT_SUPPORTED;
  }

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  result = esI2C_Open(&i2cHandle, &(gModuleHandles[inIndex]), 0);
  if (result != ES_SUCCESS && result != ES_RESULT_HANDLE_ALREADY_OPENED)
    return result;

  if (gModuleStates[inIndex].ledStatus == 0) {
    const esI2C_RegisterData table[] = {
        {0x01, 0xFF}, {0x03, 0x00}, {0x00, ES_I2C_REG_DATA_TABLE_EOT}};
    result = esI2C_WriteRegisterTableA8(i2cHandle, HAL_CM4_I2C_EXP_ADDR, table);
    if (result != ES_SUCCESS) return result;
  }

  inState                          = (inState & 0x3F);
  gModuleStates[inIndex].ledStatus = inState + 0x8000;
  result = esI2C_WriteRegisterA8(i2cHandle, HAL_CM4_I2C_EXP_ADDR, 0x01,
                                 ((~((uint8)inState)) & 0x3F));
  esI2C_Close(i2cHandle);
  return result;
}

// -----------------------------------------------------------------------------
//  hal_CheckEEPROM
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CheckEEPROM(int inIndex, uint32 inDeviceIndex, size_t inOffset,
                             size_t inByteCount, uint8 *outAddr0,
                             uint8 *outAddr1) {
  HAL_MODULE_CHECK_IS_OPEND(inIndex);

  if (gSDKParams.platform_type == ES_RASPI_LUCID_TYPE2A ||
      gSDKParams.platform_type == ES_RASPI_LUCID_TYPE2A_GPIO) {
    if (inDeviceIndex != 0) return ES_INVALID_PARAM_ERROR;

    if (inOffset + inByteCount > HAL_M24128_SIZE) return ES_INVALID_PARAM_ERROR;

    *outAddr0 = HAL_M24128_ADDR0;
    *outAddr1 = HAL_M24128_ADDR1;
    return ES_SUCCESS;
  }

  if (gSDKParams.platform_type == ES_RASPI_LUCID_CM4) {
    if (inDeviceIndex > 1) return ES_INVALID_PARAM_ERROR;

    if (inDeviceIndex == 0) {
      if (inOffset + inByteCount > HAL_M24128_SIZE)
        return ES_INVALID_PARAM_ERROR;

      *outAddr0 = HAL_M24128_ADDR0;
      *outAddr1 = HAL_M24128_ADDR1;
      return ES_SUCCESS;
    }

    if (inOffset + inByteCount > HAL_M24256_SIZE) return ES_INVALID_PARAM_ERROR;

    *outAddr0 = HAL_M24256_ADDR0;
    *outAddr1 = HAL_M24256_ADDR1;
    return ES_SUCCESS;
  }

  return ES_INVALID_PARAM_ERROR;
}

// -----------------------------------------------------------------------------
//  hal_ModuleWriteEEPROM
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleWriteEEPROM(int inIndex, uint32 inDeviceIndex,
                                   const uint8 *inData, size_t inOffset,
                                   size_t inByteCount) {
  ES_API_ERROR result;
  uint8 addr0, addr1;
  result = hal_CheckEEPROM(inIndex, inDeviceIndex, inOffset, inByteCount,
                           &addr0, &addr1);
  if (result != ES_SUCCESS) return result;

  esI2C_Handle i2cHandle;
  result = esI2C_Open(&i2cHandle, &(gModuleHandles[inIndex]), 0);
  if (result != ES_SUCCESS && result != ES_RESULT_HANDLE_ALREADY_OPENED)
    return result;

  for (size_t i = 0; i < inByteCount; i++) {
    result = esI2C_WriteRegister(i2cHandle, addr0, inOffset, inData[i]);
    if (result != ES_SUCCESS) break;
    usleep(4000);
    inOffset++;
  }

  esI2C_Close(i2cHandle);
  return result;
}

// -----------------------------------------------------------------------------
//  hal_ModuleReadEEPROM
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleReadEEPROM(int inIndex, uint32 inDeviceIndex,
                                  uint8 *outData, size_t inOffset,
                                  size_t inByteCount) {
  ES_API_ERROR result;
  uint8 addr0, addr1;
  result = hal_CheckEEPROM(inIndex, inDeviceIndex, inOffset, inByteCount,
                           &addr0, &addr1);
  if (result != ES_SUCCESS) return result;

  esI2C_Handle i2cHandle;
  result = esI2C_Open(&i2cHandle, &(gModuleHandles[inIndex]), 0);
  if (result != ES_SUCCESS && result != ES_RESULT_HANDLE_ALREADY_OPENED)
    return result;

  for (size_t i = 0; i < inByteCount; i++) {
    result = esI2C_ReadRegister(i2cHandle, addr0, inOffset, &(outData[i]));
    if (result != ES_SUCCESS) break;
    inOffset++;
  }

  esI2C_Close(i2cHandle);
  return result;
}

// -----------------------------------------------------------------------------
//  hol_ModuleGetInputPinStatus
// -----------------------------------------------------------------------------
ES_API_ERROR hol_ModuleGetInputPinStatus(int inIndex,
                                         ES_MODULE_INPUT_PIN inInputPin,
                                         bool *outStatus) {
  // This function is not supported with Raspberry Pi Platform
  return ES_NOT_SUPPORTED;
}

// -----------------------------------------------------------------------------
//  hal_ModuleSetInputPinNotificationFunction
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleSetInputPinNotificationFunction(
    int inIndex, ES_MODULE_INPUT_PIN inInputPin,
    ES_MODULE_INPUT_INT_TYPE inIntType, int (*inFunc)(void *, bool),
    void *inUserData) {
  // This function is not supported with Raspberry Pi Platform
  return ES_NOT_SUPPORTED;
}

// -----------------------------------------------------------------------------
//  hal_ModuleSetNotificationFunction
// -----------------------------------------------------------------------------
ES_API_ERROR hal_ModuleSetNotificationFunction(int inIndex,
                                               int (*inFunc)(void *, bool),
                                               void *inUserData) {
  HAL_MODULE_CHECK_IS_OPEND(inIndex);

#ifdef ESDK_RASPI
  if (gSDKParams.platform_type != ES_RASPI_LUCID_CM4) {
    HAL_MODULE_CHECK_IS_OPEND(inIndex);
    return ES_NOT_SUPPORTED;
  }

  // Stop the existing thread
  if (gModuleStates[inIndex].rst_thread != NULL) {
    gModuleStates[inIndex].rst_threadLoop = false;
    gModuleStates[inIndex].rst_thread->join();
    delete gModuleStates[inIndex].rst_thread;
    gModuleStates[inIndex].rst_thread           = NULL;
    gModuleStates[inIndex].rst_callbackFunc     = NULL;
    gModuleStates[inIndex].rst_callbackUserData = NULL;
  }
  if (inFunc == NULL) return ES_SUCCESS;

  return hal_raspi_gpio_RST_SetNotificationFunction(inIndex, inFunc,
                                                    inUserData);
#else
  return ES_NOT_SUPPORTED;
#endif
}

#ifdef ESDK_RASPI
#define HAL_RASPI_GPIO_EXPORT   "/sys/class/gpio/export"
#define HAL_RASPI_GPIO_UNEXPORT "/sys/class/gpio/unexport"
//
#define HAL_RASPI_RST_GPIO_PORT           "20"
#define HAL_RASPI_RST_GPIO_PORT_SIZE      2
#define HAL_RASPI_RST_GPIO_DIRECTION      "/sys/class/gpio/gpio20/direction"
#define HAL_RASPI_RST_GPIO_PORT_DIR       "in"
#define HAL_RASPI_RST_GPIO_PORT_DIR_SIZE  2
#define HAL_RASPI_RST_GPIO_EDGE           "/sys/class/gpio/gpio20/edge"
#define HAL_RASPI_RST_GPIO_PORT_EDGE      "both"  // rising, falling, both
#define HAL_RASPI_RST_GPIO_PORT_EDGE_SIZE 4
#define HAL_RASPI_RST_GPIO_VALUE          "/sys/class/gpio/gpio20/value"

// ---------------------------------------------------------------------------
//  hal_raspi_gpio_RST_SetNotificationFunction
// ---------------------------------------------------------------------------
ES_API_ERROR hal_raspi_gpio_RST_SetNotificationFunction(
    int inIndex, int (*inFunc)(void *, bool), void *inUserData) {
  HAL_MODULE_CHECK_IS_OPEND(inIndex);

  int i, fd, result;

  // Unexport first to increase robustness just in case
  fd = open(HAL_RASPI_GPIO_UNEXPORT, O_WRONLY);
  if (fd > 0) {
    write(fd, HAL_RASPI_RST_GPIO_PORT, HAL_RASPI_RST_GPIO_PORT_SIZE);
    close(fd);
  }

  // Enable gpio20
  fd = open(HAL_RASPI_GPIO_EXPORT, O_WRONLY);
  if (fd < 0) return ES_OS_ERROR;
  result = write(fd, HAL_RASPI_RST_GPIO_PORT, HAL_RASPI_RST_GPIO_PORT_SIZE);
  close(fd);
  if (result != HAL_RASPI_RST_GPIO_PORT_SIZE) return ES_OS_ERROR;

  // Set gpio20 as input
  // We need to retry the following several times if fails
  // It looks that creating the node or applying the permission
  // takes time.... (not good behavior...)
  for (i = 0; i < 5; i++) {
    fd = open(HAL_RASPI_RST_GPIO_DIRECTION, O_WRONLY);
    if (fd > 0) break;
    sleep(1);
  }
  if (i == 5) return ES_OS_ERROR;
  result =
      write(fd, HAL_RASPI_RST_GPIO_PORT_DIR, HAL_RASPI_RST_GPIO_PORT_DIR_SIZE);
  close(fd);
  if (result != HAL_RASPI_RST_GPIO_PORT_DIR_SIZE) return ES_OS_ERROR;

  // Set gpio20 Edge detection
  fd     = open(HAL_RASPI_RST_GPIO_EDGE, O_WRONLY);
  result = write(fd, HAL_RASPI_RST_GPIO_PORT_EDGE,
                 HAL_RASPI_RST_GPIO_PORT_EDGE_SIZE);
  close(fd);
  if (result != HAL_RASPI_RST_GPIO_PORT_EDGE_SIZE) return ES_OS_ERROR;

  gModuleStates[inIndex].rst_callbackFunc     = inFunc;
  gModuleStates[inIndex].rst_callbackUserData = inUserData;
  gModuleStates[inIndex].rst_threadLoop       = true;
  gModuleStates[inIndex].rst_thread =
      new std::thread(hal_raspi_gpio_rst_thread, inIndex);

  return ES_SUCCESS;
}

// ---------------------------------------------------------------------------
//  hal_raspi_gpio_rst_thread
// ---------------------------------------------------------------------------
void hal_raspi_gpio_rst_thread(int inIndex) {
  int i, fd, result;
  struct pollfd pfd;
  char c;

  // Preparer for watching the RST line
  fd     = open(HAL_RASPI_RST_GPIO_VALUE, O_RDONLY);
  result = read(fd, &c, 1);  // sanity check
  if (result != 1) {
    HAL_LOG_ERROR("read() failed");
    close(fd);
    return;
  }

  // Wait for interrupt
  pfd.fd     = fd;
  pfd.events = POLLPRI;
  while (gModuleStates[inIndex].rst_threadLoop) {
    lseek(fd, 0, SEEK_SET);
    result = poll(&pfd, 1, 1000);
    read(fd, &c, 1);
    if (result != 0) {
      bool released_event = false;
      if (c == 0x31)  // 0x30 = '0', 0x31 = '1'
        released_event = true;
      if (gModuleStates[inIndex].rst_callbackFunc(
              gModuleStates[inIndex].rst_callbackUserData, released_event) != 0)
        break;
    }
  }
  close(fd);
  gModuleStates[inIndex].rst_threadLoop = false;

  fd = open(HAL_RASPI_GPIO_UNEXPORT, O_WRONLY);
  if (fd > 0) {
    write(fd, HAL_RASPI_RST_GPIO_PORT, HAL_RASPI_RST_GPIO_PORT_SIZE);
    close(fd);
  }
}

// ---------------------------------------------------------------------------
//  hal_raspi_gpio_RST_Close
// ---------------------------------------------------------------------------
ES_API_ERROR hal_raspi_gpio_RST_Close() {
  int fd, result;

  // Unexport
  fd = open(HAL_RASPI_GPIO_UNEXPORT, O_WRONLY);
  if (fd > 0) {
    write(fd, HAL_RASPI_RST_GPIO_PORT, HAL_RASPI_RST_GPIO_PORT_SIZE);
    close(fd);
  }

  return ES_SUCCESS;
}
#endif
