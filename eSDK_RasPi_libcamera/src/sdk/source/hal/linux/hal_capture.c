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
#include "hal_capture.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#include "capture_interface.h"
#include "device/es_imx500.h"
#include "es_device.h"
#include "es_i2c.h"
#include "es_spi.h"
#include "hal_globals.h"
#include "hal_module.h"
#ifdef HAL_USE_MMAL
#include "capture_mmal.h"
#endif

// Macros ----------------------------------------------------------------------
#define HAL_CAPTURE_HANDLE_KEY0        ((HAL_CAPTURE_HANDLE_KEY << 4) + 0)
#define HAL_CAPTURE_HANDLE_KEY1        ((HAL_CAPTURE_HANDLE_KEY << 4) + 1)
#define HAL_CAPTURE_CAPTURE_FORMAT_NUM 1
#define HAL_CAPTURE_TIMEOUT            5  // sec
#define HAL_FOURCC(c0, c1, c2, c3)                             \
  ((uint32)(c0) | ((uint32)(c1) << 8) | ((uint32)(c2) << 16) | \
   ((uint32)(c3) << 24))  // Little endian fourcc
#define HAL_FOURCC_BE(c0, c1, c2, c3) (HAL_FOURCC(c0, c1, c2, c3) | (1u << 31))

#define IMG_FULL_RAW_BUF_WIDTH     4056
#define IMG_FULL_RAW_BUF_HEIGHT    3040
#define IMG_FULL_RAW_BUF_LINE_SIZE 5088
#define IMG_FULL_RAW_BUF_SIZE \
  (IMG_FULL_RAW_BUF_LINE_SIZE * IMG_FULL_RAW_BUF_HEIGHT)
#define IMG_FULL_RAW_WIDTH  4056
#define IMG_FULL_RAW_HEIGHT 3040

// Typedefs --------------------------------------------------------------------
typedef struct {
  uint32 openCount;
  bool is_powered;
  esModuleHandle moduleHandle;
  esDeviceHandle deviceHandle;
  esI2C_Handle i2cHandle;
  hal::CaptureInterface *capture;
} esCaptureHandleState;

// Global Variables ------------------------------------------------------------
const uint32 gCaptureHandles[HAL_CAPTURE_HANDLE_NUM] = {
    HAL_CAPTURE_HANDLE_KEY0};
esCaptureHandleState gCaptureStates[HAL_CAPTURE_HANDLE_NUM] = {
    {0, false, NULL, NULL, NULL, NULL}};
const char *gCaptureName = "imx500";

