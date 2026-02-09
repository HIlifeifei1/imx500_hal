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
#include "es_device.h"

#include "hal_device.h"
#include "hal_module.h"

// Functions -------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  esDeviceOpen
// -----------------------------------------------------------------------------
ES_API_ERROR esDeviceOpen(esDeviceHandle *outDevice, esModuleHandle inModule,
                          int inIndex) {
  int index;
  ES_API_ERROR result = hal_CheckModuleHandle(inModule, &index);
  if (result != ES_SUCCESS) return result;

  result = hal_DeviceOpen(inModule, inIndex, &index);
  if (result != ES_SUCCESS && result != ES_RESULT_HANDLE_ALREADY_OPENED)
    return result;

  HAL_DEVICE_GET_HANDLE(outDevice, index);

  return result;
}

// -----------------------------------------------------------------------------
//  esDeviceClose
// -----------------------------------------------------------------------------
ES_API_ERROR esDeviceClose(esDeviceHandle inDevice) {
  int index;
  HAL_DEVICE_CHECK_HANDLE(inDevice, &index);

  return hal_DeviceClose(index);
}

// -----------------------------------------------------------------------------
//  esDeviceGetNum
// -----------------------------------------------------------------------------
ES_API_ERROR esDeviceGetNum(esModuleHandle inModule, int *outNum) {
  int index;
  ES_API_ERROR result = hal_CheckModuleHandle(inModule, &index);
  if (result != ES_SUCCESS) return result;

  HAL_DEVICE_GET_HANDLE_NUM(inModule, outNum);
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esDeviceGetID
// -----------------------------------------------------------------------------
ES_API_ERROR esDeviceGetID(esModuleHandle inModule, int inIndex,
                           uint32 *outID) {
  return hal_DeviceGetID(inModule, inIndex, outID);
}

// -----------------------------------------------------------------------------
//  esDeviceGetType
// -----------------------------------------------------------------------------
ES_API_ERROR esDeviceGetType(esModuleHandle inModule, int inIndex,
                             ES_DEVICE_TYPE *outType) {
  return hal_DeviceGetType(inModule, inIndex, outType);
}

// -----------------------------------------------------------------------------
//  esDeviceGetName
// -----------------------------------------------------------------------------
ES_API_ERROR esDeviceGetName(esModuleHandle inModule, int inIndex,
                             size_t *ioBufSize, char *outBuf) {
  return hal_DeviceGetName(inModule, inIndex, ioBufSize, outBuf);
}

// -----------------------------------------------------------------------------
//  esDeviceGetPowerState
// -----------------------------------------------------------------------------
ES_API_ERROR esDeviceGetPowerState(esDeviceHandle inDevice,
                                   ES_POWER_STATE *outState) {
  int index;
  HAL_DEVICE_CHECK_HANDLE(inDevice, &index);

  return hal_DeviceGetPowerState(index, outState);
}

// -----------------------------------------------------------------------------
//  esDeviceSetPowerState
// -----------------------------------------------------------------------------
ES_API_ERROR esDeviceSetPowerState(esDeviceHandle inDevice,
                                   ES_POWER_STATE inState) {
  int index;
  HAL_DEVICE_CHECK_HANDLE(inDevice, &index);

  return hal_DeviceSetPowerState(index, inState);
}

// -----------------------------------------------------------------------------
//  esDeviceReset
// -----------------------------------------------------------------------------
ES_API_ERROR esDeviceReset(esDeviceHandle inDevice) {
  int index;
  HAL_DEVICE_CHECK_HANDLE(inDevice, &index);

  return hal_DeviceReset(index);
}
