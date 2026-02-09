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

#ifndef HAL_GLOBALS_H_
#define HAL_GLOBALS_H_

// Includes --------------------------------------------------------------------
#include "es_types.h"
#include "esdk.h"

// Typedefs --------------------------------------------------------------------
typedef struct {
  ES_PLATFORM_TYPE platform_type;

#ifdef ESDK_RASPI
  int kernel_ver;
#endif

} hal_SDKParams;

// Global Variables ------------------------------------------------------------
extern hal_SDKParams gSDKParams;

#endif  // #ifdef HAL_GLOBALS_H_
