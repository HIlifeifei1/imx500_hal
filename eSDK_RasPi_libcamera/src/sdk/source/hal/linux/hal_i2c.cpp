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
#include "hal_i2c.h"

#include <string.h>
#include <sys/time.h>
#include <unistd.h>

#include "hal_globals.h"
#include "hal_i2c_lin.h"
#include "hal_module.h"
#include "i2c_ioctl_rdwr.h"

// Macros ----------------------------------------------------------------------
#define HAL_I2C_HANDLE_KEY0 ((HAL_I2C_HANDLE_KEY << 4) + 0)
#define HAL_I2C_HANDLE_KEY1 ((HAL_I2C_HANDLE_KEY << 4) + 1)
#ifdef ESDK_RASPI
#define HAL_I2C_DEVICE_INDEX_KER_4 0  // Kernel 4.9
#define HAL_I2C_DEVICE_INDEX_KER_5 1  // Kernel 5.4/5.10
#else
#define HAL_I2C_DEVICE_INDEX 0
#endif
#define HAL_IMX500_I2C_ADDR 0x1A

#define HAL_I2C_CHECK_IS_OPEND(index)                                    \
  {                                                                      \
    if (gI2CStates[index].openCount == 0) return ES_INVALID_PARAM_ERROR; \
  }
#define HAL_I2C_DEBUG 1
#define CHECK_HAL_I2C_INTERFACE \
  if (g_pHalI2cLin == NULL) return ES_RESULT_HAL_I2C_INTERFACE_INVALID;

// Typedefs --------------------------------------------------------------------
typedef struct {
  uint32 openCount;
  hal::i2c_interface *i2c;
} esI2CHandleState;

// Global Variables ------------------------------------------------------------
const uint32 gI2CHandles[HAL_I2C_HANDLE_NUM]    = {HAL_I2C_HANDLE_KEY0};
esI2CHandleState gI2CStates[HAL_I2C_HANDLE_NUM] = {{0, NULL}};
HalI2cLin *g_pHalI2cLin                         = NULL;
bool g_isMocked                                 = false;
bool g_isDebugI2C                               = false;
static void (*g_callbackFuncDebugI2C)(void *)   = NULL;

// Local Functions -------------------------------------------------------------
bool CheckDataSize(int inSize);
bool SwapData(uint32 inData, int8 inSize, uint8 *outData, size_t *outSize);
bool SwapBuffer(uint8 *iBuf, int8 inSize, uint8 *outBuf, size_t *outSize);

