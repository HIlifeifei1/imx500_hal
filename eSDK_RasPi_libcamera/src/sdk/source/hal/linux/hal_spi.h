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

#ifndef HAL_SPI_H_
#define HAL_SPI_H_

// Includes --------------------------------------------------------------------
// #include "hal_core.h"
#include "es_types.h"

// Macros ----------------------------------------------------------------------
#define HAL_SPI_HANDLE_KEY ((HAL_HANDLE_BASE_KEY << 4) + 5)
#define HAL_SPI_HANDLE_NUM 1
#define HAL_SPI_CHECK_INDEX_RANGE(index)                      \
  {                                                           \
    if (index < 0) return ES_INVALID_PARAM_ERROR;             \
    if (index > HAL_SPI_HANDLE_NUM) return ES_INTERNAL_ERROR; \
  }
#define HAL_SPI_CHECK_HANDLE(handle, index)                              \
  {                                                                      \
    if (handle != &(gSPIHandles[0])) return ES_INVALID_PARAM_ERROR;      \
    *(index) = hal_CheckHandle(*((uint32 *)handle), HAL_SPI_HANDLE_KEY); \
    HAL_SPI_CHECK_INDEX_RANGE(*(index))                                  \
  }
#define HAL_SPI_GET_HANDLE(handle, index) \
  { *(handle) = &(gSPIHandles[index]); }
#define HAL_SPI_GET_HANDLE_NUM(handle, num) \
  { *(num) = HAL_SPI_HANDLE_NUM; }

// Global Variables ------------------------------------------------------------
extern const uint32 gSPIHandles[HAL_SPI_HANDLE_NUM];

// Functions -------------------------------------------------------------------
ES_API_ERROR hal_SPI_Open(esModuleHandle inModule, int inSPI_Index,
                          int *outIndex);
ES_API_ERROR hal_SPI_Close(int inIndex);
ES_API_ERROR hal_SPI_GetName(esModuleHandle inModule, int inSPI_Index,
                             size_t *ioBufSize, char *outBuf);
ES_API_ERROR hal_SPI_GetSS(int inIndex, bool *outSS);
ES_API_ERROR hal_SPI_SetSS(int inIndex, bool inSS);
ES_API_ERROR hal_SPI_SetCallback(int inIndex,
                                 void (*inCallback)(void *, size_t, void *),
                                 void *inCallbackUserData);
ES_API_ERROR hal_SPI_SetAsyncCallback(int inIndex, void (*inCallback)(void *));
ES_API_ERROR hal_SPI_GetReadTimeout(int inIndex, int *outReadTimeout);
ES_API_ERROR hal_SPI_SetReadTimeout(int inIndex, int inReadTimeout);
ES_API_ERROR hal_SPI_Write(int inIndex, size_t *ioDataSize, const void *inData);
ES_API_ERROR hal_SPI_Read(int inIndex, size_t *ioDataSize, void *outData);
ES_API_ERROR hal_SPI_AsyncRead(int inIndex, void *inBufPtr, size_t inBufSize,
                               void *inCallbackUserData);
ES_API_ERROR hal_SPI_AsyncWait(int inIndex, size_t *outDataSize,
                               int32 inTimeout);

#endif  // #ifdef HAL_SPI_H_