// Functions -------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  hal_CaptureOpen
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureOpen(esModuleHandle inModule, int inCaptureIndex,
                             int *outIndex) {
  HAL_CAPTURE_CHECK_INDEX_RANGE(inCaptureIndex);

  if (gCaptureStates[inCaptureIndex].openCount != 0) {
    gCaptureStates[inCaptureIndex].openCount++;
    *outIndex = inCaptureIndex;
    return ES_RESULT_HANDLE_ALREADY_OPENED;
  }

  esDeviceHandle deviceHandle;
  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  result = esDeviceOpen(&deviceHandle, inModule, 0);
  if (result != ES_SUCCESS && result != ES_RESULT_HANDLE_ALREADY_OPENED)
    return result;

  result = esI2C_Open(&i2cHandle, inModule, 0);
  if (result != ES_SUCCESS && result != ES_RESULT_HANDLE_ALREADY_OPENED) {
    esDeviceClose(deviceHandle);
    return result;
  }

  gCaptureStates[inCaptureIndex].openCount    = 1;
  gCaptureStates[inCaptureIndex].is_powered   = false;
  gCaptureStates[inCaptureIndex].moduleHandle = inModule;
  gCaptureStates[inCaptureIndex].deviceHandle = deviceHandle;
  gCaptureStates[inCaptureIndex].i2cHandle    = i2cHandle;
  gCaptureStates[inCaptureIndex].capture      = NULL;
  *outIndex                                   = inCaptureIndex;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureClose
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureClose(int inIndex) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  if (gCaptureStates[inIndex].openCount != 1) {
    gCaptureStates[inIndex].openCount--;
    return ES_SUCCESS;
  }
  gCaptureStates[inIndex].openCount = 0;

  esDeviceClose(gCaptureStates[inIndex].deviceHandle);
  esI2C_Close(gCaptureStates[inIndex].i2cHandle);
  if (gCaptureStates[inIndex].capture != NULL) {
    gCaptureStates[inIndex].capture->close();
    delete gCaptureStates[inIndex].capture;
  }

  gCaptureStates[inIndex].is_powered   = false;
  gCaptureStates[inIndex].moduleHandle = NULL;
  gCaptureStates[inIndex].deviceHandle = NULL;
  gCaptureStates[inIndex].i2cHandle    = NULL;
  gCaptureStates[inIndex].capture      = NULL;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetNum
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetNum(esModuleHandle inModule, int *outNum) {
  // TODO : Need to check inModule

  *outNum = 1;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetName
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetName(esModuleHandle inModule, int inCaptureIndex,
                                size_t *ioBufSize, char *outBuf) {
  HAL_CAPTURE_CHECK_INDEX_RANGE(inCaptureIndex);

  size_t len = strlen(gCaptureName) + 1;
  if (outBuf == NULL) {
    *ioBufSize = len;
    return ES_SUCCESS;
  }
  if (*ioBufSize < len) return ES_INVALID_PARAM_ERROR;

  memcpy(outBuf, gCaptureName, len);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceIsOpened
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureIsOpened(int inIndex) {
  HAL_CAPTURE_CHECK_INDEX_RANGE(inIndex);

  if (gCaptureStates[inIndex].openCount == 0) return ES_INVALID_PARAM_ERROR;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetFormatNum
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetFormatNum(int inIndex, int *outNum) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  *outNum = HAL_CAPTURE_CAPTURE_FORMAT_NUM;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetFormat
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetFormat(int inIndex, int inFormatIndex,
                                  esCaptureFormat *outFormat) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  if (inIndex >= HAL_CAPTURE_CAPTURE_FORMAT_NUM) return ES_INVALID_PARAM_ERROR;

  // TODO : We need to add more formats
  // We might need to retrieve the following values from the sensor register
  // settings
  memset(outFormat, 0, sizeof(esCaptureFormat));
  outFormat->width  = IMG_FULL_RAW_BUF_WIDTH;
  outFormat->height = IMG_FULL_RAW_BUF_HEIGHT;
  outFormat->pixelFormat =
      HAL_FOURCC('R', 'G', '1', '0');  // V4L2_PIX_FMT_SRGGB10
  outFormat->field        = 1;         // V4L2_FIELD_NONE (Progressive format)
  outFormat->bytesperline = IMG_FULL_RAW_BUF_LINE_SIZE;
  outFormat->sizeimage    = IMG_FULL_RAW_BUF_SIZE;

  uint16 ch7_x, ch7_y, ch8_x, ch8_y;
  uint8 ch7_vcid, ch7_dt, ch7_packing;
  uint8 ch8_vcid, ch8_dt, ch8_packing;
  ES_API_ERROR result;

  result = esIMX500_DNN_GetOutputSetting(
      gCaptureStates[inIndex].deviceHandle, &ch7_x, &ch7_y, &ch7_vcid, &ch7_dt,
      &ch7_packing, &ch8_x, &ch8_y, &ch8_vcid, &ch8_dt, &ch8_packing);
  if (result == ES_SUCCESS) {
    outFormat->dnn_ch7_x       = ch7_x;
    outFormat->dnn_ch7_y       = ch7_y;
    outFormat->dnn_ch7_vcid    = ch7_vcid;
    outFormat->dnn_ch7_dt      = ch7_dt;
    outFormat->dnn_ch7_packing = ch7_packing;
    //
    outFormat->dnn_ch8_x       = ch8_x;
    outFormat->dnn_ch8_y       = ch8_y;
    outFormat->dnn_ch8_vcid    = ch8_vcid;
    outFormat->dnn_ch8_dt      = ch8_dt;
    outFormat->dnn_ch8_packing = ch8_packing;
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetIntervalNum
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetIntervalNum(int inIndex, int inFormatIndex,
                                       int *outNum) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  if (inIndex >= HAL_CAPTURE_CAPTURE_FORMAT_NUM) return ES_INVALID_PARAM_ERROR;

  *outNum = 1;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetInterval
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetInterval(int inIndex, int inFormatIndex,
                                    int inIntervalIndex,
                                    esCaptureInterval *outInterval) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  if (inIndex >= HAL_CAPTURE_CAPTURE_FORMAT_NUM) return ES_INVALID_PARAM_ERROR;

  if (inIntervalIndex >= 1) return ES_INVALID_PARAM_ERROR;

  // TODO : We need to add more frame rates
  memset(outInterval, 0, sizeof(esCaptureInterval));
  outInterval->type                 = 1;  // V4L2_FRMIVAL_TYPE_DISCRETE
  outInterval->discrete.numerator   = 1;
  outInterval->discrete.denominator = 60;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureStartStream
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureStartStream(int inIndex,
                                    const esCaptureFormat *inFormat,
                                    const esCaptureInterval *inInterval) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  // TODO : Need to check inFormat and inInterval here

#ifdef HAL_USE_MMAL
  gCaptureStates[inIndex].capture = new hal::mmal::Capture();
  if (gCaptureStates[inIndex].capture == NULL) return ES_NO_MEMORY_ERROR;
#else
  return ES_INVALID_CALL_ERROR;
#endif

  bool result;
  result = gCaptureStates[inIndex].capture->open("");
  if (result)
    result = gCaptureStates[inIndex].capture->init(inFormat->width,
                                                   inFormat->height, 0);
  if (result) result = gCaptureStates[inIndex].capture->startCapture();

  if (result == false) {
    gCaptureStates[inIndex].capture->dispose();
    gCaptureStates[inIndex].capture->close();
    delete gCaptureStates[inIndex].capture;
    gCaptureStates[inIndex].capture = NULL;
    return ES_OS_ERROR;
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureStopStream
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureStopStream(int inIndex) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  if (gCaptureStates[inIndex].capture == NULL) return ES_INVALID_CALL_ERROR;

  gCaptureStates[inIndex].capture->stopCapture();
  gCaptureStates[inIndex].capture->dispose();
  gCaptureStates[inIndex].capture->close();
  delete gCaptureStates[inIndex].capture;
  gCaptureStates[inIndex].capture = NULL;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetImage
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetImage(int inIndex, size_t *ioImageSize,
                                 void *outImage, uint32 *outFrameCount) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  if (gCaptureStates[inIndex].capture == NULL) return ES_INVALID_CALL_ERROR;

  bool result;
  result = gCaptureStates[inIndex].capture->captureFrame(
      outImage, ioImageSize, outFrameCount, HAL_CAPTURE_TIMEOUT);
  if (result == false) return ES_OS_ERROR;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetEmbeddedData
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetEmbeddedData(int inIndex, size_t *ioDataSize,
                                        void *outData, uint32 *outDataCount) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  if (gCaptureStates[inIndex].capture == NULL) return ES_INVALID_CALL_ERROR;

  bool result;
  unsigned int dataCount;
  result = gCaptureStates[inIndex].capture->captureData(
      outData, ioDataSize, outDataCount, HAL_CAPTURE_TIMEOUT);
  if (result == false) return ES_OS_ERROR;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetImageWithEmbeddedData
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetImageWithEmbeddedData(
    int inIndex, size_t *ioImageSize, void *outImage, size_t *ioDataSize,
    void *outData, uint32 *outFrameCount, uint32 *outDataCount) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  if (gCaptureStates[inIndex].capture == NULL) return ES_INVALID_CALL_ERROR;

  bool result;
  result = gCaptureStates[inIndex].capture->captureFrameWithData(
      outImage, ioImageSize, outFrameCount, outData, ioDataSize, outDataCount,
      HAL_CAPTURE_TIMEOUT);
  if (result == false) return ES_OS_ERROR;

  if (*outFrameCount != *outDataCount) {
    // printf("Frame/Data count inconsistency : %u, %u\n", *outFrameCount,
    // *outDataCount);
    return ES_RESULT_CAPTURE_FRAME_DATA_INCONSISTENCY;
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetParameter
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetParameter(int inIndex, int inParamID,
                                     esParam *ioParameter, bool inIsRaw) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureSetParameter
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureSetParameter(int inIndex, int inParamID,
                                     esParam inParameter, bool inIsRaw) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetParameterDefault
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetParameterDefault(int inIndex, int inParamID,
                                            esParam *ioParameter,
                                            bool inIsRaw) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetParameterMin
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetParameterMin(int inIndex, int inParamID,
                                        esParam *ioParameter, bool inIsRaw) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetParameterMax
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetParameterMax(int inIndex, int inParamID,
                                        esParam *ioParameter, bool inIsRaw) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureGetNextAvailParam
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureGetNextAvailParam(int inIndex, int *ioParamID) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureIsParamAvailable
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureIsParamAvailable(int inIndex, int inParamID,
                                         bool *outAvilable) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureIsParamReadOnly
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureIsParamReadOnly(int inIndex, int inParamID,
                                        bool *outReadOnly) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_CaptureIsParamWriteOnly
// -----------------------------------------------------------------------------
ES_API_ERROR hal_CaptureIsParamWriteOnly(int inIndex, int inParamID,
                                         bool *outWriteOnly) {
  HAL_CAPTURE_CHECK_IS_OPEND(inIndex);

  return ES_SUCCESS;
}
