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

#ifndef HAL_LIBCAMERA_HELPER_H_
#define HAL_LIBCAMERA_HELPER_H_

#include <errno.h>
#include <fcntl.h>
#include <linux/videodev2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

#include <string>
#include <vector>

#include "es_types.h"
#include "log.h"

// Namespace -------------------------------------------------------------------
namespace hal {
// ===========================================================================
// ---------------------------------------------------------------------------
// libcameraHelper class
// ---------------------------------------------------------------------------
class libcameraHelper {
 public:
  // Contractor and Destructor -----------------------------------------------
  // -------------------------------------------------------------------------
  // libcameraHelper
  // -------------------------------------------------------------------------
  libcameraHelper(bool inVerbose = false) {
    mVerbose  = inVerbose;
    mFileDesc = -1;
  }
  // -------------------------------------------------------------------------
  // ~libcameraHelper
  // -------------------------------------------------------------------------
  virtual ~libcameraHelper() { dispose(); }
  // Member functions --------------------------------------------------------
  // -------------------------------------------------------------------------
  // init
  // -------------------------------------------------------------------------
  bool init(int32 *outModuleType, const char *inDeviceName = NULL) {
    if (mFileDesc != -1) {
      HAL_LOG_WARNING("init() was created multiple times");
      return false;
    }

    const char *deviceName = "/dev/v4l-subdev1";
    if (inDeviceName != NULL) deviceName = inDeviceName;

    if (open(deviceName) == false) return false;
    *outModuleType = ES_RASPI_LUCID_CM4;  // Fixed module type for refsys

    if (mVerbose) HAL_LOG_INFO("libcameraHelper was properly initialized");
    return true;
  }
  // -------------------------------------------------------------------------
  // dispose
  // -------------------------------------------------------------------------
  bool dispose() {
    if (mFileDesc == -1) return false;

    set_PWR_CTRL(0);
    close();
    if (mVerbose) HAL_LOG_INFO("libcameraHelper was properly disposed");
    return true;
  }
  // -------------------------------------------------------------------------
  // set_power
  // -------------------------------------------------------------------------
  bool set_power(bool in_pwr_en) {
    if (mVerbose) HAL_LOG_INFO("set_power() is called (%d)", (int)in_pwr_en);

    if (in_pwr_en) return set_PWR_CTRL(IMX500_V4L2_PWR_CTRL_CID_CMD_ON);
    return set_PWR_CTRL(IMX500_V4L2_PWR_CTRL_CID_CMD_OFF);
  }
  // -------------------------------------------------------------------------
  // set_EMB_IMG_HEIGHT
  // -------------------------------------------------------------------------
  bool set_EMB_IMG_HEIGHT(int32 inValue) {
    // spl manages embedded image height for v4l2 drivers on refsys,
    // so do not anything here.
    return true;
  }

 protected:
  // Constant variables ------------------------------------------------------
  static const uint32 IMX500_CAMERA_CID_MODULE_TYPE =
      (V4L2_CTRL_CLASS_CAMERA | 0x5000) + 1;
  static const uint32 IMX500_CAMERA_CID_I2C_EN =
      (V4L2_CTRL_CLASS_CAMERA | 0x5000) + 2;
  static const uint32 IMX500_CAMERA_CID_GPIO_EN =
      (V4L2_CTRL_CLASS_CAMERA | 0x5000) + 3;
  static const uint32 IMX500_CAMERA_CID_PWR_CTRL =
      (V4L2_CTRL_CLASS_CAMERA | 0x5000) + 4;
  static const uint32 IMX500_CAMERA_CID_EMB_WIDTH =
      (V4L2_CTRL_CLASS_CAMERA | 0x5000) + 5;
  static const uint32 IMX500_CAMERA_CID_EMB_HEIGHT =
      (V4L2_CTRL_CLASS_CAMERA | 0x5000) + 6;
  static const uint32 IMX500_CAMERA_CID_EMB_IMG_HEIGHT =
      (V4L2_CTRL_CLASS_CAMERA | 0x5000) + 7;
  static const uint32 IMX500_V4L2_PWR_CTRL_CID_CMD_ON  = (0x1000);
  static const uint32 IMX500_V4L2_PWR_CTRL_CID_CMD_OFF = (0x2000);

  // Member variables --------------------------------------------------------
  int mFileDesc;
  bool mVerbose;

