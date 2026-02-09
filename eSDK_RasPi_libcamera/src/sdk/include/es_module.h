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
  \file     es_module.h
  \version  1.0.0
  \brief    Camera Module related functions (Camera Module Interface)
*/

#ifndef E_SDK_MODULE_H_
#define E_SDK_MODULE_H_
#ifdef __cplusplus
extern "C" {
#endif

// Includes --------------------------------------------------------------------
#include "es_types.h"

// Enums -----------------------------------------------------------------------
/**
 * This enum represents the type of modules associated with the module handle
 */
typedef enum {
  ES_MODULE_TYPE_UNKNOWN      = 0,      /*!< When the module type is unknown */
  ES_MODULE_TYPE_IMX500_SONY  = 0x1000, /*!< The module made by Sony */
  ES_MODULE_TYPE_IMX500_LUCID = 0x2000  /*!< The module made by Lucid */
} ES_MODULE_TYPE;

/**
 * This enum represents the type of input pins associated with the module handle
 */
typedef enum {
  ES_MODULE_INPUT_UNKNOWN = 0,     /*!< When the input pin type is unknown */
  ES_MODULE_INPUT_RST     = 0x100, /*!< the input pin for RST */
  ES_MODULE_INPUT_SW1     = 0x200, /*!< the input pin for SW1 */
  ES_MODULE_INPUT_SW2,             /*!< the input pin for SW2 */
  ES_MODULE_INPUT_BOARDID = 0x300, /*!< the input pin for BOARD IO */
  ES_MODULE_INPUT_TRIGGER = 0x400, /*!< the input pin for TRIGGER */
  ES_MODULE_INPUT_EXP_INT = 0x500, /*!< the input pin for EXP_INT */
} ES_MODULE_INPUT_PIN;

/**
 * This enum represents the type of input pin interrupt
 */
typedef enum {
  ES_MODULE_INPUT_INT_UNKNOWN = 0, /*!< When the input pin type is unknown */
  ES_MODULE_INPUT_INT_RISING,      /*!< rising edge trigger */
  ES_MODULE_INPUT_INT_FALLING,     /*!< falling edge trigger */
  ES_MODULE_INPUT_INT_ANY,         /*!< any edge trigger */
  ES_MODULE_INPUT_INT_LOW_LEVEL,   /*!< low level trigger */
  ES_MODULE_INPUT_INT_HIGH_LEVEL,  /*!< high level trigger */
} ES_MODULE_INPUT_INT_TYPE;

// Functions -------------------------------------------------------------------
/**
 * \b esModuleOpen opens and initializes a module specified by an index.
 * The opened module must be closed (\b esModuleClose) when no longer needed.
 *
 * @param[out]    outModule       Opened, redan-to-use handle for the module
 * @param[in]     inModuleIndex   Index of the module
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esModuleOpen(esModuleHandle *outModule, int inModuleIndex);

/**
 * \b esModuleClose closes and cleans up a module opened by \b esModuleOpen.
 * The opened module must be closed by this function when no longer needed.
 *
 * @param[in]     inModule        Handle of the module for closing
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esModuleClose(esModuleHandle inModule);

/**
 * \b esModuleGetNum retrieves the number of the modules connected to the
 * system.
 *
 * @param[out]    outNum          Number of the connected modules
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esModuleGetNum(int *outNum);

/**
 * \b esModuleGetType retrieves the type of the module specified by an index.
 *
 * @param[in]     inModuleIndex   Index of the module
 * @param[out]    outType         Type of the connected modules
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esModuleGetType(int inModuleIndex, ES_MODULE_TYPE *outType);

/**
 * \b esModuleGetName copies the name of the module specified by an index into
 * the buffer.
 *
 * @param[in]     inModuleIndex   Index of the module
 * @param[inout]  ioBufSize       Size of the buffer (The function sets the
 * length of the name copied into the buffer)
 * @param[out]    outBuf          Buffer for storing the name of the module
 * (Null terminated char string)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esModuleGetName(int inModuleIndex, size_t *ioBufSize,
                             char *outBuf);

/**
 * \b esModuleGetPowerState retrieves the power status of the module specified
 * by the module handle. Depending of the module type, this function might no be
 * supported. In such case, the function returns ES_NOT_SUPPORTED
 *
 * @param[in]   inModule        Handle of the module
 * @param[out]  outState        Power status of the module
 * @return      Result code for the function. Returns ES_SUCCESS (0) on success
 */
ES_API_ERROR esModuleGetPowerState(esModuleHandle inModule,
                                   ES_POWER_STATE *outState);

/**
 * \b esModuleSetPowerState sets the power status of the module specified by the
 * module handle. Depending of the module type, this function might no be
 * supported. In such case, the function returns ES_NOT_SUPPORTED
 *
 * @param[in]   inModule        Handle of the module
 * @param[in]   inState         Power status of the module
 * @return      Result code for the function. Returns ES_SUCCESS (0) on success
 */
ES_API_ERROR esModuleSetPowerState(esModuleHandle inModule,
                                   ES_POWER_STATE inState);

/**
 * \b esModuleReset resets the module specified by the module handle.
 * Depending of the module type, this function might no be supported.
 * In such case, the function returns ES_NOT_SUPPORTED
 *
 * @param[in]   inModule        Handle of the module
 * @return      Result code for the function. Returns ES_SUCCESS (0) on success
 */
ES_API_ERROR esModuleReset(esModuleHandle inModule);

/**
 * \b esModuleGetLEDs retrieves the LED status of the module specified by the
 * module handle.
 *
 * @param[in]   inModule        Handle of the module
 * @param[out]  outLEDs         LED status of the module
 * @return      Result code for the function. Returns ES_SUCCESS (0) on success
 */
ES_API_ERROR esModuleGetLEDs(esModuleHandle inModule, uint32 *outLEDs);

/**
 * \b esModuleSetLEDs sets the LED status of the module specified by the module
 * handle.
 *
 * @param[in]   inModule        Handle of the module
 * @param[in]   inLEDs          LED status of the module
 * @return      Result code for the function. Returns ES_SUCCESS (0) on success
 */
ES_API_ERROR esModuleSetLEDs(esModuleHandle inModule, uint32 inLEDs);

/**
 * \b esModuleWriteEEPROM writes data into the EEPROM specified by
 * the EEPROM device index.
 *
 * @param[in]   inModule        Handle of the module
 * @param[in]   inDeviceIndex   EEPROM device index
 * @param[in]   inData          Pointer to data for writing into the EEPROM
 * @param[in]   inOffset        Write address offset on the EEPROM
 * @param[in]   inByteCount     Size of data in byte
 * @return      Result code for the function. Returns ES_SUCCESS (0) on success
 */
ES_API_ERROR esModuleWriteEEPROM(esModuleHandle inModule, uint32 inDeviceIndex,
                                 const uint8 *inData, size_t inOffset,
                                 size_t inByteCount);

/**
 * \b esModuleReadEEPROM reads data from the EEPROM specified by
 * the EEPROM device index.
 *
 * @param[in]   inModule        Handle of the module
 * @param[in]   inDeviceIndex   EEPROM device index
 * @param[out]  outData         Buffer pointer to store data from the EEPROM
 * @param[in]   inOffset        Read address offset on the EEPROM
 * @param[in]   inByteCount     Size of the reading out and the buffer in byte
 */
ES_API_ERROR esModuleReadEEPROM(esModuleHandle inModule, uint32 inDeviceIndex,
                                uint8 *outData, size_t inOffset,
                                size_t inByteCount);

// RST related functions
/**
 * \b esModule_RST_SetNotificationFunction sets RST notification callback
 * function
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFunc          RST　Notification callback function. The
 * function will be called with inUserData and released_event parameters, when
 * the reset button pressed or released. If the specified callback function
 * returns non-zero value, the library will not do further checking of the RST
 * line. By specifying NULL to this argument, ongoing RST checking can be
 * canceled.
 * @param[in]     inUserData      User data pointer which will be passed to the
 * notification function
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esModule_RST_SetNotificationFunction(esModuleHandle inModule,
                                                  int (*inFunc)(void *, bool),
                                                  void *inUserData);

// Input pin related functions
/**
 * \b esModuleGetInputPinStatus retrieves input pin notification callbacks
 * function
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inInputPin      Specify the input pin type to set the callback
 * function
 * @param[out]    outStatus       Input pin　status
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esModuleGetInputPinStatus(esModuleHandle inModule,
                                       ES_MODULE_INPUT_PIN inInputPin,
                                       bool *outStatus);

/**
 * \b esModuleSetInputNotificationFunction sets input pin notification callbacks
 * function
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inInputPin      Specify the input pin type to set the callback
 * function
 * @param[in]     inIntType       Specify the interrupt triger type for the pin
 * @param[in]     inFunc          Input pin　Notification callback function. The
 * function will be called with inUserData and released_event parameters, when
 * the reset button pressed or released. If the specified callback function
 * returns non-zero value, the library will not do further checking of the RST
 * line. By specifying NULL to this argument, ongoing RST checking can be
 * canceled.
 * @param[in]     inUserData      User data pointer which will be passed to the
 * notification function
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esModuleSetInputNotificationFunction(
    esModuleHandle inModule, ES_MODULE_INPUT_PIN inInputPin,
    ES_MODULE_INPUT_INT_TYPE inIntType, int (*inFunc)(void *, bool),
    void *inUserData);

#ifdef __cplusplus
}
#endif
#endif  // E_SDK_MODULE_H_
