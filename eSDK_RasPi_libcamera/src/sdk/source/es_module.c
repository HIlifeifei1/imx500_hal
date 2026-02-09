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
#include "es_module.h"

#include <string.h>

#include "hal_module.h"

// Functions -------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  esModuleOpen
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleOpen(esModuleHandle *outModule, int inModuleIndex) {
  ES_API_ERROR result;
  int index;

  result = hal_ModuleOpen(inModuleIndex, &index);
  if (result != ES_SUCCESS && result != ES_RESULT_HANDLE_ALREADY_OPENED)
    return result;

  HAL_MODULE_GET_HANDLE(outModule, index);

  return result;
}

// -----------------------------------------------------------------------------
//  esModuleClose
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleClose(esModuleHandle inModule) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  return hal_ModuleClose(index);
}

// -----------------------------------------------------------------------------
//  esModuleGetNum
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleGetNum(int *outNum) {
  HAL_MODULE_GET_HANDLE_NUM(outNum);
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esModuleGetType
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleGetType(int inModuleIndex, ES_MODULE_TYPE *outType) {
  return hal_ModuleGetType(inModuleIndex, outType);
}

// -----------------------------------------------------------------------------
//  esModuleGetName
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleGetName(int inModuleIndex, size_t *ioBufSize,
                             char *outBuf) {
  return hal_ModuleGetName(inModuleIndex, ioBufSize, outBuf);
}

// -----------------------------------------------------------------------------
//  esModuleGetPowerState
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleGetPowerState(esModuleHandle inModule,
                                   ES_POWER_STATE *outState) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  return hal_ModuleGetPowerState(index, outState);
}

// -----------------------------------------------------------------------------
//  esModuleSetPowerState
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleSetPowerState(esModuleHandle inModule,
                                   ES_POWER_STATE inState) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  return hal_ModuleSetPowerState(index, inState);
}

// -----------------------------------------------------------------------------
//  esModuleReset
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleReset(esModuleHandle inModule) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  return hal_ModuleReset(index);
}

// -----------------------------------------------------------------------------
//  esModuleGetLEDs
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleGetLEDs(esModuleHandle inModule, uint32 *outLEDs) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  return hal_ModuleGetLEDs(index, outLEDs);
}

// -----------------------------------------------------------------------------
//  esModuleSetLEDs
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleSetLEDs(esModuleHandle inModule, uint32 inLEDs) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  return hal_ModuleSetLEDs(index, inLEDs);
}

// -----------------------------------------------------------------------------
//  esModuleWriteEEPROM
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleWriteEEPROM(esModuleHandle inModule, uint32 inDeviceIndex,
                                 const uint8 *inData, size_t inOffset,
                                 size_t inByteCount) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  return hal_ModuleWriteEEPROM(index, inDeviceIndex, inData, inOffset,
                               inByteCount);
}

// -----------------------------------------------------------------------------
//  esModuleReadEEPROM
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleReadEEPROM(esModuleHandle inModule, uint32 inDeviceIndex,
                                uint8 *outData, size_t inOffset,
                                size_t inByteCount) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  return hal_ModuleReadEEPROM(index, inDeviceIndex, outData, inOffset,
                              inByteCount);
}

// -----------------------------------------------------------------------------
//  esModule_RST_SetNotificationFunction
// -----------------------------------------------------------------------------
ES_API_ERROR esModule_RST_SetNotificationFunction(esModuleHandle inModule,
                                                  int (*inFunc)(void *, bool),
                                                  void *inUserData) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  return hal_ModuleSetNotificationFunction(index, inFunc, inUserData);
}

// -----------------------------------------------------------------------------
//  esModuleGetInputPinStatus
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleGetInputPinStatus(esModuleHandle inModule,
                                       ES_MODULE_INPUT_PIN inInputPin,
                                       bool *outStatus) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  return hol_ModuleGetInputPinStatus(index, inInputPin, outStatus);
}

// -----------------------------------------------------------------------------
//  esModuleSetInputNotificationFunction
// -----------------------------------------------------------------------------
ES_API_ERROR esModuleSetInputNotificationFunction(
    esModuleHandle inModule, ES_MODULE_INPUT_PIN inInputPin,
    ES_MODULE_INPUT_INT_TYPE inIntType, int (*inFunc)(void *, bool),
    void *inUserData) {
  int index;
  HAL_MODULE_CHECK_HANDLE(inModule, &index);

  return hal_ModuleSetInputPinNotificationFunction(index, inInputPin, inIntType,
                                                   inFunc, inUserData);
}
