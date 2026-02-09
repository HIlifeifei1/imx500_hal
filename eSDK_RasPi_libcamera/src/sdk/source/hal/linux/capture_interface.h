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

#ifndef HAL_CAPTURE_INTERFACE_H_
#define HAL_CAPTURE_INTERFACE_H_

// Includes --------------------------------------------------------------------
#include <stdio.h>

// Namespace -------------------------------------------------------------------
namespace hal {
// ===========================================================================
// Capture interface class
// ===========================================================================
class CaptureInterface {
 public:
  virtual ~CaptureInterface(){};

  virtual bool open(const char *inDeviceName)            = 0;
  virtual bool close()                                   = 0;
  virtual bool init(unsigned int inWidth, unsigned int inHeight,
                    unsigned int inPixelFormat)          = 0;
  virtual bool dispose()                                 = 0;
  virtual bool startCapture()                            = 0;
  virtual bool stopCapture()                             = 0;
  virtual bool captureFrame(void *inImageBuf, size_t *ioImageSize,
                            unsigned int *outFrameCount,
                            time_t inTimeoutSec)         = 0;
  virtual bool captureData(void *inImageBuf, size_t *ioImageSize,
                           unsigned int *outFrameCount,
                           time_t inTimeoutSec)          = 0;
  virtual bool captureFrameWithData(void *inImageBuf, size_t *ioImageSize,
                                    unsigned int *outFrameCount,
                                    void *inDataBuf, size_t *ioDataSize,
                                    unsigned int *outDataCount,
                                    time_t inTimeoutSec) = 0;
};
};  // namespace hal

#endif  // #ifdef HAL_CAPTURE_INTERFACE_H_
