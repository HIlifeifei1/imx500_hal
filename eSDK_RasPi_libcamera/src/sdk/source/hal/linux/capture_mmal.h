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

#ifndef MMAL_CAPTURE_H_
#define MMAL_CAPTURE_H_

// Includes --------------------------------------------------------------------
#include <bcm_host.h>
#include <fcntl.h>
#include <interface/mmal/mmal.h>
#include <interface/mmal/mmal_buffer.h>
#include <interface/mmal/mmal_logging.h>
#include <interface/mmal/util/mmal_connection.h>
#include <interface/mmal/util/mmal_default_components.h>
#include <interface/mmal/util/mmal_util.h>
#include <interface/mmal/util/mmal_util_params.h>
#include <interface/vcos/vcos.h>
#include <interface/vcsm/user-vcsm.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include <string>
#include <vector>

#include "capture_interface.h"
#include "log.h"

// Macros ----------------------------------------------------------------------
#ifdef MMAL_CAPTURE_LOG_TRACE_ENABLE
#define MMAL_CAPTURE_LOG_TRACE() HAL_LOG_TRACE()
#else
#define MMAL_CAPTURE_LOG_TRACE()
#endif

// #define DEBUG_OUTPUT_8BIT

// Namespace -------------------------------------------------------------------
namespace hal::mmal {
// ===========================================================================
// ---------------------------------------------------------------------------
// Capture class
// ---------------------------------------------------------------------------
class Capture : public virtual hal::CaptureInterface {
 public:
  // Constructors and Destructor ---------------------------------------------
  // -------------------------------------------------------------------------
  // Capture
  // -------------------------------------------------------------------------
  Capture() {
    static bool sIsBcmInitialized = false;
    if (sIsBcmInitialized == false) {
      // It looks that we can call bcm_host_init multiple times
      // https://www.raspberrypi.org/forums/viewtopic.php?t=132591
      // but just in case...
      bcm_host_init();
      sIsBcmInitialized = true;
    }

    mRawCam = NULL;
    mOutput = NULL;
    mPool   = NULL;

    mImageBuf = NULL;
    mDataBuf  = NULL;
  }
  // -------------------------------------------------------------------------
  // ~Capture
  // -------------------------------------------------------------------------
  virtual ~Capture() {}
  // Member functions --------------------------------------------------------
  // -------------------------------------------------------------------------
  // open
  // -------------------------------------------------------------------------
  virtual bool open(const char *inDeviceName) {
    MMAL_STATUS_T status;

    if (mRawCam != NULL) {
      HAL_LOG_ERROR("mRawCam != NULL");
      return false;
    }

    mImageMutex = PTHREAD_MUTEX_INITIALIZER;
    mDataMutex  = PTHREAD_MUTEX_INITIALIZER;

    if (sem_init(&mImageSem, 0, 0) != 0) {
      HAL_LOG_ERROR("sem_init() returned error : %s", strerror(errno));
      return false;
    }
    if (::sem_init(&mDataSem, 0, 0) != 0) {
      HAL_LOG_ERROR("sem_init() returned error : %s", strerror(errno));
      return false;
    }
    if (::sem_init(&mImageWithDataSem, 0, 0) != 0) {
      HAL_LOG_ERROR("sem_init() returned error : %s", strerror(errno));
      return false;
    }

    // Initialize related member variables just in case
    mOutput = NULL;
    mPool   = NULL;

    // Open rawcam
    status = mmal_component_create("vc.ril.rawcam", &mRawCam);
    if (status != MMAL_SUCCESS) {
      HAL_LOG_ERROR("Failed : mmal_component_create() %d", (int)status);
      return false;
    }
    mOutput = mRawCam->output[0];
    if (mOutput == NULL)  // Sanity check
    {
      HAL_LOG_ERROR("mOutput == NULL");
      mmal_component_destroy(mRawCam);
      mRawCam = NULL;
      return false;
    }

    status = mmal_port_parameter_set_boolean(mOutput, MMAL_PARAMETER_ZERO_COPY,
                                             MMAL_TRUE);
    if (status != MMAL_SUCCESS) {
      HAL_LOG_ERROR("Failed : mmal_port_parameter_set_boolean() %d",
                    (int)status);
      mmal_component_destroy(mRawCam);
      mOutput = NULL;
      mRawCam = NULL;
      return false;
    }

    // Initialize MIPI input
    MMAL_PARAMETER_CAMERA_RX_CONFIG_T rxConfig;
    rxConfig.hdr.id   = MMAL_PARAMETER_CAMERA_RX_CONFIG;
    rxConfig.hdr.size = sizeof(rxConfig);
    status            = mmal_port_parameter_get(mOutput, &rxConfig.hdr);
    if (status != MMAL_SUCCESS) {
      HAL_LOG_ERROR("Failed : mmal_port_parameter_get() %d", (int)status);
      mmal_component_destroy(mRawCam);
      mOutput = NULL;
      mRawCam = NULL;
      return false;
    }

    rxConfig.unpack     = MMAL_CAMERA_RX_CONFIG_UNPACK_NONE;
    rxConfig.pack       = MMAL_CAMERA_RX_CONFIG_PACK_NONE;
    rxConfig.data_lanes = 2;
    rxConfig.image_id   = 0x2B;
    status              = mmal_port_parameter_set(mOutput, &rxConfig.hdr);
    if (status != MMAL_SUCCESS) {
      HAL_LOG_ERROR("Failed : mmal_port_parameter_set() %d", (int)status);
      mmal_component_destroy(mRawCam);
      mOutput = NULL;
      mRawCam = NULL;
      return false;
    }

    // Set the number of the camera
    status =
        mmal_port_parameter_set_int32(mOutput, MMAL_PARAMETER_CAMERA_NUM, 1);
    if (status != MMAL_SUCCESS) {
      HAL_LOG_ERROR("Failed : mmal_port_parameter_set_int32() %d", (int)status);
      mmal_component_destroy(mRawCam);
      mOutput = NULL;
      mRawCam = NULL;
      return false;
    }

    // Enable component
    status = mmal_component_enable(mRawCam);
    if (status != MMAL_SUCCESS) {
      HAL_LOG_ERROR("Failed : mmal_component_enable() %d", (int)status);
      mmal_component_destroy(mRawCam);
      mOutput = NULL;
      mRawCam = NULL;
      return false;
    }

    // Initialize (Since we need to go through init())
    mOutput->buffer_size = 0;

    return true;
  }
  // -------------------------------------------------------------------------
  // close
  // -------------------------------------------------------------------------
  virtual bool close() {
    MMAL_STATUS_T status;

    if (mRawCam == NULL) {
      // HAL_LOG_ERROR("mRawCam == NULL");
      return false;
    }

    sem_destroy(&mImageSem);
    sem_destroy(&mDataSem);
    sem_destroy(&mImageWithDataSem);

    pthread_mutex_destroy(&mImageMutex);
    pthread_mutex_destroy(&mDataMutex);

    if (mPool != NULL) stopCapture();

    status = mmal_component_disable(mRawCam);
    if (status != MMAL_SUCCESS)
      HAL_LOG_ERROR("Failed : mmal_component_disable() %d", (int)status);
    status = mmal_component_destroy(mRawCam);
    if (status != MMAL_SUCCESS)
      HAL_LOG_ERROR("Failed : mmal_component_destroy() %d", (int)status);

    mOutput = NULL;
    mRawCam = NULL;
    return true;
  }
  // -------------------------------------------------------------------------
  // init
  // -------------------------------------------------------------------------
  virtual bool init(unsigned int inWidth, unsigned int inHeight,
                    unsigned int inPixelFormat) {
    MMAL_STATUS_T status;
    // Set the image size
    mOutput->format->es->video.crop.width  = inWidth;
    mOutput->format->es->video.crop.height = inHeight;
    mOutput->format->es->video.width       = VCOS_ALIGN_UP(inWidth, 16);
    mOutput->format->es->video.height      = VCOS_ALIGN_UP(inHeight, 16);
    mOutput->format->encoding              = MMAL_ENCODING_BAYER_SBGGR10P;
    status                                 = mmal_port_format_commit(mOutput);
    if (status != MMAL_SUCCESS) {
      HAL_LOG_ERROR("Failed : mmal_port_format_commit() %d", (int)status);
      mOutput->buffer_size = 0;
      return false;
    }
    mOutput->buffer_size = mOutput->buffer_size_recommended;
    mOutput->buffer_num  = mOutput->buffer_num_recommended;

    // TODO : Revise this
    // ->
    // Ad-hoc patch. mOutput->buffer_num_recommended is normally 6
    // But to reduce the latency, we are trying 4 setting (1, 2, 3 didn't work)
    mOutput->buffer_num = 4;
    printf("mOutput->buffer_num: %d, (%d)\n", mOutput->buffer_num,
           mOutput->buffer_num_recommended);
    // <-

    return true;
  }
  // -------------------------------------------------------------------------
  // dispose
  // -------------------------------------------------------------------------
  virtual bool dispose() { return true; }
  // -------------------------------------------------------------------------
  // startCapture
  // -------------------------------------------------------------------------
  virtual bool startCapture() {
    MMAL_STATUS_T status;

    if (mRawCam == NULL) {
      HAL_LOG_ERROR("mRawCam == NULL");
      return false;
    }

    if (mOutput->buffer_size == 0) {
      HAL_LOG_ERROR("mOutput->buffer_size == 0");
      return false;
    }

    mImageBufSize = mOutput->buffer_size;
    mImageBuf     = new unsigned char[mImageBufSize];
    if (mImageBuf == NULL) {
      HAL_LOG_ERROR("mImageBuf = new unsigned char[%d]", mImageBufSize);
      return false;
    }
    mDataBufSize = mOutput->buffer_size;
    mDataBuf     = new unsigned char[mDataBufSize];
    if (mDataBuf == NULL) {
      delete mImageBuf;
      mImageBuf == NULL;
      HAL_LOG_ERROR("mDataBuf = new unsigned char[%d]", mDataBufSize);
      return false;
    }

    mPool = mmal_port_pool_create(mOutput, mOutput->buffer_num, 0);
    if (mPool == NULL) {
      HAL_LOG_ERROR("Failed : mmal_port_pool_create()");
      return false;
    }
    for (int i = 0; i < mOutput->buffer_num; i++) {
      MMAL_BUFFER_HEADER_T *buffer = mmal_queue_get(mPool->queue);
      if (buffer == NULL) {
        HAL_LOG_ERROR("Failed : mmal_queue_get()");
        return false;
      }
      unsigned int vcsm_handle = vcsm_malloc_cache(
          mOutput->buffer_size, VCSM_CACHE_TYPE_HOST, "mmal_vc_port buffer");
      unsigned int vc_handle = vcsm_vc_hdl_from_hdl(vcsm_handle);
      uint8_t *mem           = (uint8_t *)vcsm_lock(vcsm_handle);
      if (vc_handle == 0 || mem == NULL) {
        HAL_LOG_ERROR("Failed : shared memory allocation %d, %x",
                      (int)mOutput->buffer_size, vcsm_handle);
        if (mem != 0) vcsm_unlock_hdl(vcsm_handle);
        if (vcsm_handle != 0) vcsm_free(vcsm_handle);
        mmal_port_pool_destroy(mOutput, mPool);
        mPool = NULL;
        return false;
      } else {
        buffer->data       = (uint8_t *)vc_handle;
        buffer->alloc_size = mOutput->buffer_size;
        buffer->user_data  = mem;
      }
      mmal_buffer_header_release(buffer);
    }

    mOutput->userdata = (MMAL_PORT_USERDATA_T *)this;
    mCaptureCount     = 0;
    mImageCount       = 0;
    mDataCount        = 0;
    mImageCaptured    = 0;
    status            = mmal_port_enable(mOutput, port_callback);
    if (status != MMAL_SUCCESS) {
      HAL_LOG_ERROR("Failed : mmal_port_enable() %d", (int)status);
      mmal_port_pool_destroy(mOutput, mPool);
      mPool = NULL;
      return false;
    }

    sendPortBuffers();
    return true;
  }
  // -------------------------------------------------------------------------
  // stopCapture
  // -------------------------------------------------------------------------
  virtual bool stopCapture() {
    MMAL_STATUS_T status;

    if (mPool == NULL) {
      HAL_LOG_ERROR("mPool == NULL");
      return false;
    }

    status = mmal_port_disable(mOutput);
    if (status != MMAL_SUCCESS)
      HAL_LOG_ERROR("Failed : mmal_port_disable() %d", (int)status);
    mmal_port_pool_destroy(mOutput, mPool);
    mPool = NULL;

    delete mImageBuf;
    delete mDataBuf;
    mImageBuf = NULL;
    mDataBuf  = NULL;
    return true;
  }
  // -------------------------------------------------------------------------
  // captureFrame
  // -------------------------------------------------------------------------
  virtual bool captureFrame(void *inImageBuf, size_t *ioImageSize,
                            unsigned int *outFrameCount, time_t inTimeoutSec) {
    // TODO
    //  We only implemented the get latest frame strategy now.
    //  At some point, we might need to implement the buffered FIFO strategy.
    //
    if (*ioImageSize < mImageBufSize) {
      HAL_LOG_ERROR("*ioImageSize (%d) < mImageBufSize (%d)", *ioImageSize,
                    mImageBufSize);
      return false;
    }

    struct timespec ts;
    if (clock_gettime(CLOCK_REALTIME, &ts) == -1) {
      HAL_LOG_ERROR("clock_gettime() returned error : %s", strerror(errno));
      return false;
    }
    ts.tv_sec += inTimeoutSec;
    if (sem_timedwait(&mImageSem, &ts) == -1) {
      HAL_LOG_ERROR("sem_timedwait() returned error : %s", strerror(errno));
      return false;
    }

    if (pthread_mutex_lock(&mImageMutex) != 0) {
      HAL_LOG_ERROR("pthread_mutex_lock(mImageMutex) returned error : %s",
                    strerror(errno));
      return false;
    }
    memcpy(inImageBuf, mImageBuf, mImageBufSize);
    *outFrameCount = mImageCount;

    if (pthread_mutex_unlock(&mImageMutex) != 0)
      HAL_LOG_ERROR("pthread_mutex_unlock(mImageMutex) returned error : %s",
                    strerror(errno));

    *ioImageSize = mImageBufSize;
    return true;
  }
  // -------------------------------------------------------------------------
  // captureData
  // -------------------------------------------------------------------------
  virtual bool captureData(void *inDataBuf, size_t *ioDataSize,
                           unsigned int *outFrameCount, time_t inTimeoutSec) {
    if (*ioDataSize < mDataBufSize) {
      HAL_LOG_ERROR("*ioDataSize (%d) < mDataBufSize (%d)", *ioDataSize,
                    mDataBufSize);
      return false;
    }

    struct timespec ts;
    if (clock_gettime(CLOCK_REALTIME, &ts) == -1) {
      HAL_LOG_ERROR("clock_gettime() returned error : %s", strerror(errno));
      return false;
    }
    ts.tv_sec += inTimeoutSec;
    if (sem_timedwait(&mDataSem, &ts) == -1) {
      HAL_LOG_ERROR("sem_timedwait() returned error : %s", strerror(errno));
      return false;
    }

    if (pthread_mutex_lock(&mDataMutex) != 0) {
      HAL_LOG_ERROR("pthread_mutex_lock(mImageMutex) returned error : %s",
                    strerror(errno));
      return false;
    }

    memcpy(inDataBuf, mDataBuf, mDataBufSize);
    *outFrameCount = mDataCount;

    if (pthread_mutex_unlock(&mDataMutex) != 0)
      HAL_LOG_ERROR("pthread_mutex_unlock(mImageMutex) returned error : %s",
                    strerror(errno));

    *ioDataSize = mDataBufSize;
    return true;
  }
  // -------------------------------------------------------------------------
  // captureFrameWithData
  // -------------------------------------------------------------------------
  virtual bool captureFrameWithData(void *inImageBuf, size_t *ioImageSize,
                                    unsigned int *outFrameCount,
                                    void *inDataBuf, size_t *ioDataSize,
                                    unsigned int *outDataCount,
                                    time_t inTimeoutSec) {
    if (*ioImageSize < mImageBufSize) {
      HAL_LOG_ERROR("*ioImageSize (%d) < mImageBufSize (%d)", *ioImageSize,
                    mImageBufSize);
      return false;
    }

    if (*ioDataSize < mDataBufSize) {
      HAL_LOG_ERROR("*ioDataSize (%d) < mDataBufSize (%d)", *ioDataSize,
                    mDataBufSize);
      return false;
    }

    struct timespec ts;
    if (clock_gettime(CLOCK_REALTIME, &ts) == -1) {
      HAL_LOG_ERROR("clock_gettime() returned error : %s", strerror(errno));
      return false;
    }
    ts.tv_sec += inTimeoutSec;
    if (sem_timedwait(&mImageWithDataSem, &ts) == -1) {
      HAL_LOG_ERROR("sem_timedwait() returned error : %s", strerror(errno));
      return false;
    }

    if (pthread_mutex_lock(&mDataMutex) != 0) {
      HAL_LOG_ERROR("pthread_mutex_lock(mImageMutex) returned error : %s",
                    strerror(errno));
      return false;
    }

    memcpy(inImageBuf, mImageBuf, mImageBufSize);
    *outFrameCount = mImageCount;

    memcpy(inDataBuf, mDataBuf, mDataBufSize);
    *outDataCount = mDataCount;

    mImageCaptured = false;

    if (pthread_mutex_unlock(&mDataMutex) != 0)
      HAL_LOG_ERROR("pthread_mutex_unlock(mImageMutex) returned error : %s",
                    strerror(errno));

    *ioImageSize = mImageBufSize;
    *ioDataSize  = mDataBufSize;
    return true;
  }