// Topmost Functions of the Hardware Abstraction Layer  ------------------------
//  This thin layer exists for inserting test system (ex. googletest)
// -----------------------------------------------------------------------------
//  InjectI2cInterface
// -----------------------------------------------------------------------------
ES_API_ERROR InjectI2cInterface(void *pInterface) {
  if (g_pHalI2cLin != nullptr) {
    return ES_RESULT_HANDLE_ALREADY_OPENED;
  }

  g_pHalI2cLin = reinterpret_cast<HalI2cLin *>(pInterface);
  g_isMocked   = true;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_I2C_Open
// -----------------------------------------------------------------------------
ES_API_ERROR hal_I2C_Open(esModuleHandle inModule, int inI2C_Index,
                          int *outIndex) {
  // try to allocate a new itc_interface
  if (g_isMocked == false) {
    if (g_pHalI2cLin == nullptr) g_pHalI2cLin = new HalI2cLin();
  }

  CHECK_HAL_I2C_INTERFACE;

  return g_pHalI2cLin->hal_I2C_Open(inModule, inI2C_Index, outIndex);
}

// -----------------------------------------------------------------------------
//  hal_I2C_Close
// -----------------------------------------------------------------------------
ES_API_ERROR hal_I2C_Close(int inIndex) {
  CHECK_HAL_I2C_INTERFACE;

  auto ret = g_pHalI2cLin->hal_I2C_Close(inIndex);

  if (g_isMocked == false && ret == ES_SUCCESS)
    if (gI2CStates[inIndex].openCount == 0)  // if it was really closed
    {
      delete g_pHalI2cLin;
      g_pHalI2cLin = nullptr;  // this was missing. and it was causing the issue
                               // at re-opeing handle
    }

  return ret;
}

// -----------------------------------------------------------------------------
//  hal_I2C_GetName
// -----------------------------------------------------------------------------
ES_API_ERROR hal_I2C_GetName(esModuleHandle inModule, int inI2C_Index,
                             size_t *ioBufSize, char *outBuf) {
  CHECK_HAL_I2C_INTERFACE;

  return g_pHalI2cLin->hal_I2C_GetName(inModule, inI2C_Index, ioBufSize,
                                       outBuf);
}

// -----------------------------------------------------------------------------
//  hal_I2C_Read
// -----------------------------------------------------------------------------
ES_API_ERROR hal_I2C_Read(int inIndex, uint16 inSlaveAddr, uint8 *outData,
                          size_t inByteCount) {
  CHECK_HAL_I2C_INTERFACE;

  return g_pHalI2cLin->hal_I2C_Read(inIndex, inSlaveAddr, outData, inByteCount);
}

// -----------------------------------------------------------------------------
//  hal_I2C_Write
// -----------------------------------------------------------------------------
ES_API_ERROR hal_I2C_Write(int inIndex, uint16 inSlaveAddr, const uint8 *inData,
                           size_t inByteCount) {
  CHECK_HAL_I2C_INTERFACE;

  return g_pHalI2cLin->hal_I2C_Write(inIndex, inSlaveAddr, inData, inByteCount);
}

// -----------------------------------------------------------------------------
//  hal_I2C_ReadWrite
// -----------------------------------------------------------------------------
ES_API_ERROR hal_I2C_ReadWrite(int inIndex, esI2C_Transaction *ioTransaction,
                               size_t inTransactionNum) {
  CHECK_HAL_I2C_INTERFACE;

  return g_pHalI2cLin->hal_I2C_ReadWrite(inIndex, ioTransaction,
                                         inTransactionNum);
}

// -----------------------------------------------------------------------------
//  hal_I2C_ReadRegister
// -----------------------------------------------------------------------------
ES_API_ERROR hal_I2C_ReadRegister(int inIndex, uint16 inSlaveAddr,
                                  uint32 inRegAddr, int8 inRegAddrSize,
                                  void *outData, int8 inSize) {
  CHECK_HAL_I2C_INTERFACE;

  return g_pHalI2cLin->hal_I2C_ReadRegister(inIndex, inSlaveAddr, inRegAddr,
                                            inRegAddrSize, outData, inSize);
}

// -----------------------------------------------------------------------------
//  hal_I2C_WriteRegister
// -----------------------------------------------------------------------------
ES_API_ERROR hal_I2C_WriteRegister(int inIndex, uint16 inSlaveAddr,
                                   uint32 inRegAddr, int8 inRegAddrSize,
                                   const void *inData, int8 inSize) {
  CHECK_HAL_I2C_INTERFACE;

  return g_pHalI2cLin->hal_I2C_WriteRegister(inIndex, inSlaveAddr, inRegAddr,
                                             inRegAddrSize, inData, inSize);
}

// -----------------------------------------------------------------------------
//  hal_I2C_WaitRegister
// -----------------------------------------------------------------------------
ES_API_ERROR hal_I2C_WaitRegister(int inIndex, uint16 inSlaveAddr,
                                  uint32 inRegAddr, int8 inRegAddrSize,
                                  const void *inData, int8 inSize,
                                  uint32 inTimeout, uint32 inInterval) {
  CHECK_HAL_I2C_INTERFACE;

  return g_pHalI2cLin->hal_I2C_WaitRegister(inIndex, inSlaveAddr, inRegAddr,
                                            inRegAddrSize, inData, inSize,
                                            inTimeout, inInterval);
}

// -----------------------------------------------------------------------------
//  hal_I2C_WriteRegisterTable
// -----------------------------------------------------------------------------
ES_API_ERROR hal_I2C_WriteRegisterTable(int inIndex, uint16 inSlaveAddr,
                                        const esI2C_RegisterData *inTable,
                                        bool isA8) {
  CHECK_HAL_I2C_INTERFACE;

  return g_pHalI2cLin->hal_I2C_WriteRegisterTable(inIndex, inSlaveAddr, inTable,
                                                  isA8);
}

// Entry functions for the actual implementation for the HAL -------------------
//  Note that names of all functions here start with _ (underscore)
// -----------------------------------------------------------------------------
//  _hal_I2C_Open  (actual implantation)
// -----------------------------------------------------------------------------
ES_API_ERROR _hal_I2C_Open(esModuleHandle inModule, int inI2C_Index,
                           int *outIndex) {
  HAL_I2C_CHECK_INDEX_RANGE(inI2C_Index)

  if (gI2CStates[inI2C_Index].openCount != 0) {
    if (gI2CStates[inI2C_Index].i2c == NULL) return ES_INTERNAL_ERROR;
    gI2CStates[inI2C_Index].openCount++;
    *outIndex = inI2C_Index;
    return ES_RESULT_HANDLE_ALREADY_OPENED;
  }

  if (gI2CStates[inI2C_Index].i2c != NULL) return ES_INTERNAL_ERROR;

  gI2CStates[inI2C_Index].i2c = new hal::i2c_ioctl_rdwr();
  if (gI2CStates[inI2C_Index].i2c == NULL) return ES_INTERNAL_ERROR;

  bool i2c_result;

#ifdef ESDK_RASPI
  if (gSDKParams.kernel_ver == 4)
    i2c_result = gI2CStates[inI2C_Index].i2c->open(HAL_I2C_DEVICE_INDEX_KER_4);
  else
    i2c_result = gI2CStates[inI2C_Index].i2c->open(HAL_I2C_DEVICE_INDEX_KER_5);
#else
  i2c_result = gI2CStates[inI2C_Index].i2c->open(HAL_I2C_DEVICE_INDEX);
#endif

  if (i2c_result == false) {
    delete gI2CStates[inI2C_Index].i2c;
    gI2CStates[inI2C_Index].i2c = NULL;
    return ES_OS_ERROR;
  }
  gI2CStates[inI2C_Index].openCount = 1;
  *outIndex                         = inI2C_Index;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  _hal_I2C_Close (actual implantation)
// -----------------------------------------------------------------------------
ES_API_ERROR _hal_I2C_Close(int inIndex) {
  HAL_I2C_CHECK_IS_OPEND(inIndex);

  if (gI2CStates[inIndex].openCount != 1) {
    gI2CStates[inIndex].openCount--;
    return ES_SUCCESS;
  }

  delete gI2CStates[inIndex].i2c;
  gI2CStates[inIndex].i2c       = NULL;
  gI2CStates[inIndex].openCount = 0;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  _hal_I2C_GetName (actual implantation)
// -----------------------------------------------------------------------------
ES_API_ERROR _hal_I2C_GetName(esModuleHandle inModule, int inI2C_Index,
                              size_t *ioBufSize, char *outBuf) {
  HAL_I2C_CHECK_INDEX_RANGE(inI2C_Index)
  int dev_index = 0;
  char buf[80];

#ifdef ESDK_RASPI
  if (gSDKParams.kernel_ver == 4)
    dev_index = HAL_I2C_DEVICE_INDEX_KER_4;
  else
    dev_index = HAL_I2C_DEVICE_INDEX_KER_5;
#endif

  snprintf(buf, sizeof(buf), "/dev/i2c-%d", dev_index);
  size_t len = strlen(buf) + 1;
  if (outBuf == NULL) {
    *ioBufSize = len;
    return ES_SUCCESS;
  }
  if (*ioBufSize < len) return ES_INVALID_PARAM_ERROR;

  memcpy(outBuf, buf, len);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  _hal_I2C_Read (actual implantation)
// -----------------------------------------------------------------------------
ES_API_ERROR _hal_I2C_Read(int inIndex, uint16 inSlaveAddr, uint8 *outData,
                           size_t inByteCount) {
  HAL_I2C_CHECK_IS_OPEND(inIndex);

  if (gI2CStates[inIndex].i2c->read(inSlaveAddr, inByteCount, outData) == false)
    return ES_OS_ERROR;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  _hal_I2C_Write  (actual implantation)
// -----------------------------------------------------------------------------
ES_API_ERROR _hal_I2C_Write(int inIndex, uint16 inSlaveAddr,
                            const uint8 *inData, size_t inByteCount) {
  HAL_I2C_CHECK_IS_OPEND(inIndex);

  if (gI2CStates[inIndex].i2c->write(inSlaveAddr, inByteCount, inData) == false)
    return ES_OS_ERROR;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  _hal_I2C_ReadWrite (actual implantation)
// -----------------------------------------------------------------------------
ES_API_ERROR _hal_I2C_ReadWrite(int inIndex, esI2C_Transaction *ioTransaction,
                                size_t inTransactionNum) {
  HAL_I2C_CHECK_IS_OPEND(inIndex);

  if (gI2CStates[inIndex].i2c->readWrite(ioTransaction, inTransactionNum) ==
      false)
    return ES_OS_ERROR;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  _hal_I2C_ReadRegister (actual implantation)
// -----------------------------------------------------------------------------
ES_API_ERROR _hal_I2C_ReadRegister(int inIndex, uint16 inSlaveAddr,
                                   uint32 inRegAddr, int8 inRegAddrSize,
                                   void *outData, int8 inSize) {
  HAL_I2C_CHECK_IS_OPEND(inIndex);
  if (CheckDataSize(inRegAddrSize) == false) return ES_INVALID_PARAM_ERROR;
  if (CheckDataSize(inSize) == false) return ES_INVALID_PARAM_ERROR;

  uint8 regAddr[4], regData[4];
  size_t regAddrSize, regDataSize;
  SwapData(inRegAddr, inRegAddrSize, regAddr, &regAddrSize);
  SwapData(0, inSize, regData, &regDataSize);  // Just to get regDataSize

  if (gI2CStates[inIndex].i2c->readRegister(inSlaveAddr, regAddrSize, regAddr,
                                            regDataSize, regData) == false)
    return ES_OS_ERROR;
  SwapBuffer(regData, inSize, (uint8 *)outData, &regDataSize);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  _hal_I2C_WriteRegister (actual implantation)
// -----------------------------------------------------------------------------
ES_API_ERROR _hal_I2C_WriteRegister(int inIndex, uint16 inSlaveAddr,
                                    uint32 inRegAddr, int8 inRegAddrSize,
                                    const void *inData, int8 inSize) {
  HAL_I2C_CHECK_IS_OPEND(inIndex);
  if (CheckDataSize(inRegAddrSize) == false) return ES_INVALID_PARAM_ERROR;
  if (CheckDataSize(inSize) == false) return ES_INVALID_PARAM_ERROR;

  uint8 buf[16];
  size_t regAddrSize, regDataSize;
  SwapData(inRegAddr, inRegAddrSize, buf, &regAddrSize);
  SwapBuffer((uint8 *)inData, inSize, &(buf[regAddrSize]), &regDataSize);

  if (g_isDebugI2C && (inSlaveAddr == HAL_IMX500_I2C_ADDR)) {
    char *dbg_str;
    size_t dbg_size = 128 + (inSize * 5);
    dbg_str         = (char *)malloc(dbg_size);
    if (dbg_str == NULL) {
      snprintf(dbg_str, dbg_size, "_hal_I2C_WriteRegister:malloc ng");
    } else {
      int dbg_str_pos;
      uint8 *dbg_buf = &(buf[regAddrSize]);
      dbg_str_pos =
          snprintf(dbg_str, 64,
                   "[I2C write register]address = 0x%04X, data = ", inRegAddr);
      for (int i = 0; i < inSize; i++) {
        dbg_str_pos +=
            snprintf(dbg_str + dbg_str_pos, 8, "0x%02X ", dbg_buf[i]);
      }
    }
    if (dbg_str != NULL) {
      if (g_callbackFuncDebugI2C != NULL) {
        g_callbackFuncDebugI2C(dbg_str);
      }
      free(dbg_str);
    }
  }

  return hal_I2C_Write(inIndex, inSlaveAddr, buf, regAddrSize + regDataSize);
}

// -----------------------------------------------------------------------------
//  _hal_I2C_WaitRegister (actual implantation)
// -----------------------------------------------------------------------------
ES_API_ERROR _hal_I2C_WaitRegister(int inIndex, uint16 inSlaveAddr,
                                   uint32 inRegAddr, int8 inRegAddrSize,
                                   const void *inData, int8 inSize,
                                   uint32 inTimeout, uint32 inInterval) {
  HAL_I2C_CHECK_IS_OPEND(inIndex);
  if (CheckDataSize(inSize) == false) return ES_INVALID_PARAM_ERROR;

  uint8 regData[4];
  size_t regDataSize;
  SwapData(0, inSize, regData, &regDataSize);  // Just to get regDataSize

  struct timeval start_tv, now_tv;
  ES_API_ERROR result;
  gettimeofday(&start_tv, NULL);

  while (true) {
    result = hal_I2C_ReadRegister(inIndex, inSlaveAddr, inRegAddr,
                                  inRegAddrSize, regData, inSize);
    if (result != ES_SUCCESS) return result;
    bool matched = true;
    for (int j = 0; j < regDataSize; j++)
      if (regData[j] != ((uint8 *)inData)[j]) matched = false;
    if (matched == true) return ES_SUCCESS;

    if (inInterval != 0) usleep(inInterval * 1000);

    gettimeofday(&now_tv, NULL);
    double elapse = (now_tv.tv_sec * 1000.0 + now_tv.tv_sec / 1000.0) -
                    (start_tv.tv_sec * 1000.0 + start_tv.tv_sec / 1000.0);
    if (elapse > (double)inTimeout) break;
  }

  return ES_TIMEOUT_ERROR;
}

// -----------------------------------------------------------------------------
//  _hal_I2C_WriteRegisterTable (actual implantation)
// -----------------------------------------------------------------------------
ES_API_ERROR _hal_I2C_WriteRegisterTable(int inIndex, uint16 inSlaveAddr,
                                         const esI2C_RegisterData *inTable,
                                         bool isA8) {
  HAL_I2C_CHECK_IS_OPEND(inIndex);

  int8 addrSize = 2;
  if (isA8 == true) addrSize = 1;

  ES_API_ERROR result;
  for (int i = 0; i < ES_REGISTER_TABLE_MAX_NUM; i++) {
    if (inTable[i].data == ES_I2C_REG_DATA_TABLE_EOT) return ES_SUCCESS;
    uint8 data = inTable[i].data & 0xFF;
    result     = hal_I2C_WriteRegister(inIndex, inSlaveAddr, inTable[i].address,
                                       addrSize, &data, 1);
    if (result != ES_SUCCESS) return result;
  }

  return ES_INVALID_PARAM_ERROR;  // Too many table entries
}

// -----------------------------------------------------------------------------
//  CheckDataSize (Local function)
// -----------------------------------------------------------------------------
bool CheckDataSize(int inSize) {
  if (inSize < 0) inSize *= -1;
  if (inSize != 1 && inSize != 2 && inSize != 4) return false;
  return true;
}

// -----------------------------------------------------------------------------
//  SwapData (Local function)
// -----------------------------------------------------------------------------
bool SwapData(uint32 inData, int8 inSize, uint8 *outBuf, size_t *outSize) {
  if (CheckDataSize(inSize) == false) return false;

  switch ((int)inSize) {
    case 1:
    case -1:
      outBuf[0] = (inData & 0xFF);
      *outSize  = 1;
      break;
    case 2:
      outBuf[0] = ((inData >> 8) & 0xFF);
      outBuf[1] = (inData & 0xFF);
      *outSize  = 2;
      break;
    case 4:
      outBuf[0] = ((inData >> 24) & 0xFF);
      outBuf[1] = ((inData >> 16) & 0xFF);
      outBuf[2] = ((inData >> 8) & 0xFF);
      outBuf[3] = (inData & 0xFF);
      *outSize  = 4;
      break;
    case -2:
      outBuf[0] = (inData & 0xFF);
      outBuf[1] = ((inData >> 8) & 0xFF);
      *outSize  = 2;
      break;
    case -4:
      outBuf[0] = (inData & 0xFF);
      outBuf[1] = ((inData >> 8) & 0xFF);
      outBuf[2] = ((inData >> 16) & 0xFF);
      outBuf[3] = ((inData >> 24) & 0xFF);
      *outSize  = 4;
      break;
  }

  return true;
}

// -----------------------------------------------------------------------------
//  SwapBuffer (Local function)
// -----------------------------------------------------------------------------
bool SwapBuffer(uint8 *iBuf, int8 inSize, uint8 *outBuf, size_t *outSize) {
  if (CheckDataSize(inSize) == false) return false;

  switch ((int)inSize) {
    case 1:
    case -1:
      outBuf[0] = iBuf[0];
      *outSize  = 1;
      break;
    case 2:
      outBuf[0] = iBuf[1];
      outBuf[1] = iBuf[0];
      *outSize  = 2;
      break;
    case 4:
      outBuf[0] = iBuf[3];
      outBuf[1] = iBuf[2];
      outBuf[2] = iBuf[1];
      outBuf[3] = iBuf[0];
      *outSize  = 4;
      break;
    case -2:
      outBuf[0] = iBuf[0];
      outBuf[1] = iBuf[1];
      *outSize  = 2;
      break;
    case -4:
      outBuf[0] = iBuf[0];
      outBuf[1] = iBuf[1];
      outBuf[2] = iBuf[2];
      outBuf[3] = iBuf[3];
      *outSize  = 4;
      break;
  }

  return true;
}

// -----------------------------------------------------------------------------
//  hal_DBG_SetPrintI2C
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DBG_SetNotificationFunctionDLog(void (*inFunc)(void *)) {
  g_callbackFuncDebugI2C = inFunc;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DBG_SetPrintI2C
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DBG_SetPrintI2C(bool isDbg) {
  g_isDebugI2C = isDbg;

  return ES_SUCCESS;
}
