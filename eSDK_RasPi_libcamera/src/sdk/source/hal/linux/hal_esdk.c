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
#include "hal_esdk.h"

#include <stdlib.h>
#include <unistd.h>

#include "hal_globals.h"
#ifdef ESDK_RASPI
#include <sys/utsname.h>
#endif
#ifdef HAL_USE_LIBCAMERA
#include "libcamera_helper.h"
#endif

// Macros ----------------------------------------------------------------------
#define HAL_SPI_BUF_DEFAULT_SIZE 4096

// Constants -------------------------------------------------------------------
const es_InitParameter kHAL_InitDefault = {HAL_SPI_BUF_DEFAULT_SIZE,
                                           HAL_SPI_BUF_DEFAULT_SIZE};

// Global Variables ------------------------------------------------------------
hal_SDKParams gSDKParams = {ES_PLATFORM_TYPE_UNKNOWN};
#ifdef HAL_USE_LIBCAMERA
hal::libcameraHelper gHAL_libcameraHelper;
#endif

// Functions -------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  hal_esdk_init
// -----------------------------------------------------------------------------
ES_API_ERROR hal_esdk_init(ES_PLATFORM_TYPE inType,
                           const es_InitParameter *inInitParameter) {
  if (inType != ES_RASPI_SONY_POC &&
#ifdef HAL_USE_LIBCAMERA
      inType != ES_RASPI_LUCID_DETECT &&
#endif
      inType != ES_RASPI_LUCID_TYPE2A && inType != ES_RASPI_LUCID_TYPE2A_GPIO &&
      inType != ES_RASPI_LUCID_CM4)
    return ES_INVALID_PARAM_ERROR;

  gSDKParams.platform_type = inType;

#ifdef ESDK_RASPI
  struct utsname uname_buf;
  if (uname(&uname_buf) == 0) {
    char *endPtr;
    gSDKParams.kernel_ver = strtol(uname_buf.release, &endPtr, 10);
  } else {
    gSDKParams.kernel_ver = 0;  // Failed to get kernel version
  }
#endif

#ifdef HAL_USE_LIBCAMERA
  int32 moduleType;
  if (gHAL_libcameraHelper.init(&moduleType) == false) return ES_INTERNAL_ERROR;
  if (inType == ES_RASPI_LUCID_DETECT) {
    if (moduleType != ES_RASPI_LUCID_TYPE2A &&
        moduleType != ES_RASPI_LUCID_TYPE2A_GPIO &&
        moduleType != ES_RASPI_LUCID_CM4) {
      gSDKParams.platform_type = ES_PLATFORM_TYPE_UNKNOWN;
      return ES_INVALID_PARAM_ERROR;
    }
    gSDKParams.platform_type = (ES_PLATFORM_TYPE)moduleType;
  } else {
    if (inType != moduleType)
      HAL_LOG_WARNING(
          "inType(0x%X) didn't match the detected module type (0x%X)",
          (int)inType, (int)moduleType);
  }
#endif
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_esdk_getPlatformType
// -----------------------------------------------------------------------------
ES_API_ERROR hal_esdk_getPlatformType(ES_PLATFORM_TYPE *outType) {
  if (gSDKParams.platform_type == ES_PLATFORM_TYPE_UNKNOWN)
    return ES_INVALID_CALL_ERROR;

  *outType = gSDKParams.platform_type;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_esdk_dispose
// -----------------------------------------------------------------------------
ES_API_ERROR hal_esdk_dispose() {
#ifdef HAL_USE_LIBCAMERA
  gHAL_libcameraHelper.dispose();
#endif

  gSDKParams.platform_type = ES_PLATFORM_TYPE_UNKNOWN;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_esdk_wait
// -----------------------------------------------------------------------------
ES_API_ERROR hal_esdk_wait(uint32 inWait_ms) {
  usleep(inWait_ms * 1000);  // usleep is us

  return ES_SUCCESS;
}
