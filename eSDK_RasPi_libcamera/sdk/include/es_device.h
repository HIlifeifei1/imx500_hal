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
  \file     es_device.h
  \version  1.0.0
  \brief    Device control related functions (Device Control Interface: general)
*/

#ifndef E_SDK_DEVICE_H_
#define E_SDK_DEVICE_H_
#ifdef __cplusplus
extern "C" {
#endif

// Includes --------------------------------------------------------------------
#include "es_types.h"

// Typdefs ---------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  esDeviceHandle
// -----------------------------------------------------------------------------
/**
 * Handle for the device
 */
typedef const void *esDeviceHandle;

// Enums -----------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  ES_CAP_PARAM
// -----------------------------------------------------------------------------
/**
 * This enum represents the Type of device
 */
typedef enum {
  ES_DEVICE_TYPE_UNKNOWN            = 0,    /*!<  */
  ES_DEVICE_TYPE_IMAGE_SENSOR       = 0x10, /*!<  */
  ES_DEVICE_TYPE_EEPROM             = 0x20, /*!<  */
  ES_DEVICE_TYPE_SPI_FLASH          = 0x30, /*!<  */
  ES_DEVICE_TYPE_TEMPERATURE_SENSOR = 0x40  /*!<  */
} ES_DEVICE_TYPE;

// Functions -------------------------------------------------------------------
/**
 * \b esDeviceOpen opens and initializes a device from the specified
 * module handle.
 * The opened device must be closed (\b esDeviceClose) when no longer needed.
 *
 * @param[out]    outDevice       Opend, reday-to-use handle for the device
 * @param[in]     inModule        Handle for the module
 * @param[in]     inIndex         Index of the device device
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esDeviceOpen(esDeviceHandle *outDevice, esModuleHandle inModule,
                          int inIndex);

/**
 * \b esDeviceClose closes and cleans up a device opened by
 * \b esDeviceOpen.
 * The opened device must be closed by this function when no longer needed.
 *
 * @param[in]     inDevice        Handle of the device for closing
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esDeviceClose(esDeviceHandle inDevice);

/**
 * \b esDeviceGetNum retrieves the number of the device associated
 * with the specified module handle
 *
 * @param[in]     inModule        Handle of the module
 * @param[out]    outNum          Number of the device
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esDeviceGetNum(esModuleHandle inModule, int *outNum);

/**
 * \b esDeviceGetID retrieves the ID of the device associated
 * with the specified module handle
 *
 * @param[in]     inModule        Handle of the module
 * @param[in]     inIndex         Index of the device
 * @param[out]    outID           ID of the device
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esDeviceGetID(esModuleHandle inModule, int inIndex, uint32 *outID);

/**
 * \b esDeviceGetType retrieves the type of the device associated
 * with the specified module handle
 *
 * @param[in]     inModule        Handle of the module
 * @param[in]     inIndex         Index of the device
 * @param[out]    outType         Type of the device
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esDeviceGetType(esModuleHandle inModule, int inIndex,
                             ES_DEVICE_TYPE *outType);

/**
 * \b esDeviceGetName copies the name of the device specified by an index into
 * the buffer.
 *
 * @param[in]     inModule        Handle of the module
 * @param[in]     inIndex         Index of the capture device
 * @param[inout]  ioBufSize       Size of the buffer (The function sets the
 * length of the name copied into the buffer)
 * @param[out]    outBuf          Buffer for storing the name of the device
 * (Null terminated char string)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esDeviceGetName(esModuleHandle inModule, int inIndex,
                             size_t *ioBufSize, char *outBuf);

/**
 * \b esDeviceGetPowerState retrieves the power status of the device specified
 * by the device handle. Depending of the device type, this function might no be
 * supported. In such case, the function returns ES_NOT_SUPPORTED
 *
 * @param[in]   inDevice        Handle of the device
 * @param[out]  outState        Power status of the device
 * @return      Result code for the function. Returns ES_SUCCESS (0) on success
 */
ES_API_ERROR esDeviceGetPowerState(esDeviceHandle inDevice,
                                   ES_POWER_STATE *outState);

/**
 * \b esDeviceSetPowerState sets the power status of the device specified by the
 * device handle. Depending of the device type, this function might no be
 * supported. In such case, the function returns ES_NOT_SUPPORTED
 *
 * @param[in]   inDevice        Handle of the device
 * @param[in]   inState         Power status of the device
 * @return      Result code for the function. Returns ES_SUCCESS (0) on success
 */
ES_API_ERROR esDeviceSetPowerState(esDeviceHandle inDevice,
                                   ES_POWER_STATE inState);

/**
 * \b esDeviceReset resets the device specified by the device handle.
 * Depending of the device type, this function might no be supported.
 * In such case, the function returns ES_NOT_SUPPORTED
 *
 * @param[in]   inDevice        Handle of the device
 * @return      Result code for the function. Returns ES_SUCCESS (0) on success
 */
ES_API_ERROR esDeviceReset(esDeviceHandle inDevice);

#ifdef __cplusplus
}
#endif
#endif  // E_SDK_DEVICE_H_
