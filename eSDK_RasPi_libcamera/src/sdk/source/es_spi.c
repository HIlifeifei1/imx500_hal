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
#include "es_spi.h"

#include <string.h>

#include "hal_module.h"
#include "hal_spi.h"

// Functions -------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  esSPI_Open
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_Open(esSPI_Handle *outSPI, esModuleHandle inModule,
                        int inIndex) {
  int index;
  ES_API_ERROR result = hal_CheckModuleHandle(inModule, &index);
  if (result != ES_SUCCESS) return result;

  result = hal_SPI_Open(inModule, inIndex, &index);
  if (result != ES_SUCCESS && result != ES_RESULT_HANDLE_ALREADY_OPENED)
    return result;

  HAL_SPI_GET_HANDLE(outSPI, index);

  return result;
}

// -----------------------------------------------------------------------------
//  esSPI_Close
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_Close(esSPI_Handle inSPI) {
  int index;
  HAL_SPI_CHECK_HANDLE(inSPI, &index);

  return hal_SPI_Close(index);
}

// -----------------------------------------------------------------------------
//  esSPI_GetNum
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_GetNum(esModuleHandle inModule, int *outNum) {
  int index;
  ES_API_ERROR result = hal_CheckModuleHandle(inModule, &index);
  if (result != ES_SUCCESS) return result;

  HAL_SPI_GET_HANDLE_NUM(inModule, outNum);
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esSPI_GetName
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_GetName(esModuleHandle inModule, int inIndex,
                           size_t *ioBufSize, char *outBuf) {
  int index;
  ES_API_ERROR result = hal_CheckModuleHandle(inModule, &index);
  if (result != ES_SUCCESS) return result;

  return hal_SPI_GetName(inModule, inIndex, ioBufSize, outBuf);
}

// -----------------------------------------------------------------------------
//  esSPI_GetSS
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_GetSS(esSPI_Handle inSPI, bool *outSS) {
  int index;
  HAL_SPI_CHECK_HANDLE(inSPI, &index)

  return hal_SPI_GetSS(index, outSS);
}

// -----------------------------------------------------------------------------
//  esSPI_SetSS
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_SetSS(esSPI_Handle inSPI, bool inSS) {
  int index;
  HAL_SPI_CHECK_HANDLE(inSPI, &index)

  return hal_SPI_SetSS(index, inSS);
}

// -----------------------------------------------------------------------------
//  esSPI_SetCallback
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_SetCallback(esSPI_Handle inSPI,
                               void (*inCallback)(void *, size_t, void *),
                               void *inCallbackUserData) {
  int index;
  HAL_SPI_CHECK_HANDLE(inSPI, &index)

  return hal_SPI_SetCallback(index, inCallback, inCallbackUserData);
}

// -----------------------------------------------------------------------------
//  esSPI_SetAsyncCallback
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_SetAsyncCallback(esSPI_Handle inSPI,
                                    void (*inCallback)(void *)) {
  int index;
  HAL_SPI_CHECK_HANDLE(inSPI, &index)

  return hal_SPI_SetAsyncCallback(index, inCallback);
}

// -----------------------------------------------------------------------------
//  esSPI_GetReadTimeout
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_GetReadTimeout(esSPI_Handle inSPI, int *outReadTimeout) {
  int index;
  HAL_SPI_CHECK_HANDLE(inSPI, &index)

  return hal_SPI_GetReadTimeout(index, outReadTimeout);
}

// -----------------------------------------------------------------------------
//  esSPI_SetReadTimeout
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_SetReadTimeout(esSPI_Handle inSPI, int inReadTimeout) {
  int index;
  HAL_SPI_CHECK_HANDLE(inSPI, &index)

  return hal_SPI_SetReadTimeout(index, inReadTimeout);
}

// -----------------------------------------------------------------------------
//  esSPI_Write
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_Write(esSPI_Handle inSPI, size_t *ioDataSize,
                         const void *inData) {
  int index;
  HAL_SPI_CHECK_HANDLE(inSPI, &index)

  return hal_SPI_Write(index, ioDataSize, inData);
}

// -----------------------------------------------------------------------------
//  esSPI_Read
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_Read(esSPI_Handle inSPI, size_t *ioDataSize, void *outData) {
  int index;
  HAL_SPI_CHECK_HANDLE(inSPI, &index)

  return hal_SPI_Read(index, ioDataSize, outData);
}

// -----------------------------------------------------------------------------
//  esSPI_AsyncRead
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_AsyncRead(esSPI_Handle inSPI, void *inBufPtr,
                             size_t inBufSize, void *inCallbackUserData) {
  int index;
  HAL_SPI_CHECK_HANDLE(inSPI, &index)

  return hal_SPI_AsyncRead(index, inBufPtr, inBufSize, inCallbackUserData);
}

// -----------------------------------------------------------------------------
//  esSPI_AsyncWait
// -----------------------------------------------------------------------------
ES_API_ERROR esSPI_AsyncWait(esSPI_Handle inSPI, size_t *outDataSize,
                             int32 inTimeout) {
  int index;
  HAL_SPI_CHECK_HANDLE(inSPI, &index)

  return hal_SPI_AsyncWait(index, outDataSize, inTimeout);
}
