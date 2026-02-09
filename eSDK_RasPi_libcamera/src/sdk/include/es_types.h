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
  \file     es_types.h
  \version  1.0.0
  \brief    e-SDK header files - type definitions
*/

#ifndef E_SDK_TYPES_H_
#define E_SDK_TYPES_H_

#include <stddef.h>
#ifndef bool
#include <stdbool.h>
#endif
#ifndef int8_t
#include <stdint.h>
#endif

// Types -----------------------------------------------------------------------
#ifndef int8
typedef int8_t int8;
#endif
#ifndef uint8
typedef uint8_t uint8;
#endif
#ifndef int16
typedef short int16;
#endif
#ifndef uint16
typedef unsigned short uint16;
#endif
#ifndef int32
typedef int int32;
#endif
#ifndef uint32
typedef unsigned int uint32;
#endif
#ifndef int64
#ifdef _WIN32
typedef __int64 int64;
#else
typedef long long int64;
#endif
#endif
#ifndef uint64
#ifdef _WIN32
typedef unsigned __int64 uint64;
#else
typedef unsigned long long uint64;
#endif
#endif
typedef const void *esModuleHandle;
//
typedef struct {
  size_t size;
  void *ptr;
} esParamData;
typedef struct {
  uint32 x;
  uint32 y;
} esParamPos;
typedef struct {
  uint32 x;
  uint32 y;
  uint32 w;
  uint32 h;
} esParamROI;
typedef struct {
  int type;
  union {
    bool u_bool;
    int8 u_int8;
    uint8 u_uint8;
    int16 u_int16;
    uint16 u_uint16;
    int32 u_int32;
    uint32 u_uint32;
    int64 u_int64;
    uint64 u_uint64;
    float u_float;
    double u_double;
    esParamPos u_pos;
    esParamROI u_roi;
    esParamData u_data;
  };
} esParam;

// Enums -----------------------------------------------------------------------
typedef enum {
  ES_SUCCESS = 0,
  ES_OS_ERROR,
  ES_DEVICE_ERROR,
  ES_NOT_SUPPORTED,
  ES_NO_MEMORY_ERROR,
  ES_INVALID_PARAM_ERROR,
  ES_INVALID_CALL_ERROR,
  ES_INTERNAL_ERROR,
  ES_TIMEOUT_ERROR,
  ES_SDK_NOT_INITIALIZED_ERROR,
  ES_API_RESULT = 0x8000,
  ES_RESULT_HANDLE_ALREADY_OPENED,
  ES_RESULT_BUFFER_OVERRUN,
  ES_RESULT_CAPTURE_FRAME_DATA_INCONSISTENCY,
  ES_RESULT_HAL_I2C_INTERFACE_INVALID
} ES_API_ERROR;

typedef enum {
  ES_PARAM_TYPE_UNKNOWN = 0,
  ES_PARAM_TYPE_BOOL,
  ES_PARAM_TYPE_INT8,
  ES_PARAM_TYPE_UINT8,
  ES_PARAM_TYPE_INT16,
  ES_PARAM_TYPE_UINT16,
  ES_PARAM_TYPE_INT32,
  ES_PARAM_TYPE_UINT32,
  ES_PARAM_TYPE_INT64,
  ES_PARAM_TYPE_UINT64,
  ES_PARAM_TYPE_FLOAT,
  ES_PARAM_TYPE_DOUBLE,
  ES_PARAM_TYPE_POS = 0x1000,
  ES_PARAM_TYPE_ROI,
  ES_PARAM_TYPE_DATA = 0x2000,
} ES_PARAM_TYPE;

/**
 * This enum represents the power status of modules or devices
 */
typedef enum {
  ES_POWER_UNKNOWN = 0, /*!< When the power state is unknown */
  ES_POWER_OFF,         /*!< Power is off */
  ES_POWER_ON,          /*!< Power is on */
  ES_SLEEP_MODE,        /*!< Sleep mode */
} ES_POWER_STATE;

// Macros ----------------------------------------------------------------------
#ifndef UNUSED
#define UNUSED(x) (void)(x)
#endif
#define ES_API
// #define ES_API_ERROR (ES_API_ERROR)

#endif  // E_SDK_TYPES_H_