  // Member functions --------------------------------------------------------
  // -------------------------------------------------------------------------
  // open
  // -------------------------------------------------------------------------
  bool open(const char *inDeviceName) {
    if (mFileDesc != -1) {
      HAL_LOG_ERROR("The device was already opened: \"%s\"", inDeviceName);
      return false;
    }
    struct stat st;
    if (::stat(inDeviceName, &st) == -1) {
      HAL_LOG_ERROR("Failed : stat() \"%s\", %d, %s", inDeviceName, errno,
                    strerror(errno));
      return false;
    }
    if (S_ISCHR(st.st_mode) == 0) {
      HAL_LOG_ERROR("Failed : S_ISCHR() \"%s\"", inDeviceName);
      return false;
    }
    mFileDesc = ::open(inDeviceName, O_RDWR | O_NONBLOCK, 0);
    if (mFileDesc == -1) {
      HAL_LOG_ERROR("Failed : open() \"%s\", %d, %s", inDeviceName, errno,
                    strerror(errno));
      return false;
    }
    return true;
  }
  // -------------------------------------------------------------------------
  // close
  // -------------------------------------------------------------------------
  bool close() {
    if (mFileDesc == -1) {
      HAL_LOG_ERROR("The device was not opened");
      return false;
    }
    if (::close(mFileDesc) == -1) {
      HAL_LOG_ERROR("Failed : close() %d, %s", errno, strerror(errno));
      return false;
    }
    mFileDesc = -1;
    return true;
  }
  // -------------------------------------------------------------------------
  // get_module_type
  // -------------------------------------------------------------------------
  bool get_module_type(int32 *outValue) {
    struct v4l2_ext_control control;
    ::memset(&control, 0, sizeof(control));
    control.id = IMX500_CAMERA_CID_MODULE_TYPE;
    if (getV4L2ExtControl(&control) == false) return false;
    *outValue = control.value;
    return true;
  }
  // -------------------------------------------------------------------------
  // set_I2C_EN
  // -------------------------------------------------------------------------
  bool set_I2C_EN(int32 inValue) {
    if (mVerbose) HAL_LOG_INFO("set_I2C_EN() is called (%d)", (int)inValue);

    struct v4l2_ext_control control;
    ::memset(&control, 0, sizeof(control));
    control.id    = IMX500_CAMERA_CID_I2C_EN;
    control.value = inValue;
    if (setV4L2ExtControl(&control) == false) return false;
    return true;
  }
  // -------------------------------------------------------------------------
  // set_GPIO_EN
  // -------------------------------------------------------------------------
  bool set_GPIO_EN(int32 inValue) {
    if (mVerbose) HAL_LOG_INFO("set_GPIO_EN() is called (%d)", (int)inValue);

    struct v4l2_ext_control control;
    ::memset(&control, 0, sizeof(control));
    control.id    = IMX500_CAMERA_CID_GPIO_EN;
    control.value = inValue;
    if (setV4L2ExtControl(&control) == false) return false;
    return true;
  }
  // -------------------------------------------------------------------------
  // set_PWR_CTRL
  // -------------------------------------------------------------------------
  bool set_PWR_CTRL(int in_CMD) {
    int RSSENSORIOC_S_POWER = 0x200;
    int poweron             = (in_CMD == IMX500_V4L2_PWR_CTRL_CID_CMD_ON);
    if (xioctl(RSSENSORIOC_S_POWER, &poweron) == -1) {
      HAL_LOG_ERROR("Failed : xioctl(RSSENSORIOC_S_POWER) %d, %s", errno,
                    strerror(errno));
      return false;
    }
    return true;
  }
  // -------------------------------------------------------------------------
  // setV4L2ExtControl
  // -------------------------------------------------------------------------
  bool setV4L2ExtControl(struct v4l2_ext_control *ioControl) {
    struct v4l2_ext_controls exts;
    ::memset(&exts, 0, sizeof(exts));
    exts.ctrl_class = V4L2_CTRL_ID2CLASS(ioControl->id);
    exts.count      = 1;
    exts.controls   = ioControl;
    //
    if (xioctl(VIDIOC_S_EXT_CTRLS, &exts) == -1) {
      HAL_LOG_ERROR("Failed : xioctl(VIDIOC_S_EXT_CTRLS) %d, %s", errno,
                    strerror(errno));
      return false;
    }
    return true;
  }
  // -------------------------------------------------------------------------
  // getV4L2ExtControl
  // -------------------------------------------------------------------------
  bool getV4L2ExtControl(struct v4l2_ext_control *ioControl) {
    struct v4l2_ext_controls exts;
    ::memset(&exts, 0, sizeof(exts));
    exts.ctrl_class = V4L2_CTRL_ID2CLASS(ioControl->id);
    exts.count      = 1;
    exts.controls   = ioControl;
    //
    if (xioctl(VIDIOC_G_EXT_CTRLS, &exts) == -1) {
      HAL_LOG_ERROR("Failed : xioctlVIDIOC_G_EXT_CTRLS() %d, %s", errno,
                    strerror(errno));
      return false;
    }
    return true;
  }
  // -------------------------------------------------------------------------
  // xioctl
  // -------------------------------------------------------------------------
  int xioctl(int request, void *arg) {
    if (mFileDesc == -1) return -1;
    int r = 0;
    for (int i = 0; i < 1000; i++) {
      r = ::ioctl(mFileDesc, request, arg);
      if (!(r == -1 && errno == EINTR)) break;
    }
    return r;
  }
};
};  // namespace hal

// SDK's global variable
extern hal::libcameraHelper gHAL_libcameraHelper;

#endif  // #ifdef HAL_LIBCAMERA_HELPER_H_
