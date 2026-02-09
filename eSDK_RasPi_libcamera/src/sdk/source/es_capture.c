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
#include "es_capture.h"

#include "hal_capture.h"
#include "hal_esdk.h"
#include "hal_module.h"

// Functions -------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  esCaptureOpen
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureOpen(esCaptureHandle *outCapture, esModuleHandle inModule,
                           int inIndex) {
  int index;
  ES_API_ERROR result = hal_CheckModuleHandle(inModule, &index);
  if (result != ES_SUCCESS) return result;

  result = hal_CaptureOpen(inModule, inIndex, &index);
  if (result != ES_SUCCESS && result != ES_RESULT_HANDLE_ALREADY_OPENED)
    return result;

  HAL_CAPTURE_GET_HANDLE(outCapture, index);

  return result;
}

// -----------------------------------------------------------------------------
//  esCaptureClose
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureClose(esCaptureHandle inCapture) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureClose(index);
}

// -----------------------------------------------------------------------------
//  esCaptureGetNum
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetNum(esModuleHandle inModule, int *outNum) {
  int index;
  ES_API_ERROR result = hal_CheckModuleHandle(inModule, &index);
  if (result != ES_SUCCESS) return result;

  HAL_CAPTURE_GET_HANDLE_NUM(inModule, outNum);
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esCaptureGetName
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetName(esModuleHandle inModule, int inIndex,
                              size_t *ioBufSize, char *outBuf) {
  return hal_CaptureGetName(inModule, inIndex, ioBufSize, outBuf);
}

// -----------------------------------------------------------------------------
//  esCaptureGetFormatNum
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetFormatNum(esCaptureHandle inCapture, int *outNum) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetFormatNum(index, outNum);
}

// -----------------------------------------------------------------------------
//  esCaptureGetFormat
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetFormat(esCaptureHandle inCapture, int inFormatIndex,
                                esCaptureFormat *outFormat) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetFormat(index, inFormatIndex, outFormat);
}

// -----------------------------------------------------------------------------
//  esCaptureGetIntervalNum
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetIntervalNum(esCaptureHandle inCapture,
                                     int inFormatIndex, int *outNum) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetIntervalNum(index, inFormatIndex, outNum);
}

// -----------------------------------------------------------------------------
//  esCaptureGetInterval
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetInterval(esCaptureHandle inCapture, int inFormatIndex,
                                  int inIntervalIndex,
                                  esCaptureInterval *outInterval) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetInterval(index, inFormatIndex, inIntervalIndex,
                                outInterval);
}

// -----------------------------------------------------------------------------
//  esCaptureStartStream
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureStartStream(esCaptureHandle inCapture,
                                  const esCaptureFormat *inFormat,
                                  const esCaptureInterval *inInterval) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureStartStream(index, inFormat, inInterval);
}

// -----------------------------------------------------------------------------
//  esCaptureStopStream
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureStopStream(esCaptureHandle inCapture) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureStopStream(index);
}

// -----------------------------------------------------------------------------
//  esCaptureGetImage
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetImage(esCaptureHandle inCapture, size_t *ioImageSize,
                               void *outImage, uint32 *outFrameCount) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetImage(index, ioImageSize, outImage, outFrameCount);
}

// -----------------------------------------------------------------------------
//  esCaptureGetEmbeddedData
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetEmbeddedData(esCaptureHandle inCapture,
                                      size_t *ioDataSize, void *outData,
                                      uint32 *outDataCount) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetEmbeddedData(index, ioDataSize, outData, outDataCount);
}

// -----------------------------------------------------------------------------
//  esCaptureGetImageWithEmbeddedData
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetImageWithEmbeddedData(
    esCaptureHandle inCapture, size_t *ioImageSize, void *outImage,
    size_t *ioDataSize, void *outData, uint32 *outFrameCount,
    uint32 *outDataCount) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetImageWithEmbeddedData(index, ioImageSize, outImage,
                                             ioDataSize, outData, outFrameCount,
                                             outDataCount);
}

// -----------------------------------------------------------------------------
//  esCaptureGetParameter
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetParameter(esCaptureHandle inCapture, int inParamID,
                                   esParam *ioParameter) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetParameter(index, inParamID, ioParameter, false);
}

// -----------------------------------------------------------------------------
//  esCaptureSetParameter
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureSetParameter(esCaptureHandle inCapture, int inParamID,
                                   esParam inParameter) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureSetParameter(index, inParamID, inParameter, false);
}

// -----------------------------------------------------------------------------
//  esCaptureGetParameterDefault
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetParameterDefault(esCaptureHandle inCapture,
                                          int inParamID, esParam *ioParameter) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetParameterDefault(index, inParamID, ioParameter, false);
}

// -----------------------------------------------------------------------------
//  esCaptureGetParameterMin
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetParameterMin(esCaptureHandle inCapture, int inParamID,
                                      esParam *ioParameter) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetParameterMin(index, inParamID, ioParameter, false);
}

// -----------------------------------------------------------------------------
//  esCaptureGetParameterMax
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetParameterMax(esCaptureHandle inCapture, int inParamID,
                                      esParam *ioParameter) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetParameterMax(index, inParamID, ioParameter, false);
}

// -----------------------------------------------------------------------------
//  esCaptureGetRawParameter
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetRawParameter(esCaptureHandle inCapture, int inParamID,
                                      esParam *ioParameter) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetParameter(index, inParamID, ioParameter, true);
}

// -----------------------------------------------------------------------------
//  esCaptureSetRawParameter
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureSetRawParameter(esCaptureHandle inCapture, int inParamID,
                                      esParam inParameter) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureSetParameter(index, inParamID, inParameter, true);
}

// -----------------------------------------------------------------------------
//  esCaptureGetRawParameterDefault
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetRawParameterDefault(esCaptureHandle inCapture,
                                             int inParamID,
                                             esParam *ioParameter) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetParameterDefault(index, inParamID, ioParameter, true);
}

// -----------------------------------------------------------------------------
//  esCaptureGetRawParameterMin
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetRawParameterMin(esCaptureHandle inCapture,
                                         int inParamID, esParam *ioParameter) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetParameterMin(index, inParamID, ioParameter, true);
}

// -----------------------------------------------------------------------------
//  esCaptureGetRawParameterMax
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetRawParameterMax(esCaptureHandle inCapture,
                                         int inParamID, esParam *ioParameter) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetParameterMax(index, inParamID, ioParameter, true);
}

// -----------------------------------------------------------------------------
//  esCaptureGetNextAvailParam
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureGetNextAvailParam(esCaptureHandle inCapture,
                                        int *ioParamID) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureGetNextAvailParam(index, ioParamID);
}

// -----------------------------------------------------------------------------
//  esCaptureIsParamAvailable
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureIsParamAvailable(esCaptureHandle inCapture, int inParamID,
                                       bool *outAvilable) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureIsParamAvailable(index, inParamID, outAvilable);
}

// -----------------------------------------------------------------------------
//  esCaptureIsParamReadOnly
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureIsParamReadOnly(esCaptureHandle inCapture, int inParamID,
                                      bool *outReadOnly) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureIsParamReadOnly(index, inParamID, outReadOnly);
}

// -----------------------------------------------------------------------------
//  esCaptureIsParamWriteOnly
// -----------------------------------------------------------------------------
ES_API_ERROR esCaptureIsParamWriteOnly(esCaptureHandle inCapture, int inParamID,
                                       bool *outWriteOnly) {
  int index;
  HAL_CAPTURE_CHECK_HANDLE(inCapture, &index);

  return hal_CaptureIsParamWriteOnly(index, inParamID, outWriteOnly);
}
