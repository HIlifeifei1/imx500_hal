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

#ifndef HAL_LOG_H_
#define HAL_LOG_H_

// Includes --------------------------------------------------------------------
#include <stdarg.h>
#include <stdio.h>

// Macros ----------------------------------------------------------------------
#define HAL_LOG_AT_STRINGIFY(x) #x
#define HAL_LOG_AT_TOSTRING(x)  HAL_LOG_AT_STRINGIFY(x)
#define HAL_LOG_AT \
  HAL_LOG_AT_TOSTRING(__FILE__) ":" HAL_LOG_AT_TOSTRING(__LINE__)
#define HAL_LOG_LOCATION_MACRO "(" HAL_LOG_AT ")"
#define HAL_FUNC_NAME_MACRO    __PRETTY_FUNCTION__
//
#ifndef HAL_LOG_ERROR_DISABLE
#define HAL_LOG_ERROR(message, ...)                                    \
  {                                                                    \
    hal::Log::reportError(HAL_LOG_LOCATION_MACRO, HAL_FUNC_NAME_MACRO, \
                          message, ##__VA_ARGS__);                     \
  }
#else
#define HAL_LOG_ERROR(message, ...)
#endif
#ifndef HAL_LOG_WARNING_DISABLE
#define HAL_LOG_WARNING(message, ...)                                     \
  {                                                                       \
    hal::Log::reportMessage("[WARNING]", HAL_LOG_LOCATION_MACRO,          \
                            HAL_FUNC_NAME_MACRO, message, ##__VA_ARGS__); \
  }
#else
#define HAL_LOG_WARNING(message, ...)
#endif
#ifndef HAL_LOG_INFO_DISABLE
#define HAL_LOG_INFO(message, ...)                                        \
  {                                                                       \
    hal::Log::reportMessage("[ INFO  ]", HAL_LOG_LOCATION_MACRO,          \
                            HAL_FUNC_NAME_MACRO, message, ##__VA_ARGS__); \
  }
#else
#define HAL_LOG_INFO(message, ...)
#endif
#ifndef HAL_LOG_DEBUG_DISABLE
#define HAL_LOG_DEBUG(message, ...)                                       \
  {                                                                       \
    hal::Log::reportMessage("[DEBUG ]", HAL_LOG_LOCATION_MACRO,           \
                            HAL_FUNC_NAME_MACRO, message, ##__VA_ARGS__); \
  }
#define HAL_LOG_DEBUG_TRACE()                                    \
  {                                                              \
    hal::Log::reportMessage("[DTRACE ]", HAL_LOG_LOCATION_MACRO, \
                            HAL_FUNC_NAME_MACRO, NULL);          \
  }
#else
#define HAL_LOG_DEBUG(message, ...)
#define HAL_LOG_DEBUG_TRACE()
#endif
#ifndef HAL_LOG_DUMP_DISABLE
#define HAL_LOG_DUMP(data, size, message, ...)                            \
  {                                                                       \
    hal::Log::reportMessage("[ DUMP  ]", HAL_LOG_LOCATION_MACRO,          \
                            HAL_FUNC_NAME_MACRO, message, ##__VA_ARGS__); \
    hal::Log::dumpBuffer(data, size);                                     \
  }
#else
#define HAL_LOG_DUMP(message, ...)
#endif
//
#ifdef HAL_LOG_TRACE_ENABLE
#define HAL_LOG_TRACE()                                          \
  {                                                              \
    hal::Log::reportMessage("[ TRACE ]", HAL_LOG_LOCATION_MACRO, \
                            HAL_FUNC_NAME_MACRO, NULL);          \
  }
#else
#define HAL_LOG_TRACE()
#endif

// Namespace -------------------------------------------------------------------
namespace hal {
// ---------------------------------------------------------------------------
// Capture interface class
// ---------------------------------------------------------------------------
class Log {
 public:
  // Static Functions --------------------------------------------------------
  // -------------------------------------------------------------------------
  // reportMessage
  // -------------------------------------------------------------------------
  static void reportMessage(const char *inPrefix, const char *inLocation,
                            const char *inFunction, const char *inMessage,
                            ...) {
    printf("%s ", inPrefix);
    if (inMessage != NULL)
      if (inMessage[0] != 0) {
        va_list ap;
        va_start(ap, inMessage);
        { vprintf(inMessage, ap); }
        va_end(ap);
        printf(" @");
      }
    printf("%s %s\n", inFunction, inLocation);
  }
  // -------------------------------------------------------------------------
  // reportError
  // -------------------------------------------------------------------------
  static void reportError(const char *inLocation, const char *inFunction,
                          const char *inMessage, ...) {
    fprintf(stderr, "[ ERROR ] ");
    if (inMessage != NULL)
      if (inMessage[0] != 0) {
        va_list ap;
        va_start(ap, inMessage);
        { vfprintf(stderr, inMessage, ap); }
        va_end(ap);
        fprintf(stderr, " @");
      }
    fprintf(stderr, "%s %s\n", inFunction, inLocation);
  }
  // -------------------------------------------------------------------------
  // dumpBuffer
  // -------------------------------------------------------------------------
  static void dumpBuffer(const void *inBuffer, size_t inSize) {
    if (inSize == 0) return;
    if (inSize > 0xFFFF) inSize = 0xFFFF;
    // TODO : save as dump file in case of large buffer
    const unsigned char *buf = (const unsigned char *)inBuffer;
    int index                = 0;
    int loop                 = (inSize - 1) / 16 + 1;
    for (int i = 0; i < loop; i++) {
      size_t len = inSize - i * 16;
      if (len > 16) len = 16;
      printf("%04X  ", index);
      for (int j = 0; j < len; j++) printf("%02X ", buf[index + j]);
      for (int j = len; j < 16; j++) printf("   ");

      printf(" |");
      for (int j = 0; j < len; j++, index++)
        if (buf[index] >= 0x20 && buf[index] <= 0x7E)
          printf("%c", buf[index]);
        else
          printf(".");
      for (int j = len; j < 16; j++) printf(" ");
      printf("|\n");
    }
  }
};
};  // namespace hal

#endif  // #ifdef HAL_LOG_H_