 protected:
  // Member variables --------------------------------------------------------
  MMAL_COMPONENT_T *mRawCam;
  MMAL_PORT_T *mOutput;
  MMAL_POOL_T *mPool;
  unsigned int mCaptureCount, mImageCount, mDataCount;
  sem_t mImageSem, mDataSem, mImageWithDataSem;
  pthread_mutex_t mImageMutex, mDataMutex;
  unsigned char *mImageBuf,
      *mDataBuf;  // <- TODO : We should have multiple buffers
  size_t mImageBufSize, mDataBufSize;
  bool mImageCaptured;

  // Static functions --------------------------------------------------------
  static void port_callback(MMAL_PORT_T *inPort,
                            MMAL_BUFFER_HEADER_T *inBuffer) {
    Capture *capture = (Capture *)inPort->userdata;
    MMAL_STATUS_T status;
    int val, val2, result;

    // TODO
    //  We only implemented the get latest frame strategy now.
    //  At some point, we might need to implement the buffered FIFO strategy.
    //
    if ((inBuffer->flags & MMAL_BUFFER_HEADER_FLAG_CODECSIDEINFO) == 0 &&
        capture->mImageBuf != NULL) {
      capture->mCaptureCount++;
      if (capture->mImageBufSize < inBuffer->length) {
        HAL_LOG_ERROR("mImageBufSize (%d) < inBuffer->length (%d)",
                      capture->mImageBufSize, inBuffer->length);
      } else {
        if (sem_getvalue(&capture->mImageSem, &val) == -1) {
          HAL_LOG_ERROR("sem_getvalue(mImageSem) returned error : %s",
                        strerror(errno));
          return;
        }
        if (sem_getvalue(&capture->mImageWithDataSem, &val2) == -1) {
          HAL_LOG_ERROR("sem_getvalue(mImageWithDataSem) returned error : %s",
                        strerror(errno));
          return;
        }
        if (val == 0 || val2 == 0) {
          result = pthread_mutex_trylock(&capture->mImageMutex);
          if (result != 0 && result != EBUSY)
            HAL_LOG_ERROR(
                "pthread_mutex_trylock(mImageMutex) returned error : %s",
                strerror(errno));
          if (result == 0) {
            if (val == 0 || (val2 == 0 && capture->mImageCaptured == false)) {
              memcpy(capture->mImageBuf, inBuffer->user_data, inBuffer->length);
              capture->mImageCount =
                  (unsigned int)(inBuffer->pts &
                                 0xFFFFFFFF);  // Time in microsecond
              if (val2 == 0) capture->mImageCaptured = true;
              if (pthread_mutex_unlock(&capture->mImageMutex) != 0)
                HAL_LOG_ERROR(
                    "pthread_mutex_unlock(mImageMutex) returned error : %s",
                    strerror(errno));
              if (val == 0)
                if (sem_post(&capture->mImageSem) != 0)
                  HAL_LOG_ERROR("sem_post(mImageSem) returned error : %s",
                                strerror(errno));
            } else {
              if (pthread_mutex_unlock(&capture->mImageMutex) != 0)
                HAL_LOG_ERROR(
                    "pthread_mutex_unlock(mImageMutex) returned error : %s",
                    strerror(errno));
            }
          }
        }
      }
    } else if (capture->mDataBuf != NULL) {
      if (capture->mDataBufSize < inBuffer->length) {
        HAL_LOG_ERROR("mDataBufSize (%d) < inBuffer->length (%d)",
                      capture->mDataBufSize, inBuffer->length);
      } else {
        if (sem_getvalue(&capture->mDataSem, &val) == -1) {
          HAL_LOG_ERROR("sem_getvalue(mDataSem) returned error : %s",
                        strerror(errno));
          return;
        }
        if (sem_getvalue(&capture->mImageWithDataSem, &val2) == -1) {
          HAL_LOG_ERROR("sem_getvalue(mImageSem) returned error : %s",
                        strerror(errno));
          return;
        }
        if (val == 0 || val2 == 0) {
          result = pthread_mutex_trylock(&capture->mDataMutex);
          if (result != 0 && result != EBUSY)
            HAL_LOG_ERROR(
                "pthread_mutex_trylock(mDataMutex) returned error : %s",
                strerror(errno));
          if (result == 0) {
            if (val == 0 || (val2 == 0 && capture->mImageCaptured == true)) {
              memcpy(capture->mDataBuf, inBuffer->user_data, inBuffer->length);
              capture->mDataCount =
                  (unsigned int)(inBuffer->pts &
                                 0xFFFFFFFF);  // Time in microsecond
              if (pthread_mutex_unlock(&capture->mDataMutex) != 0)
                HAL_LOG_ERROR(
                    "pthread_mutex_unlock(mDataMutex) returned error : %s",
                    strerror(errno));
              if (val == 0)
                if (sem_post(&capture->mDataSem) != 0)
                  HAL_LOG_ERROR("sem_post(mDataSem) returned error : %s",
                                strerror(errno));
              if (val2 == 0)
                if (sem_post(&capture->mImageWithDataSem) != 0)
                  HAL_LOG_ERROR(
                      "sem_post(mImageWithDataSem) returned error : %s",
                      strerror(errno));
            } else {
              if (pthread_mutex_unlock(&capture->mDataMutex) != 0)
                HAL_LOG_ERROR(
                    "pthread_mutex_unlock(mDataMutex) returned error : %s",
                    strerror(errno));
            }
          }
        }
      }
    }

    mmal_buffer_header_release(inBuffer);
    capture->sendPortBuffers();
  }

  // Member functions --------------------------------------------------------
  bool sendPortBuffers() {
    MMAL_BUFFER_HEADER_T *buffer;
    MMAL_STATUS_T status;

    for (int i = 0; i < 1000; i++)  // 1000 should be big enough...
    {
      buffer = mmal_queue_get(mPool->queue);
      if (buffer == NULL)
        return true;  // <- Normal path (function call success)
      //
      status = mmal_port_send_buffer(mOutput, buffer);
      /*if (status != MMAL_SUCCESS)
      {
        HAL_LOG_ERROR("Failed : mmal_port_send_buffer() %d", (int )status);
        return false;
      }*/
    }
    // Sanity check path
    HAL_LOG_ERROR(
        "ASSERTION ERROR : mmal_queue_get() (too many loops : i == 1000)");
    return false;
  }
};
};  // namespace hal::mmal

#endif  // #ifdef MMAL_CAPTURE_H_
