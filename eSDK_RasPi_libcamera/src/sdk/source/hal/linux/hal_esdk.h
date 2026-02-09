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

#ifndef HAL_ESDK_H_
#define HAL_ESDK_H_

// Includes --------------------------------------------------------------------
#include "es_types.h"
#include "esdk.h"

// Functions -------------------------------------------------------------------
ES_API_ERROR hal_esdk_init(ES_PLATFORM_TYPE inType,
                           const es_InitParameter *inInitParameter);
ES_API_ERROR hal_esdk_getPlatformType(ES_PLATFORM_TYPE *outType);
ES_API_ERROR hal_esdk_dispose();
ES_API_ERROR hal_esdk_wait(uint32 inWait_ms);

#endif  // #ifdef HAL_ESDK_H_
