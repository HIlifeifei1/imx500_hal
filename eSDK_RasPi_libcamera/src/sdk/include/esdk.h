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
  \file     esdk.h
  \version  1.0.0
  \brief    eSDK initialize/dispose functions (SDK common functions)
*/

#ifndef E_SDK_H_
#define E_SDK_H_
#ifdef __cplusplus
extern "C" {
#endif

// Includes --------------------------------------------------------------------
#include "es_types.h"

// Enums -----------------------------------------------------------------------
/**
 * This enum represents the type of platform
 */
typedef enum {
  ES_PLATFORM_TYPE_UNKNOWN = 0, /*!< Unknown platform type*/

  // RasPi
  ES_RASPI_SONY_POC     = 0x1001, /*!< RasPi with Sony PoC module */
  ES_RASPI_LUCID_DETECT = 0x1100, /*!< This option lets the SDK to decide which
                                     module is connected */
  ES_RASPI_LUCID_TYPE2A,          /*!< RasPi with Lucid Type2A module */
  ES_RASPI_LUCID_TYPE2A_GPIO,     /*!< RasPi with Lucid Type2A module and GPIO
                                     option board */
  ES_RASPI_LUCID_CM4,             /*!< Lucid's RasPi CM4 camera*/

  // ESP32
  ES_ESP32_LUCID_TYPE3_PRE_TS = 0x2101, /*!< ESP32 pre-TS */
  ES_ESP32_LUCID_TYPE3_TS,              /*!< ESP32 TS */
  ES_ESP32_LUCID_TYPE3_TS_WIFI,         /*!< ESP32 TS (WIFI variant) */
  ES_ESP32_LUCID_TYPE3_ES,              /*!< ESP32 ES */
  ES_ESP32_LUCID_TYPE3_ES_WIFI,         /*!< ESP32 ES (WIFI variant) */

  // Standalone camera
  ES_CAM_LUCID_TRITON = 0x3101, /*!< Lucid Triton (Phoenix) */

} ES_PLATFORM_TYPE;

// Typedefs --------------------------------------------------------------------
/**
 * This structure holds necessary parameters for initializing the SDK
 */
typedef struct {
  size_t spi_tx_buffer_size; /*!< Size of the SPI internal TX buffer */
  size_t spi_rx_buffer_size; /*!< Size of the SPI internal RX buffer */
} es_InitParameter;

// Functions -------------------------------------------------------------------
/**
 * \b esInit initializes the SDK and reserves necessary resources.
 *
 * @param[in]     inType          Specify the type of the platform
 * @param[in]     inInitParameter SDK initialization parameter (can be NULL =
 * use the default)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esInit(ES_PLATFORM_TYPE inType,
                    const es_InitParameter *inInitParameter);

/**
 * \b esGetPlatformType retrieves the platform type that was specified or
 *  detected by the call of esInit().
 *
 * @param[out]    outType         the type of the platform
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esGetPlatformType(ES_PLATFORM_TYPE *outType);

/**
 * \b esDispose discards reserved resources by the SDK
 *
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esDispose(void);

/**
 * \b esGetErrorStr retrieves an error code string for a specified error
 *
 * @return        Error code string
 */
const char *esGetErrorStr(ES_API_ERROR inError);

/**
 * \b esGetPlatformTypeStr retrieves an ES_PLATFORM_TYPE string
 *
 * @return        ES_PLATFORM_TYPE string
 */
const char *esGetPlatformTypeStr(ES_PLATFORM_TYPE inType);

/**
 * \b esGetPlatformTypeFromStr retrieves an ES_PLATFORM_TYPE from string
 *
 * @return        ES_PLATFORM_TYPE
 */
ES_PLATFORM_TYPE esGetPlatformTypeFromStr(const char *inStr);

#ifdef __cplusplus
}
#endif
#endif  // E_SDK_MODULE_H_
