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
#include "esdk.h"

#include <string.h>

#include "hal_esdk.h"

// Private variables -----------------------------------------------------------
typedef struct {
  ES_PLATFORM_TYPE type;
  const char *name;
} ES_PLATFORM_TYPE_TABLE;

static const ES_PLATFORM_TYPE_TABLE kPlatformTypeTable[] = {
    {ES_RASPI_SONY_POC, "ES_RASPI_SONY_POC"},
    {ES_RASPI_LUCID_DETECT, "ES_RASPI_LUCID_DETECT"},
    {ES_RASPI_LUCID_TYPE2A, "ES_RASPI_LUCID_TYPE2A"},
    {ES_RASPI_LUCID_TYPE2A_GPIO, "ES_RASPI_LUCID_TYPE2A_GPIO"},
    {ES_RASPI_LUCID_CM4, "ES_RASPI_LUCID_CM4"},
    //
    {ES_ESP32_LUCID_TYPE3_PRE_TS, "ES_ESP32_LUCID_TYPE3_PRE_TS"},
    {ES_ESP32_LUCID_TYPE3_TS, "ES_ESP32_LUCID_TYPE3_TS"},
    {ES_ESP32_LUCID_TYPE3_TS_WIFI, "ES_ESP32_LUCID_TYPE3_TS_WIFI"},
    {ES_ESP32_LUCID_TYPE3_ES, "ES_ESP32_LUCID_TYPE3_ES"},
    {ES_ESP32_LUCID_TYPE3_ES_WIFI, "ES_ESP32_LUCID_TYPE3_ES_WIFI"},
    {ES_PLATFORM_TYPE_UNKNOWN, ""}};

// Functions -------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  esInit
// -----------------------------------------------------------------------------
ES_API_ERROR esInit(ES_PLATFORM_TYPE inType,
                    const es_InitParameter *inInitParameter) {
  return hal_esdk_init(inType, inInitParameter);
}

// -----------------------------------------------------------------------------
//  esGetPlatformType
// -----------------------------------------------------------------------------
ES_API_ERROR esGetPlatformType(ES_PLATFORM_TYPE *outType) {
  return hal_esdk_getPlatformType(outType);
}

// -----------------------------------------------------------------------------
//  esDispose
// -----------------------------------------------------------------------------
ES_API_ERROR esDispose(void) { return hal_esdk_dispose(); }

// -----------------------------------------------------------------------------
//  esGetErrorStr
// -----------------------------------------------------------------------------
const char *esGetErrorStr(ES_API_ERROR inError) {
  const char *kErrorStr[] = {"ES_SUCCESS",
                             "ES_OS_ERROR",
                             "ES_DEVICE_ERROR",
                             "ES_NOT_SUPPORTED",
                             "ES_NO_MEMORY_ERROR",
                             "ES_INVALID_PARAM_ERROR",
                             "ES_INVALID_CALL_ERROR",
                             "ES_INTERNAL_ERROR",
                             "ES_TIMEOUT_ERROR",
                             "ES_SDK_NOT_INITIALIZED_ERROR"};
  // if (inError >= ES_SUCCESS && inError <= ES_SDK_NOT_INITIALIZED_ERROR)
  //  NOTE : The following code assumes that ES_SUCCESS is defined as zero...
  if (inError <= ES_SDK_NOT_INITIALIZED_ERROR) return kErrorStr[inError];

  const char *kResultStr[] = {
      "ES_API_RESULT", "ES_RESULT_HANDLE_ALREADY_OPENED",
      "ES_RESULT_BUFFER_OVERRUN", "ES_RESULT_CAPTURE_FRAME_DATA_INCONSISTENCY"};

  if (inError >= ES_API_RESULT &&
      inError <= ES_RESULT_CAPTURE_FRAME_DATA_INCONSISTENCY)
    return kResultStr[inError - ES_API_RESULT];

  return "Unknown Error Code";
}

// -----------------------------------------------------------------------------
//  esGetPlatformTypeStr
// -----------------------------------------------------------------------------
const char *esGetPlatformTypeStr(ES_PLATFORM_TYPE inType) {
  if (inType == ES_PLATFORM_TYPE_UNKNOWN) return "ES_PLATFORM_TYPE_UNKNOWN";

  int i = 0;
  while (kPlatformTypeTable[i].type != ES_PLATFORM_TYPE_UNKNOWN) {
    if (kPlatformTypeTable[i].type == inType) break;
    i++;
  }
  return kPlatformTypeTable[i].name;
}

// -----------------------------------------------------------------------------
//  esGetPlatformTypeFromStr
// -----------------------------------------------------------------------------
ES_PLATFORM_TYPE esGetPlatformTypeFromStr(const char *inStr) {
  int i = 0;
  while (kPlatformTypeTable[i].type != ES_PLATFORM_TYPE_UNKNOWN) {
    if (strcmp(kPlatformTypeTable[i].name, inStr) == 0) break;
    i++;
  }
  return kPlatformTypeTable[i].type;
}