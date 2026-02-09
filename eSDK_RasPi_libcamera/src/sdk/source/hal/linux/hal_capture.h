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

#ifndef HAL_CAPTURE_H_
#define HAL_CAPTURE_H_

// Includes --------------------------------------------------------------------
#include "es_capture.h"
#include "es_device.h"
#include "es_i2c.h"
#include "es_module.h"
#include "hal_module.h"

// Macros ----------------------------------------------------------------------
#define HAL_CAPTURE_HANDLE_KEY ((HAL_HANDLE_BASE_KEY << 4) + 4)
#define HAL_CAPTURE_HANDLE_NUM 1
#define HAL_CAPTURE_CHECK_INDEX_RANGE(index)                      \
  {                                                               \
    if (index < 0) return ES_INVALID_PARAM_ERROR;                 \
    if (index > HAL_CAPTURE_HANDLE_NUM) return ES_INTERNAL_ERROR; \
  }
#define HAL_CAPTURE_GET_HANDLE_INDEX(handle, index) \
  { *(index) = hal_CheckHandle(*((uint32 *)handle), HAL_CAPTURE_HANDLE_KEY); }
#define HAL_CAPTURE_CHECK_HANDLE(handle, index)                         \
  {                                                                     \
    if (handle != &(gCaptureHandles[0])) return ES_INVALID_PARAM_ERROR; \
    HAL_CAPTURE_GET_HANDLE_INDEX(handle, index)                         \
    HAL_CAPTURE_CHECK_INDEX_RANGE(*(index))                             \
  }
#define HAL_CAPTURE_GET_HANDLE(handle, index) \
  { *(handle) = &(gCaptureHandles[index]); }
#define HAL_CAPTURE_GET_HANDLE_NUM(handle, num) \
  { *(num) = HAL_CAPTURE_HANDLE_NUM; }
#define HAL_CAPTURE_CHECK_IS_OPEND(index)               \
  {                                                     \
    ES_API_ERROR M_result = hal_CaptureIsOpened(index); \
    if (M_result != ES_SUCCESS) return M_result;        \
  }

// Global Variables ------------------------------------------------------------
extern const uint32 gCaptureHandles[HAL_CAPTURE_HANDLE_NUM];

// Functions -------------------------------------------------------------------
ES_API_ERROR hal_CaptureOpen(esModuleHandle inModule, int inCaptureIndex,
                             int *outIndex);
ES_API_ERROR hal_CaptureClose(int inIndex);

ES_API_ERROR hal_CaptureGetNum(esModuleHandle inModule, int *outNum);
ES_API_ERROR hal_CaptureGetName(esModuleHandle inModule, int inCaptureIndex,
                                size_t *ioBufSize, char *outBuf);

ES_API_ERROR hal_CaptureIsOpened(int inIndex);

ES_API_ERROR hal_CaptureGetFormatNum(int inIndex, int *outNum);
ES_API_ERROR hal_CaptureGetFormat(int inIndex, int inFormatIndex,
                                  esCaptureFormat *outFormat);
ES_API_ERROR hal_CaptureGetIntervalNum(int inIndex, int inFormatIndex,
                                       int *outNum);
ES_API_ERROR hal_CaptureGetInterval(int inIndex, int inFormatIndex,
                                    int inIntervalIndex,
                                    esCaptureInterval *outInterval);

ES_API_ERROR hal_CaptureStartStream(int inIndex,
                                    const esCaptureFormat *inFormat,
                                    const esCaptureInterval *inInterval);
ES_API_ERROR hal_CaptureStopStream(int inIndex);

ES_API_ERROR hal_CaptureGetImage(int inIndex, size_t *ioImageSize,
                                 void *outImage, uint32 *outFrameCount);
ES_API_ERROR hal_CaptureGetEmbeddedData(int inIndex, size_t *ioDataSize,
                                        void *outData, uint32 *outDataCount);
ES_API_ERROR hal_CaptureGetImageWithEmbeddedData(
    int inIndex, size_t *ioImageSize, void *outImage, size_t *ioDataSize,
    void *outData, uint32 *outFrameCount, uint32 *outDataCount);

ES_API_ERROR hal_CaptureGetParameter(int inIndex, int inParamID,
                                     esParam *ioParameter, bool inIsRaw);
ES_API_ERROR hal_CaptureSetParameter(int inIndex, int inParamID,
                                     esParam inParameter, bool inIsRaw);
ES_API_ERROR hal_CaptureGetParameterDefault(int inIndex, int inParamID,
                                            esParam *ioParameter, bool inIsRaw);
ES_API_ERROR hal_CaptureGetParameterMin(int inIndex, int inParamID,
                                        esParam *ioParameter, bool inIsRaw);
ES_API_ERROR hal_CaptureGetParameterMax(int inIndex, int inParamID,
                                        esParam *ioParameter, bool inIsRaw);

ES_API_ERROR hal_CaptureGetNextAvailParam(int inIndex, int *ioParamID);
ES_API_ERROR hal_CaptureIsParamAvailable(int inIndex, int inParamID,
                                         bool *outAvilable);
ES_API_ERROR hal_CaptureIsParamReadOnly(int inIndex, int inParamID,
                                        bool *outReadOnly);
ES_API_ERROR hal_CaptureIsParamWriteOnly(int inIndex, int inParamID,
                                         bool *outWriteOnly);

#endif  // #ifdef HAL_CAPTURE_H_
