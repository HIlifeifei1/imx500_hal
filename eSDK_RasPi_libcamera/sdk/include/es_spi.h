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
/*!
  \file     es_spi.h
  \version  1.0.0
  \brief    SPI bus access functions (SPI bus access interface)
*/

#ifndef E_SDK_SPI_H_
#define E_SDK_SPI_H_
#ifdef __cplusplus
extern "C" {
#endif

// Includes --------------------------------------------------------------------
#include "es_types.h"

// Types -----------------------------------------------------------------------
/**
 * Handle for the SPI bus
 */
typedef const void *esSPI_Handle;

// Functions -------------------------------------------------------------------
/**
 * \b esSPI_Open opens and initializes a spi bus from the specified
 * module handle.
 * The opened bus must be closed (\b esSPI_Close) when no longer needed.
 *
 * @param[out]    outSPI          Opend, reday-to-use handle for the spi bus
 * @param[in]     inModule        Handle for the module
 * @param[in]     inIndex         Index of the spi bus
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_Open(esSPI_Handle *outSPI, esModuleHandle inModule,
                        int inIndex);

/**
 * \b esSPI_Close closes and cleans up a spi bus opened by
 * \b esSPI_Open.
 * The opened bus must be closed by this function when no longer needed.
 *
 * @param[in]     inSPI           Handle of the spi bus for closing
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_Close(esSPI_Handle inSPI);

/**
 * \b esSPI_GetNum retrieves the number of the spi bus associated
 * with the specified module handle
 *
 * @param[in]     inModule        Handle of the module
 * @param[out]    outNum          Number of the bus
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_GetNum(esModuleHandle inModule, int *outNum);

/**
 * \b esSPI_GetName copies the name of the spi bus specified by an index into
 * the buffer.
 *
 * @param[in]     inModule        Handle of the module
 * @param[in]     inIndex         Index of the spi bus
 * @param[inout]  ioBufSize       Size of the buffer (The function sets the
 * length of the name copied into the buffer)
 * @param[out]    outBuf          Buffer for storing the name of the device
 * (Null terminated char string)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_GetName(esModuleHandle inModule, int inIndex,
                           size_t *ioBufSize, char *outBuf);

/**
 * \b esSPI_GetSS get the SS line status
 *
 * @param[in]     inSPI           Handle of the spi bus
 * @param[out]    outSS           SS line status (false='L' and true='H')
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_GetSS(esSPI_Handle inSPI, bool *outSS);

/**
 * \b esSPI_GetSS get the SS line status
 *
 * @param[in]     inSPI           Handle of the spi bus
 * @param[in]     inSS           SS line status (false='L' and true='H')
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_SetSS(esSPI_Handle inSPI, bool inSS);

/**
 * \b esSPI_SetCallback sets a callback function for read operation.
 * The callback function should be
 * CallbackFunc(void *inBufferPtr, size_t inBufferSize, void *inUserDataPtr).
 * Where,
 *   inBufferPtr is the pointer for the SPI received data buffer
 *   inBufferSize is the size of the SPI received data buffer
 *   inUserDataPtr is the pointer for the user data specified with
 * esSPI_SetCallback()
 *
 * @param[in]     inSPI           Handle of the spi bus
 * @param[in]     inCallback      Callback function which is called after each
 * divided SPI read finished
 * @param[in]     inCallbackUserData  User data which is passed to the callback
 * function (can be NULL)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_SetCallback(esSPI_Handle inSPI,
                               void (*inCallback)(void *, size_t, void *),
                               void *inCallbackUserData);

/**
 * \b esSPI_SetAsyncCallback sets a callback function for async read operation
 *
 * @param[in]     inSPI           Handle of the spi bus
 * @param[in]     inCallback      Callback function which is called after the
 * SPI read finished
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_SetAsyncCallback(esSPI_Handle inSPI,
                                    void (*inCallback)(void *));

/**
 * \b esSPI_GetReadTimeout gets a timeout value for read operation
 *
 * @param[in]     inSPI           Handle of the spi bus
 * @param[out]    outReadTimeout  Timeout value in milliseconds
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_GetReadTimeout(esSPI_Handle inSPI, int *outReadTimeout);

/**
 * \b esSPI_SetReadTimeout sets a timeout value for read operation
 *
 * @param[in]     inSPI           Handle of the spi bus
 * @param[in]     inReadTimeout   Timeout value in milliseconds
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_SetReadTimeout(esSPI_Handle inSPI, int inReadTimeout);

/**
 * \b esSPI_Write writes data to the spi slave device
 *
 * @param[in]     inSPI           Handle of the spi bus
 * @param[inout]  ioDataSize      Write size in byte
 * @param[in]     inData          Data to write
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_Write(esSPI_Handle inSPI, size_t *ioDataSize,
                         const void *inData);

/**
 * \b esSPI_Read reads data from the spi slave device and copies received data
 * into outData
 *
 * @param[in]     inSPI           Handle of the spi bus
 * @param[inout]  ioDataSize      Read size in byte (Need to set the size of
 * outData)
 * @param[out]    outData         Buffer for received data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_Read(esSPI_Handle inSPI, size_t *ioDataSize, void *outData);

/**
 * \b esSPI_AsyncRead reads data from the spi slave device and copies received
 * data into outData asynchronously (put the read request into a que)
 *
 * @param[in]     inSPI               Handle of the spi bus
 * @param[in]     inBufPtr            Pointer to buffer to store recived data
 * @param[in]     inBufSize           Buffer size in byte
 * @param[in]     inCallbackUserData  User data which is passed to the callback
 * function
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_AsyncRead(esSPI_Handle inSPI, void *inBufPtr,
                             size_t inBufSize, void *inCallbackUserData);

/**
 * \b esSPI_AsyncWait waits completion of asynchronous read operation initiated
 * by esSPI_AsyncRead()
 *
 * @param[in]     inSPI               Handle of the spi bus
 * @param[out]    outDataSize         Received data size (if NULL is set to
 * this, all on-going transaction will be canceled)
 * @param[in]     inTimeout           Wait timeout (ms)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esSPI_AsyncWait(esSPI_Handle inSPI, size_t *outDataSize,
                             int32 inTimeout);

#ifdef __cplusplus
}
#endif
#endif  // E_SDK_SPI_H_
