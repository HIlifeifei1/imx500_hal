/*
 * Copyright 2022-2023 Sony Semiconductor Solutions Corporation.
 *
 * This is UNPUBLISHED PROPRIETARY SOURCE CODE of Sony Semiconductor
 * Solutions Corporation.
 * No part of this file may be copied, modified, sold, and distributed in any
 * form or by any means without prior explicit permission in writing from
 * Sony Semiconductor Solutions Corporation.
 *
 */
#include "imx500_hal.h"

#include <stdio.h>
#include <string.h>
#include <syslog.h>
#include <unistd.h>

#include <memory>
#include <mutex>
#include <thread>

#include "device/es_imx500.h"
#include "es_device.h"
#include "es_module.h"
#include "esdk.h"

#define HAL_DBG_LOG(...) syslog(LOG_DEBUG, __VA_ARGS__)
#define HAL_INF_LOG(...) syslog(LOG_INFO, __VA_ARGS__)
#define HAL_WRN_LOG(...) syslog(LOG_WARNING, __VA_ARGS__)
#define HAL_ERR_LOG(...) syslog(LOG_ERR, __VA_ARGS__)

#define ES_API_ERROR_EXIT(proc)                                                \
  {                                                                            \
    ES_API_ERROR result;                                                       \
    result = proc;                                                             \
    if (result != ES_SUCCESS) {                                                \
      printf("[%s:%d] err = %s",                                               \
             strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__,   \
             __LINE__,                                                         \
             result == ES_OS_ERROR              ? "ES_OS_ERROR"                \
             : result == ES_DEVICE_ERROR        ? "ES_DEVICE_ERROR"            \
             : result == ES_NOT_SUPPORTED       ? "ES_NOT_SUPPORTED"           \
             : result == ES_NO_MEMORY_ERROR     ? "ES_NO_MEMORY_ERROR"         \
             : result == ES_INVALID_PARAM_ERROR ? "ES_INVALID_PARAM_ERROR"     \
             : result == ES_INVALID_CALL_ERROR  ? "ES_INVALID_CALL_ERROR"      \
             : result == ES_INTERNAL_ERROR      ? "ES_INTERNAL_ERROR"          \
             : result == ES_TIMEOUT_ERROR       ? "ES_TIMEOUT_ERROR"           \
             : result == ES_SDK_NOT_INITIALIZED_ERROR                          \
                 ? "ES_SDK_NOT_INITIALIZED_ERROR"                              \
             : result == ES_API_RESULT ? "ES_API_RESULT"                       \
             : result == ES_RESULT_HANDLE_ALREADY_OPENED                       \
                 ? "ES_RESULT_HANDLE_ALREADY_OPENED"                           \
             : result == ES_RESULT_BUFFER_OVERRUN ? "ES_RESULT_BUFFER_OVERRUN" \
             : result == ES_RESULT_CAPTURE_FRAME_DATA_INCONSISTENCY            \
                 ? "ES_RESULT_CAPTURE_FRAME_DATA_INCONSISTENCY"                \
             : result == ES_RESULT_HAL_I2C_INTERFACE_INVALID                   \
                 ? "ES_RESULT_HAL_I2C_INTERFACE_INVALID"                       \
                 : "ES_SUCCESS");                                              \
      return false;                                                            \
    }                                                                          \
  }

struct DwpCrop {
  uint16_t m_left;
  uint16_t m_top;
  uint16_t m_width;
  uint16_t m_height;
};

struct DwpNorm {
  uint16_t m_normVal;
  uint8_t m_normShift;
  uint8_t m_reserved;
  uint16_t m_normClipMax;
  uint16_t m_normClipMin;
};
static constexpr DwpNorm kDwpNormUnsigned[3][3] = {
    {{0x00, 0x00, 0x00, 0xFF, 0x00},  /* DNN0 CH0 */
     {0x00, 0x00, 0x00, 0xFF, 0x00},  /* DNN0 CH1 */
     {0x00, 0x00, 0x00, 0xFF, 0x00}}, /* DNN0 CH2 */
    {{0x00, 0x00, 0x00, 0xFF, 0x00},  /* DNN1 CH0 */
     {0x00, 0x00, 0x00, 0xFF, 0x00},  /* DNN1 CH1 */
     {0x00, 0x00, 0x00, 0xFF, 0x00}}, /* DNN1 CH2 */
    {{0x00, 0x00, 0x00, 0xFF, 0x00},  /* DNN2 CH0 */
     {0x00, 0x00, 0x00, 0xFF, 0x00},  /* DNN2 CH1 */
     {0x00, 0x00, 0x00, 0xFF, 0x00}}  /* DNN2 CH2 */
};
static constexpr DwpNorm kDwpNormSigned[3][3] = {
    {{384, 0x00, 0x00, 127, 384},  /* DNN0 CH0 */
     {384, 0x00, 0x00, 127, 384},  /* DNN0 CH1 */
     {384, 0x00, 0x00, 127, 384}}, /* DNN0 CH2 */
    {{384, 0x00, 0x00, 127, 384},  /* DNN1 CH0 */
     {384, 0x00, 0x00, 127, 384},  /* DNN1 CH1 */
     {384, 0x00, 0x00, 127, 384}}, /* DNN1 CH2 */
    {{384, 0x00, 0x00, 127, 384},  /* DNN2 CH0 */
     {384, 0x00, 0x00, 127, 384},  /* DNN2 CH1 */
     {384, 0x00, 0x00, 127, 384}}  /* DNN2 CH2 */
};

static Imx500Hal::SPIDnnMode s_spi_dnn_mode = Imx500Hal::SPIDnnModeDisable;

class Imx500HalBase {
 public:
  Imx500HalBase();

  ~Imx500HalBase();

  bool Init() noexcept;
  void Exit() noexcept;

  bool InitImageOnly() noexcept;
  bool InitInference(const uint8_t *loader, size_t loader_size,
                     const uint8_t *mainfw, size_t mainfw_size) noexcept;
  bool LoadDnnModel(const uint8_t *dnn, size_t dnn_size,
                    uint32_t input_tensor_line,
                    uint32_t output_tensor_line) noexcept;
  bool LoadDnnModelEx(const uint8_t *dnn, size_t dnn_size,
                      uint32_t input_tensor_line, uint32_t output_tensor_line,
                      const uint8_t *dnn_input_format,
                      uint8_t dnn_input_format_field,
                      const Imx500Hal::CustomNormalizationParam *param,
                      const Imx500Hal::NormParam *norm_param) noexcept;
  bool SetOutputTensorSetting(uint32_t input_tensor_line,
                              uint32_t output_tensor_line) noexcept;
  bool ReloadNetworkWeights(const uint8_t *dewarp, size_t dewarp_size) noexcept;
  bool SetMode(uint8_t mode) noexcept;
  bool SetDriveMode(uint32_t setting_mode, uint32_t fps) noexcept;
  bool SetDwpCrop(uint16_t hoffset, uint16_t voffset, uint16_t hsize,
                  uint16_t vsize) noexcept;

  static std::shared_ptr<Imx500HalBase> GetInstanceInImageOnlyMode();

 private:
  bool ConvertToEnumSetting(uint32_t setting_mode,
                            ES_IMX500_ISP_SETTING *setting) noexcept;
  void UpdateSettingMode(ES_IMX500_ISP_SETTING *setting_mode) noexcept;
  bool SetImagingOnlyMode(bool setting) noexcept;
  void WaitThread(uint32_t count, uint32_t unit_ms) noexcept;
  bool SetImageQuality() noexcept;

  bool init_                                                   = false;
  esModuleHandle module_                                       = 0;
  esDeviceHandle device_                                       = 0;
  enum { kImageOnly, kFirmwareLoaded, kDnnModelLoaded } state_ = kImageOnly;
  ES_IMX500_ISP_SETTING setting_mode_ = ES_IMX500_ISP_SETTING_2_BINNING;
  DwpCrop dwp_crop_settig_            = {0, 0, 4056, 3040};

  static std::mutex mutex_;
  static std::mutex mutex_wait_;
  static std::weak_ptr<Imx500HalBase> instance_;
  std::thread *wait_thread_ = nullptr;
  int wait_stop_            = false;

  friend class Imx500Hal;
};

std::mutex Imx500HalBase::mutex_;
std::mutex Imx500HalBase::mutex_wait_;
std::weak_ptr<Imx500HalBase> Imx500HalBase::instance_;

std::shared_ptr<Imx500HalBase> Imx500HalBase::GetInstanceInImageOnlyMode() {
  std::lock_guard<std::mutex> lock(mutex_);
  auto ret_ptr = instance_.lock();
  if (!ret_ptr) {
    ret_ptr = std::make_shared<Imx500HalBase>();
    if (ret_ptr->Init() && ret_ptr->InitImageOnly()) {
      instance_ = std::weak_ptr<Imx500HalBase>(ret_ptr);
      return ret_ptr;
    }
    return nullptr;
  }
  return instance_.lock();
}

Imx500HalBase::Imx500HalBase() = default;

Imx500HalBase::~Imx500HalBase() { Exit(); }

bool Imx500HalBase::Init() noexcept {
  ES_API_ERROR return_code;
  es_InitParameter sdkParams = {0, 0};
  ES_API_ERROR_EXIT(esInit(ES_RASPI_LUCID_DETECT, &sdkParams));
  init_ = true;

  int i, module_num;
  ES_MODULE_TYPE module_type;
  bool flag = false;
  ES_API_ERROR_EXIT(esModuleGetNum(&module_num));
  HAL_INF_LOG("[IMX500_HAL] ModuleNum: %d", module_num);
  for (i = 0; i < module_num; ++i) {
    ES_API_ERROR_EXIT(esModuleGetType(i, &module_type));
    HAL_INF_LOG("[IMX500_HAL] Module[%d] type=%x", i, module_type);
    if (module_type == ES_MODULE_TYPE_IMX500_LUCID) {
      break;
    }
  }

  ES_API_ERROR_EXIT(esModuleOpen(&module_, i));
  HAL_INF_LOG("[IMX500_HAL] Module: %p", module_);

  int device_num;
  ES_DEVICE_TYPE device_type;
  uint32_t device_id;
  ES_API_ERROR_EXIT(esDeviceGetNum(module_, &device_num));
  HAL_INF_LOG("[IMX500_HAL] DeviceNum: %d", device_num);
  for (i = 0; i < device_num; ++i) {
    ES_API_ERROR_EXIT(esDeviceGetType(module_, i, &device_type));
    ES_API_ERROR_EXIT(esDeviceGetID(module_, i, &device_id));
    HAL_INF_LOG("[IMX500_HAL] Module[%d] type=%x id=%x", i, device_type,
                device_id);
    if (device_type == ES_DEVICE_TYPE_IMAGE_SENSOR &&
        device_id == 0 /*ES_DEVICE_IMX500_ID*/) {
      break;
    }
  }

  ES_API_ERROR_EXIT(esDeviceOpen(&device_, module_, i));
  HAL_INF_LOG("[IMX500_HAL] Device: %p", device_);

  return true;
}

void Imx500HalBase::Exit() noexcept {
  if (wait_thread_) {
    if (wait_thread_->joinable()) {
      wait_stop_ = true;
      wait_thread_->join();
    }
    delete wait_thread_;
    wait_thread_ = nullptr;
  }
  if (device_) {
    esDeviceClose(device_);
    device_ = nullptr;
  }
  if (module_) {
    esModuleClose(module_);
    module_ = nullptr;
  }
  if (init_) {
    esDispose();
    init_ = false;
  }
  state_ = kImageOnly;
}

bool Imx500HalBase::InitImageOnly() noexcept {
  ES_API_ERROR_EXIT(esIMX500_SetImagingOnlyMode(device_, true));
  ES_API_ERROR_EXIT(esIMX500_Init(device_, 27000000));
  ES_API_ERROR_EXIT(esIMX500_SetMode(device_, 0, 0, 2997));
  ES_API_ERROR_EXIT(esIMX500_MIPI_SetOutputDataRate(device_, 2997 << 16));
  // ES_API_ERROR_EXIT(esIMX500_MIPI_SetOutputDataRate(device_, 0x0bb50000));
  // ES_API_ERROR_EXIT(esIMX500_MIPI_SetOutputDataRate(device_, 0x07ce0000));
  ES_API_ERROR_EXIT(esIMX500_MIPI_SetLaneNumber(device_, 2));
  ES_API_ERROR_EXIT(esIMX500_MIPI_SetSensorEmbeddedDataMode(device_, true));
  ES_API_ERROR_EXIT(esIMX500_SetAnalogGain(device_, 782));
  ES_API_ERROR_EXIT(
      esIMX500_SetScaleSetting(device_, 0x02, 0x0010));  // Binning
  ES_API_ERROR_EXIT(
      esIMX500_SetScaleExtSetting(device_, 0x01, 0x0010));  // Binning
  ES_API_ERROR_EXIT(esIMX500_SetDigitalCropSetting(device_, 6, 0, 2016, 1520));
  ES_API_ERROR_EXIT(esIMX500_SetOutputCropSetting(device_, 2016, 1520));
  ES_API_ERROR_EXIT(esIMX500_SetBinning(device_, 0x01, 0x02, 0x02, 0x02, 0x00,
                                        0x00, 0x00, 0x00, 0x00));
  ES_API_ERROR_EXIT(esIMX500_SetBinningSum(device_, 0x11, 0x01));
  ES_API_ERROR_EXIT(esIMX500_SetBinningWeighting(device_, true, true));
  ES_API_ERROR_EXIT(
      esIMX500_SetBinningParameters(device_, 0x00, 0x20, 0x00, 0x08));
  ES_API_ERROR_EXIT(esIMX500_H_Shading_Set_For_Binning(device_));
  if (!SetImageQuality()) {
    return false;
  }
  state_ = kImageOnly;
  return true;
}

bool Imx500HalBase::InitInference(const uint8_t *loader, size_t loader_size,
                                  const uint8_t *mainfw,
                                  size_t mainfw_size) noexcept {
  ES_API_ERROR_EXIT(esIMX500_SetImagingOnlyMode(device_, false));
  ES_API_ERROR_EXIT(esIMX500_Init(device_, 27000000));
  ES_API_ERROR_EXIT(esIMX500_SPI_BootLoaderFW(device_, loader, loader_size));
  HAL_INF_LOG("[IMX500_HAL] LoadFirmware load loader fw done.");
  ES_API_ERROR_EXIT(esIMX500_SPI_BootMainFW(device_, mainfw, mainfw_size));
  HAL_INF_LOG("[IMX500_HAL] LoadFirmware load main fw done.");
  UpdateSettingMode(&setting_mode_);
  ES_API_ERROR_EXIT(esIMX500_ISP_ImageAdjustment_Init(device_));
  ES_API_ERROR_EXIT(esIMX500_ISP_Init(device_, setting_mode_));
  ES_API_ERROR_EXIT(esIMX500_SetAnalogGain(device_, 782));
  ES_API_ERROR_EXIT(esIMX500_GPH_FW_SetSetting(device_, 0x01));
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0xD2C8, 0x00));  // AELINE_AGC_LIMIT_TYPE1
  if (!SetImageQuality()) {
    return false;
  }
  state_ = kFirmwareLoaded;
  HAL_INF_LOG("[IMX500_HAL] LoadFirmware isp init done.");
  return SetImagingOnlyMode(true);
}

bool Imx500HalBase::LoadDnnModel(const uint8_t *dnn, size_t dnn_size,
                                 uint32_t input_tensor_line,
                                 uint32_t output_tensor_line) noexcept {
  std::lock_guard<std::mutex> lock(mutex_wait_);
  SetImagingOnlyMode(false);

  if (state_ == kDnnModelLoaded) {
    size_t div_num = 0;
    ES_API_ERROR_EXIT(
        esIMX500_Command_Begin(device_, dnn_size,
                               0x0,      // DD_FLASH_ADDR      (0xD00C)
                               0x00,     // DD_CMD_INT         (0x3080)
                               0x03,     // DD_TRANS_CMD       (0xD000)
                               0x00,     // DD_UPDATE_CMD      (0xD001)
                               0x00,     // DD_LOAD_MODE       (0xD002)
                               0x02,     // DD_IMAGE_TYPE      (0xD003)
                               &div_num  // DD_DOWNLOAD_DIV_NUM(0xD004)
                               ));
    ES_API_ERROR_EXIT(esIMX500_Command_End(device_, 0x01, (120 * 1000)));
  }

  size_t div_num = 0;
  ES_API_ERROR_EXIT(
      esIMX500_Command_Begin(device_, dnn_size,
                             0x0,      // DD_FLASH_ADDR      (0xD00C)
                             0x00,     // DD_CMD_INT         (0x3080)
                             0x02,     // DD_TRANS_CMD       (0xD000)
                             0x00,     // DD_UPDATE_CMD      (0xD001)
                             0x00,     // DD_LOAD_MODE       (0xD002)
                             0x02,     // DD_IMAGE_TYPE      (0xD003)
                             &div_num  // DD_DOWNLOAD_DIV_NUM(0xD004)
                             ));
  HAL_INF_LOG("[IMX500_HAL] LoadDnnModel div_num=%zu", div_num);
  ES_API_ERROR_EXIT(esIMX500_Coomand_SPI_Start(device_, 0x00));

  size_t trans_remain_size  = dnn_size;
  const uint8_t *trans_data = dnn;
  while (trans_remain_size > 0) {
    ES_API_ERROR_EXIT(esIMX500_Coomand_SPI_Wait(device_, (120 * 1000)));
    size_t trans_size =
        std::min(trans_remain_size, size_t(ES_IMX500_SPI_MAX_TRANSFER_UNIT));
    ES_API_ERROR_EXIT(
        esIMX500_Coomand_SPI_Transfer(device_, &trans_size, trans_data));
    HAL_INF_LOG("[IMX500_HAL] LoadDnnModel load dnn model sz=%zu", trans_size);
    trans_remain_size -= trans_size;
    trans_data += trans_size;
  }
  ES_API_ERROR_EXIT(esIMX500_Command_End(device_, 0x01, (120 * 1000)));
  HAL_INF_LOG("[IMX500_HAL] LoadDnnModel load dnn model done.");

  // Set DWP Crop
  {
    ES_API_ERROR_EXIT(esIMX500_DWP_SetScaling(
        device_, dwp_crop_settig_.m_left, dwp_crop_settig_.m_top,
        dwp_crop_settig_.m_width, dwp_crop_settig_.m_height));
    HAL_INF_LOG("[IMX500_HAL] LoadDnnModel set dwp scaling.");
  }

  // Set Normalization
  {
    for (uint32_t i = 0; i < 3; ++i) {
      for (uint32_t j = 0; j < 3; ++j) {
        ES_API_ERROR_EXIT(esIMX500_LEV_SetNormalizationParameters(
            device_, i, j, kDwpNormSigned[i][j].m_normVal,
            kDwpNormSigned[i][j].m_normShift,
            kDwpNormSigned[i][j].m_normClipMax,
            kDwpNormSigned[i][j].m_normClipMin));
      }
    }
    HAL_INF_LOG("[IMX500_HAL] LoadDnnModel set normalization.");
  }

  // Set input image format
  {
    enum {
      E_DNN_INPUT_FORMAT_RGB,
      E_DNN_INPUT_FORMAT_Y,
      E_DNN_INPUT_FORMAT_YUV444,
      E_DNN_INPUT_FORMAT_YUV420,
      E_DNN_INPUT_FORMAT_BGR,
      E_DNN_INPUT_FORMAT_MAX
    };
    for (uint32_t i = 0; i < 3; ++i) {
      ES_API_ERROR_EXIT(
          esIMX500_DNN_SetInputImageFormat(device_, i, E_DNN_INPUT_FORMAT_RGB));
    }
    HAL_INF_LOG("[IMX500_HAL] LoadDnnModel set input image format.");
  }

  // Set output tensor setting
  {
    uint16_t width, height;
    ES_API_ERROR_EXIT(esIMX500_GetOutputCropSetting(device_, &width, &height));

    const struct OutputSettingParam {
      uint16_t m_in_ch7_x;
      uint16_t m_in_ch7_y;
      uint8_t m_in_ch7_vcid;
      uint8_t m_in_ch7_dt;
      uint8_t m_in_ch7_packing;
      uint16_t m_in_ch8_x;
      uint16_t m_in_ch8_y;
      uint8_t m_in_ch8_vcid;
      uint8_t m_in_ch8_dt;
      uint8_t m_in_ch8_packing;
    } outputSetting = {
        .m_in_ch7_x    = width,
        .m_in_ch7_y    = uint16_t(input_tensor_line),
        .m_in_ch7_vcid = 0x00,  // in_ch7_vcid    ID=0x00
        .m_in_ch7_dt   = 0x2B,  // in_ch7_dtg     Type=RAW10 image
        .m_in_ch7_packing =
            0x03,  // in_ch7_packing 8bit packing -> refsys 10bit unpacking
        .m_in_ch8_x    = width,
        .m_in_ch8_y    = uint16_t(output_tensor_line),
        .m_in_ch8_vcid = 0x00,  // in_ch8_vcid    ID=0x00
        .m_in_ch8_dt   = 0x2B,  // in_ch8_dtg     Type=RAW10 image
        .m_in_ch8_packing =
            0x03,  // in_ch8_packing 8bit packing -> refsys 10bit unpacking
    };
    ES_API_ERROR_EXIT(esIMX500_DNN_SetOutputSetting(
        device_, outputSetting.m_in_ch7_x, outputSetting.m_in_ch7_y,
        outputSetting.m_in_ch7_vcid, outputSetting.m_in_ch7_dt,
        outputSetting.m_in_ch7_packing, outputSetting.m_in_ch8_x,
        outputSetting.m_in_ch8_y, outputSetting.m_in_ch8_vcid,
        outputSetting.m_in_ch8_dt, outputSetting.m_in_ch8_packing));
    HAL_INF_LOG("[IMX500_HAL] LoadDnnModel set output tensor setting.");
  }

  state_ = kDnnModelLoaded;

  return true;
}

bool Imx500HalBase::LoadDnnModelEx(
    const uint8_t *dnn, size_t dnn_size, uint32_t input_tensor_line,
    uint32_t output_tensor_line, const uint8_t *dnn_input_format,
    uint8_t dnn_input_format_field,
    const Imx500Hal::CustomNormalizationParam *param,
    const Imx500Hal::NormParam *norm_param) noexcept {
  std::lock_guard<std::mutex> lock(mutex_wait_);
  SetImagingOnlyMode(false);

  if (state_ == kDnnModelLoaded) {
    size_t div_num = 0;
    ES_API_ERROR_EXIT(
        esIMX500_Command_Begin(device_, dnn_size,
                               0x0,      // DD_FLASH_ADDR      (0xD00C)
                               0x00,     // DD_CMD_INT         (0x3080)
                               0x03,     // DD_TRANS_CMD       (0xD000)
                               0x00,     // DD_UPDATE_CMD      (0xD001)
                               0x00,     // DD_LOAD_MODE       (0xD002)
                               0x02,     // DD_IMAGE_TYPE      (0xD003)
                               &div_num  // DD_DOWNLOAD_DIV_NUM(0xD004)
                               ));
    ES_API_ERROR_EXIT(esIMX500_Command_End(device_, 0x01, (120 * 1000)));
  }

  size_t div_num = 0;
  ES_API_ERROR_EXIT(
      esIMX500_Command_Begin(device_, dnn_size,
                             0x0,      // DD_FLASH_ADDR      (0xD00C)
                             0x00,     // DD_CMD_INT         (0x3080)
                             0x02,     // DD_TRANS_CMD       (0xD000)
                             0x00,     // DD_UPDATE_CMD      (0xD001)
                             0x00,     // DD_LOAD_MODE       (0xD002)
                             0x02,     // DD_IMAGE_TYPE      (0xD003)
                             &div_num  // DD_DOWNLOAD_DIV_NUM(0xD004)
                             ));
  HAL_INF_LOG("[IMX500_HAL] LoadDnnModel div_num=%zu", div_num);
  ES_API_ERROR_EXIT(esIMX500_Coomand_SPI_Start(device_, 0x00));

  size_t trans_remain_size  = dnn_size;
  const uint8_t *trans_data = dnn;
  while (trans_remain_size > 0) {
    ES_API_ERROR_EXIT(esIMX500_Coomand_SPI_Wait(device_, (120 * 1000)));
    size_t trans_size =
        std::min(trans_remain_size, size_t(ES_IMX500_SPI_MAX_TRANSFER_UNIT));
    ES_API_ERROR_EXIT(
        esIMX500_Coomand_SPI_Transfer(device_, &trans_size, trans_data));
    HAL_INF_LOG("[IMX500_HAL] LoadDnnModel load dnn model sz=%zu", trans_size);
    trans_remain_size -= trans_size;
    trans_data += trans_size;
  }
  ES_API_ERROR_EXIT(esIMX500_Command_End(device_, 0x01, (120 * 1000)));
  HAL_INF_LOG("[IMX500_HAL] LoadDnnModel load dnn model done.");

  // Set DWP Crop
  {
    ES_API_ERROR_EXIT(esIMX500_DWP_SetScaling(
        device_, dwp_crop_settig_.m_left, dwp_crop_settig_.m_top,
        dwp_crop_settig_.m_width, dwp_crop_settig_.m_height));
    HAL_INF_LOG("[IMX500_HAL] LoadDnnModel set dwp scaling.");
  }

  // Set Normalization
  {
    for (uint32_t i = 0; i < 3; ++i) {  // for Single Network DNN0
      ES_API_ERROR_EXIT(esIMX500_LEV_SetNormalizationParameters(
          device_, 0, i, norm_param[i].norm_val, norm_param[i].norm_shift,
          norm_param[i].norm_clip_max, norm_param[i].norm_clip_min));
    }
    HAL_INF_LOG("[IMX500_HAL] LoadDnnModel set normalization.");
  }

  // Set input image format
  {
    for (uint32_t i = 0; i < 3; ++i) {
      ES_API_ERROR_EXIT(
          esIMX500_DNN_SetInputImageFormat(device_, i, dnn_input_format[i]));
    }
    HAL_INF_LOG("[IMX500_HAL] LoadDnnModel set input image format.");
  }

  // Set YCMTRX Values
  {
    uint32 outValue;
    ES_API_ERROR_EXIT(
        esIMX500_GetYCMTRXValues(device_, ES_IMX500_DNN0_YCMTRX0, &outValue));

    // DNN0_YCMTRX0	DNN0_YCMTRX0_K01[11:0] is not change DNN0_YCMTRX0_K00[27:16]
    // is update
    outValue = outValue & 0x0000ffff;
    outValue = outValue | (param->m_inputTensorNorm_K00 << 16);
    ES_API_ERROR_EXIT(
        esIMX500_SetYCMTRXValues(device_, ES_IMX500_DNN0_YCMTRX0, outValue));
    // DNN0_YCMTRX1	DNN0_YCMTRX1_K03[12:0] and DNN0_YCMTRX1_K02[27:16] are
    // update
    uint32 ycmtrx1_value = 0x00000000;
    ycmtrx1_value        = ycmtrx1_value | param->m_inputTensorNorm_K03;
    ycmtrx1_value        = ycmtrx1_value | (param->m_inputTensorNorm_K02 << 16);
    ES_API_ERROR_EXIT(esIMX500_SetYCMTRXValues(device_, ES_IMX500_DNN0_YCMTRX1,
                                               ycmtrx1_value));
    // DNN0_YCMTRX2 DNN0_YCMTRX2_K11[11:0] is update,DNN0_YCMTRX2_K10[27:16] is
    // not change
    ES_API_ERROR_EXIT(
        esIMX500_GetYCMTRXValues(device_, ES_IMX500_DNN0_YCMTRX2, &outValue));
    outValue = outValue & 0xffff0000;
    outValue = outValue | (param->m_inputTensorNorm_K11);
    ES_API_ERROR_EXIT(
        esIMX500_SetYCMTRXValues(device_, ES_IMX500_DNN0_YCMTRX2, outValue));
    // DNN0_YCMTRX3 DNN0_YCMTRX3_K13[12:0] is update,DNN0_YCMTRX3_K12[27:16] is
    // not change
    ES_API_ERROR_EXIT(
        esIMX500_GetYCMTRXValues(device_, ES_IMX500_DNN0_YCMTRX3, &outValue));
    outValue = outValue & 0xffff0000;
    outValue = outValue | (param->m_inputTensorNorm_K13);
    ES_API_ERROR_EXIT(
        esIMX500_SetYCMTRXValues(device_, ES_IMX500_DNN0_YCMTRX3, outValue));
    // DNN0_YCMTRX4 DNN0_YCMTRX4_K21[11:0] is not change,DNN0_YCMTRX4_K20[27:16]
    // is update
    ES_API_ERROR_EXIT(
        esIMX500_GetYCMTRXValues(device_, ES_IMX500_DNN0_YCMTRX4, &outValue));
    outValue = outValue & 0x0000ffff;
    outValue = outValue | (param->m_inputTensorNorm_K20 << 16);
    ES_API_ERROR_EXIT(
        esIMX500_SetYCMTRXValues(device_, ES_IMX500_DNN0_YCMTRX4, outValue));
    // DNN0_YCMTRX5 DNN0_YCMTRX5_K23[12:0] is update,DNN0_YCMTRX5_K22[27:16] is
    // update
    uint32 ycmtrx5_value = 0x00000000;
    ycmtrx5_value        = ycmtrx5_value | param->m_inputTensorNorm_K23;
    ycmtrx5_value        = ycmtrx5_value | (param->m_inputTensorNorm_K22 << 16);
    ES_API_ERROR_EXIT(esIMX500_SetYCMTRXValues(device_, ES_IMX500_DNN0_YCMTRX5,
                                               ycmtrx5_value));
    ES_API_ERROR_EXIT(esIMX500_SetYCMTRXValues(
        device_, ES_IMX500_DNN0_YCMTRX_Y_CLIP, param->m_yClip));
    ES_API_ERROR_EXIT(esIMX500_SetYCMTRXValues(
        device_, ES_IMX500_DNN0_YCMTRX_CB_CLIP, param->m_cbClip));
    ES_API_ERROR_EXIT(esIMX500_SetYCMTRXValues(
        device_, ES_IMX500_DNN0_YCMTRX_CR_CLIP, param->m_crClip));
    ES_API_ERROR_EXIT(esIMX500_SetYCMTRXValues(
        device_, ES_IMX500_DNN0_NORM_YM_CLIP, param->m_yClip));
    ES_API_ERROR_EXIT(esIMX500_SetYCMTRXValues(
        device_, ES_IMX500_DNN0_NORM_CB_CLIP, param->m_cbClip));
    ES_API_ERROR_EXIT(esIMX500_SetYCMTRXValues(
        device_, ES_IMX500_DNN0_NORM_CR_CLIP, param->m_crClip));
  }

  // Set output tensor settingt
  {
    uint16_t width, height;
    ES_API_ERROR_EXIT(esIMX500_GetOutputCropSetting(device_, &width, &height));

    const struct OutputSettingParam {
      uint16_t m_in_ch7_x;
      uint16_t m_in_ch7_y;
      uint8_t m_in_ch7_vcid;
      uint8_t m_in_ch7_dt;
      uint8_t m_in_ch7_packing;
      uint16_t m_in_ch8_x;
      uint16_t m_in_ch8_y;
      uint8_t m_in_ch8_vcid;
      uint8_t m_in_ch8_dt;
      uint8_t m_in_ch8_packing;
    } outputSetting = {
        .m_in_ch7_x    = width,
        .m_in_ch7_y    = uint16_t(input_tensor_line),
        .m_in_ch7_vcid = 0x00,  // in_ch7_vcid    ID=0x00
        .m_in_ch7_dt   = 0x2B,  // in_ch7_dtg     Type=RAW10 image
        .m_in_ch7_packing =
            0x03,  // in_ch7_packing 8bit packing -> refsys 10bit unpacking
        .m_in_ch8_x    = width,
        .m_in_ch8_y    = uint16_t(output_tensor_line),
        .m_in_ch8_vcid = 0x00,  // in_ch8_vcid    ID=0x00
        .m_in_ch8_dt   = 0x2B,  // in_ch8_dtg     Type=RAW10 image
        .m_in_ch8_packing =
            0x03,  // in_ch8_packing 8bit packing -> refsys 10bit unpacking
    };
    ES_API_ERROR_EXIT(esIMX500_DNN_SetOutputSetting(
        device_, outputSetting.m_in_ch7_x, outputSetting.m_in_ch7_y,
        outputSetting.m_in_ch7_vcid, outputSetting.m_in_ch7_dt,
        outputSetting.m_in_ch7_packing, outputSetting.m_in_ch8_x,
        outputSetting.m_in_ch8_y, outputSetting.m_in_ch8_vcid,
        outputSetting.m_in_ch8_dt, outputSetting.m_in_ch8_packing));
    HAL_INF_LOG("[IMX500_HAL] LoadDnnModel set output tensor setting.");
  }
  if (s_spi_dnn_mode != Imx500Hal::SPIDnnModeDisable) {
    const int SPI_RX_BUF_SIZE = 512;
    ES_API_ERROR_EXIT(esIMX500_SPI_M_SetDivTransferSettings(device_, SPI_RX_BUF_SIZE, 0));
    ES_API_ERROR_EXIT(esIMX500_SPI_M_SetTransferSettings(device_, 0, 0));

    uint8_t output_outputtensor = 0;
    uint8_t output_inputtensor  = 0;
    const uint8_t output_raw    = 0;
    switch (s_spi_dnn_mode) {
      case Imx500Hal::SPIDnnModeInOut:
        output_outputtensor = 1;
        output_inputtensor  = 1;
        break;
      case Imx500Hal::SPIDnnModeInputOnly:
        output_inputtensor  = 1;
        break;
      case Imx500Hal::SPIDnnModeOutputOnly:
        output_outputtensor = 1;
        break;
      default:
        break;
    }
    const int SPI_MODE = 3;             /* 0:MODE0, 1:MODE1, 2:MODE2, 3:MODE3 */
    const int SPI_FRAME_LEN = 0;        /* 0:8bit, 1:16bit, 2:32bit */
    const int SPI_FRAME_TGL = 0;        /* 0:Not implent, 1:Implement */
    const int SPI_FREQUENCY = 1000000; /* Hz value */
    ES_API_ERROR_EXIT(esIMX500_SPI_M_SetDNNOutputSettings(
        device_, output_outputtensor, output_inputtensor, output_raw,
        SPI_MODE, SPI_FRAME_LEN, SPI_FRAME_TGL, SPI_FREQUENCY));
  }

  state_ = kDnnModelLoaded;

  return true;
}

bool Imx500HalBase::SetOutputTensorSetting(
    uint32_t input_tensor_line, uint32_t output_tensor_line) noexcept {
  uint16_t width, height;
  ES_API_ERROR_EXIT(esIMX500_GetOutputCropSetting(device_, &width, &height));

  const struct OutputSettingParam {
    uint16_t m_in_ch7_x;
    uint16_t m_in_ch7_y;
    uint8_t m_in_ch7_vcid;
    uint8_t m_in_ch7_dt;
    uint8_t m_in_ch7_packing;
    uint16_t m_in_ch8_x;
    uint16_t m_in_ch8_y;
    uint8_t m_in_ch8_vcid;
    uint8_t m_in_ch8_dt;
    uint8_t m_in_ch8_packing;
  } outputSetting = {
      .m_in_ch7_x    = width,
      .m_in_ch7_y    = uint16_t(input_tensor_line),
      .m_in_ch7_vcid = 0x00,  // in_ch7_vcid    ID=0x00
      .m_in_ch7_dt   = 0x2B,  // in_ch7_dtg     Type=RAW10 image
      .m_in_ch7_packing =
          0x03,  // in_ch7_packing 8bit packing -> refsys 10bit unpacking
      .m_in_ch8_x    = width,
      .m_in_ch8_y    = uint16_t(output_tensor_line),
      .m_in_ch8_vcid = 0x00,  // in_ch8_vcid    ID=0x00
      .m_in_ch8_dt   = 0x2B,  // in_ch8_dtg     Type=RAW10 image
      .m_in_ch8_packing =
          0x03,  // in_ch8_packing 8bit packing -> refsys 10bit unpacking
  };
  ES_API_ERROR_EXIT(esIMX500_DNN_SetOutputSetting(
      device_, outputSetting.m_in_ch7_x, outputSetting.m_in_ch7_y,
      outputSetting.m_in_ch7_vcid, outputSetting.m_in_ch7_dt,
      outputSetting.m_in_ch7_packing, outputSetting.m_in_ch8_x,
      outputSetting.m_in_ch8_y, outputSetting.m_in_ch8_vcid,
      outputSetting.m_in_ch8_dt, outputSetting.m_in_ch8_packing));
  HAL_INF_LOG("[IMX500_HAL] SetOutputTensorSetting set output tensor setting.");

  return true;
}

bool Imx500HalBase::ReloadNetworkWeights(const uint8_t *dewarp,
                                         size_t dewarp_size) noexcept {
  std::lock_guard<std::mutex> lock(mutex_wait_);
  ES_API_ERROR_EXIT(
      esIMX500_SPI_ReloadNetworkWeights(device_, dewarp, dewarp_size));
  HAL_INF_LOG("[IMX500_HAL] ReloadNetworkWeights reload dewarp done.");
  return true;
}

template <typename T>
static inline T round_up(T x, T y) {
  return (x + y - 1) / y;
}
static const uint32_t kFrameRateDenom = 100;
static const uint32_t kWaitUnitMs     = 10;
static const float kWaitMargin        = 1.2;

bool Imx500HalBase::SetMode(uint8_t mode) noexcept {
  HAL_INF_LOG("[IMX500_HAL] SetMode %d\n", mode);
  uint8_t tmp_mode           = 0;
  uint8_t tmp_streaming_mode = 0;
  uint32_t fps               = 0;
  ES_API_ERROR_EXIT(
      esIMX500_GetMode(device_, &tmp_mode, &tmp_streaming_mode, &fps));
  ES_API_ERROR_EXIT(
      esIMX500_SetMode(device_, mode, state_ == kDnnModelLoaded ? 4 : 0, fps));
  if (mode) {  // 1:Streaming
    if (wait_thread_) {
      if (wait_thread_->joinable()) {
        wait_stop_ = true;
        wait_thread_->join();
      }
      delete wait_thread_;
      wait_thread_ = nullptr;
    }
  } else {  // 0:SW Standby
    if (state_ != kImageOnly) {
      uint32_t unit_ms = kWaitUnitMs;
      uint32_t count =
          round_up(((double)1000 / ((double)fps / (double)kFrameRateDenom)) *
                       kWaitMargin,
                   (double)unit_ms);
      wait_thread_ =
          new std::thread(&Imx500HalBase::WaitThread, this, count, unit_ms);
    }
  }

  return true;
}

void Imx500HalBase::WaitThread(uint32_t count, uint32_t unit_ms) noexcept {
  std::lock_guard<std::mutex> lock(mutex_wait_);
  wait_stop_ = false;
  for (int i = 0; i < count; ++i) {
    std::this_thread::sleep_for(std::chrono::milliseconds(unit_ms));
    if (wait_stop_) break;
  }
}

bool Imx500HalBase::SetDriveMode(uint32_t setting_mode, uint32_t fps) noexcept {
  if (!ConvertToEnumSetting(setting_mode, &setting_mode_)) {
    return false;
  }
  ES_API_ERROR_EXIT(esIMX500_ISP_Init(device_, setting_mode_));
  ES_API_ERROR_EXIT(esIMX500_SetMode(device_, 0, 0, fps));
  return true;
}

bool Imx500HalBase::SetDwpCrop(uint16_t hoffset, uint16_t voffset,
                               uint16_t hsize, uint16_t vsize) noexcept {
  ES_API_ERROR_EXIT(
      esIMX500_DWP_SetScaling(device_, hoffset, voffset, hsize, vsize));
  dwp_crop_settig_.m_left   = hoffset;
  dwp_crop_settig_.m_top    = voffset;
  dwp_crop_settig_.m_width  = hsize;
  dwp_crop_settig_.m_height = vsize;
  return true;
}

bool Imx500HalBase::ConvertToEnumSetting(
    const uint32_t setting_mode, ES_IMX500_ISP_SETTING *setting) noexcept {
  switch (setting_mode) {
    case ES_IMX500_ISP_SETTING_FULL_RES:
      *setting = ES_IMX500_ISP_SETTING_FULL_RES;
      break;
    case ES_IMX500_ISP_SETTING_2_BINNING:
      *setting = ES_IMX500_ISP_SETTING_2_BINNING;
      break;
    case ES_IMX500_ISP_SETTING_SCALING:
      *setting = ES_IMX500_ISP_SETTING_SCALING;
      break;
    case ES_IMX500_ISP_SETTING_CROP:
      *setting = ES_IMX500_ISP_SETTING_CROP;
      break;
    case ES_IMX500_ISP_SETTING_SCALING_CROP:
      *setting = ES_IMX500_ISP_SETTING_SCALING_CROP;
      break;
    case ES_IMX500_ISP_SETTING_FULL_RES_IMG_ONLY:
      *setting = ES_IMX500_ISP_SETTING_FULL_RES_IMG_ONLY;
      break;
    case ES_IMX500_ISP_SETTING_2_BINNING_IMG_ONLY:
      *setting = ES_IMX500_ISP_SETTING_2_BINNING_IMG_ONLY;
      break;
    case ES_IMX500_ISP_SETTING_SCALING_IMG_ONLY:
      *setting = ES_IMX500_ISP_SETTING_SCALING_IMG_ONLY;
      break;
    case ES_IMX500_ISP_SETTING_CROP_IMG_ONLY:
      *setting = ES_IMX500_ISP_SETTING_CROP_IMG_ONLY;
      break;
    case ES_IMX500_ISP_SETTING_SCALING_CROP_IMG_ONLY:
      *setting = ES_IMX500_ISP_SETTING_SCALING_CROP_IMG_ONLY;
      break;
    default:
      return false;
  }
  return true;
}

void Imx500HalBase::UpdateSettingMode(
    ES_IMX500_ISP_SETTING *setting_mode) noexcept {
  switch (*setting_mode) {
    case ES_IMX500_ISP_SETTING_FULL_RES_IMG_ONLY:
      *setting_mode = ES_IMX500_ISP_SETTING_FULL_RES;
      break;
    case ES_IMX500_ISP_SETTING_2_BINNING_IMG_ONLY:
      *setting_mode = ES_IMX500_ISP_SETTING_2_BINNING;
      break;
    case ES_IMX500_ISP_SETTING_SCALING_IMG_ONLY:
      *setting_mode = ES_IMX500_ISP_SETTING_SCALING;
      break;
    case ES_IMX500_ISP_SETTING_CROP_IMG_ONLY:
      *setting_mode = ES_IMX500_ISP_SETTING_CROP;
      break;
    case ES_IMX500_ISP_SETTING_SCALING_CROP_IMG_ONLY:
      *setting_mode = ES_IMX500_ISP_SETTING_SCALING_CROP;
      break;
    default:
      break;
  }
}

bool Imx500HalBase::SetImagingOnlyMode(bool setting) noexcept {
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0xA700, setting));  // IMAGING_ONLY_MODE

  // PLL setting when INCK 27000000
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0x0305, 2));  // IVT_PREPLLCK_DIV
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0x0306, 0x00));  // IVT_PLL_MPY
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0x0307, 155));  // IVT_PLL_MPY_LOW
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0x030D, 2));  // IOP_PREPLLCK_DIV
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0x030E, 0x00));  // IOP_PLL_MPY
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0x030F, 0x4A));  // IOP_PLL_MPY_LOW
  ES_API_ERROR_EXIT(esIMX500_WriteReg_8bit(device_, 0x0136, 27));  // EXCK_FREQ
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0x0137, 0));  // EXCK_FREQ_LOW
  usleep(500 * 1000);
  return true;
}

bool Imx500HalBase::SetImageQuality() noexcept {
  ES_API_ERROR_EXIT(esIMX500_WriteReg_16bit(device_, 0xD2B4,
                                            100));  // AELINE_MAXSHT_LIMIT_TYPE1
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0xD2D7, 7));  // FLCMODE_MONI
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0xD2D8, 90));  // AESPEED_MONI
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0xDB67, 8));  // ATW_GAINS_IN_MONI
  ES_API_ERROR_EXIT(
      esIMX500_WriteReg_8bit(device_, 0x0B00, 0x01));  // SHD_CORR_EN
  return true;
}

//
Imx500Hal::Imx500Hal() = default;

Imx500Hal::~Imx500Hal() noexcept = default;

bool Imx500Hal::LoadFirmware(const uint8_t *loader, size_t loader_size,
                             const uint8_t *mainfw,
                             size_t mainfw_size) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  if (base_->state_ == Imx500HalBase::kImageOnly) {
    base_->Exit();
    if (!base_->Init()) {
      return false;
    }
  }
  auto ret = base_->InitInference(loader, loader_size, mainfw, mainfw_size);
  if (ret && wdt_info_.func) {
    ES_API_ERROR_EXIT(esIMX500_WDT_SetNotificationFunction(
        base_->device_, wdt_info_.func, wdt_info_.user_data));
  }
  return ret;
}

bool Imx500Hal::LoadDnnModel(const uint8_t *dnn, size_t dnn_size,
                             uint32_t input_tensor_line,
                             uint32_t output_tensor_line) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  return base_->LoadDnnModel(dnn, dnn_size, input_tensor_line,
                             output_tensor_line);
}

bool Imx500Hal::LoadDnnModelEx(
    const uint8_t *dnn, size_t dnn_size, uint32_t input_tensor_line,
    uint32_t output_tensor_line, const uint8_t *dnn_input_format,
    uint8_t dnn_input_format_field,
    const Imx500Hal::CustomNormalizationParam *param,
    const Imx500Hal::NormParam *norm_param) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  return base_->LoadDnnModelEx(dnn, dnn_size, input_tensor_line,
                               output_tensor_line, dnn_input_format,
                               dnn_input_format_field, param, norm_param);
}

bool Imx500Hal::SetOutputTensorSetting(uint32_t input_tensor_line,
                                       uint32_t output_tensor_line) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  return base_->SetOutputTensorSetting(input_tensor_line, output_tensor_line);
}

bool Imx500Hal::GetDnnInputFormat(
    InputFormatParam param[NORM_DNN_CH_MAX]) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint8 format = 0;
  for (uint32_t i = 0; i < DNN_NUM_MAX; i++) {
    ES_API_ERROR ret_api =
        esIMX500_DNN_GetInputImageFormat(base_->device_, i, &format);
    param[i].m_dnnInputFormat = (E_DNN_INPUT_FORMAT)format;
    if (ret_api != ES_SUCCESS) {
      return false;
    }
  }
  return true;
}

bool Imx500Hal::GetNormalizationParameters(
    NormParam (*param)[NORM_DNN_CH_MAX]) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  for (uint32_t i = 0; i < DNN_NUM_MAX; i++) {
    for (uint32_t j = 0; j < NORM_DNN_CH_MAX; j++) {
      ES_API_ERROR_EXIT(esIMX500_LEV_GetNormalizationParameters(
          base_->device_, i, j, &param[i][j].norm_val, &param[i][j].norm_shift,
          &param[i][j].norm_clip_max, &param[i][j].norm_clip_min));
    }
  }
  return true;
}

bool Imx500Hal::GetYCMTRXValues(CustomNormalizationParam *param) noexcept {
  uint32 outValue;
  uint32 underbit_mask = 0x0000ffff;
  uint32 zero_value    = 0x00000000;
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_GetYCMTRXValues(
      base_->device_, ES_IMX500_DNN0_YCMTRX0, &outValue));
  param->m_inputTensorNorm_K00 = zero_value | (outValue >> 16);

  ES_API_ERROR_EXIT(esIMX500_GetYCMTRXValues(
      base_->device_, ES_IMX500_DNN0_YCMTRX1, &outValue));
  param->m_inputTensorNorm_K03 = underbit_mask & outValue;
  param->m_inputTensorNorm_K02 = zero_value | (outValue >> 16);
  ES_API_ERROR_EXIT(esIMX500_GetYCMTRXValues(
      base_->device_, ES_IMX500_DNN0_YCMTRX2, &outValue));
  param->m_inputTensorNorm_K11 = underbit_mask & outValue;
  ES_API_ERROR_EXIT(esIMX500_GetYCMTRXValues(
      base_->device_, ES_IMX500_DNN0_YCMTRX3, &outValue));
  param->m_inputTensorNorm_K13 = underbit_mask & outValue;

  ES_API_ERROR_EXIT(esIMX500_GetYCMTRXValues(
      base_->device_, ES_IMX500_DNN0_YCMTRX4, &outValue));
  param->m_inputTensorNorm_K20 = zero_value | (outValue >> 16);

  ES_API_ERROR_EXIT(esIMX500_GetYCMTRXValues(
      base_->device_, ES_IMX500_DNN0_YCMTRX5, &outValue));
  param->m_inputTensorNorm_K23 = underbit_mask & outValue;
  param->m_inputTensorNorm_K22 = zero_value | (outValue >> 16);

  ES_API_ERROR_EXIT(esIMX500_GetYCMTRXValues(
      base_->device_, ES_IMX500_DNN0_YCMTRX_Y_CLIP, &outValue));
  param->m_yClip = outValue;
  ES_API_ERROR_EXIT(esIMX500_GetYCMTRXValues(
      base_->device_, ES_IMX500_DNN0_YCMTRX_CB_CLIP, &outValue));
  param->m_cbClip = outValue;
  ES_API_ERROR_EXIT(esIMX500_GetYCMTRXValues(
      base_->device_, ES_IMX500_DNN0_YCMTRX_CR_CLIP, &outValue));
  param->m_crClip = outValue;
  bool isRGB      = true;
  if (isRGB == true) {
    param->m_inputTensorFormat = 2;
  } else {
    param->m_inputTensorFormat = 4;
  }
  return true;
}

bool Imx500Hal::ReloadNetworkWeights(const uint8_t *dewarp,
                                     size_t dewarp_size) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  return base_->ReloadNetworkWeights(dewarp, dewarp_size);
}

bool Imx500Hal::SetMode(uint8_t mode) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  return base_->SetMode(mode);
}

bool Imx500Hal::GetFrameRate(uint32_t *fps) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint8_t tmp_mode           = 0;
  uint8_t tmp_streaming_mode = 0;
  ES_API_ERROR_EXIT(
      esIMX500_GetMode(base_->device_, &tmp_mode, &tmp_streaming_mode, fps));
  return true;
}

bool Imx500Hal::GetRegister8bit(uint16_t reg_addr, uint8_t *value) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_ReadReg_8bit(base_->device_, reg_addr, value));
  return true;
}

bool Imx500Hal::SetRegister8bit(uint16_t reg_addr, uint8_t value) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_WriteReg_8bit(base_->device_, reg_addr, value));
  return true;
}

bool Imx500Hal::GetRegister16bit(uint16_t reg_addr, uint16_t *value) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_ReadReg_16bit(base_->device_, reg_addr, value));
  return true;
}

bool Imx500Hal::SetRegister16bit(uint16_t reg_addr, uint16_t value) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_WriteReg_16bit(base_->device_, reg_addr, value));
  return true;
}

bool Imx500Hal::GetRegister32bit(uint16_t reg_addr, uint32_t *value) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_ReadReg_32bit(base_->device_, reg_addr, value));
  return true;
}

bool Imx500Hal::SetRegister32bit(uint16_t reg_addr, uint32_t value) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_WriteReg_32bit(base_->device_, reg_addr, value));
  return true;
}

static uint16 s_temp_const_width = 0;
static uint16 s_temp_const_strt  = 0;

bool Imx500Hal::GetTemperature(int *value) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  if (s_temp_const_width == 0) {
    ES_API_ERROR_EXIT(esIMX500_GetTemperatureConstValue(
        base_->device_, &s_temp_const_width, &s_temp_const_strt));
  }
  if (s_temp_const_width != 0) {
    int sens_value = 0;
    ES_API_ERROR_EXIT(
        esIMX500_GetTemperatureSensorValue(base_->device_, &sens_value));
    *value =
        (int)(((sens_value - s_temp_const_strt) * 127) / s_temp_const_width -
              30);
    HAL_DBG_LOG("[IMX500_HAL] Temperature=%d", *value);
  } else {
    HAL_ERR_LOG(
        "[IMX500_HAL] Error: s_temp_const_width=%d, s_temp_const_strt=%d",
        s_temp_const_width, s_temp_const_strt);
    return false;
  }
  return true;
}

bool Imx500Hal::GetTemperatureEnable(bool *enable) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_GetTemperatureSensorEnable(base_->device_, enable));
  return true;
}

bool Imx500Hal::SetTemperatureEnable(bool enable) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_SetTemperatureSensorEnable(base_->device_, enable));
  return true;
}

bool Imx500Hal::SetDriveMode(uint32_t setting_mode, uint32_t fps) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  return base_->SetDriveMode(setting_mode, fps);
}

bool Imx500Hal::GetFwVersion(uint32_t *lo_ver, uint32_t *fw_ver,
                             uint8_t *device_id, uint16_t *key_gen) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_GetVersion(base_->device_, ES_IMX500_DD_LOADER_VERSION, lo_ver));
  ES_API_ERROR_EXIT(esIMX500_GetVersion(base_->device_,
                                        ES_IMX500_DD_MAIN_FW_VERSION, fw_ver));
  ES_API_ERROR_EXIT(esIMX500_GetDeviceID(base_->device_, device_id));
  ES_API_ERROR_EXIT(esIMX500_GetKeyGenerationNumber(base_->device_, key_gen));
  return true;
}

bool Imx500Hal::GetDnnModelVersion(uint32_t *converter_ver,
                                   uint32_t *network_id,
                                   uint16_t *network_ver) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_GetVersion(
      base_->device_, ES_IMX500_DD_CONVERTER_VERSION, converter_ver));
  ES_API_ERROR_EXIT(
      esIMX500_GetVersion(base_->device_, ES_IMX500_DD_NETWORK_ID, network_id));
  uint32_t tmp_network_ver = 0;
  ES_API_ERROR_EXIT(esIMX500_GetVersion(
      base_->device_, ES_IMX500_DD_MODEL_VERSION, &tmp_network_ver));
  *network_ver = (uint16_t)(tmp_network_ver >> 8);
  return true;
}

bool Imx500Hal::GetOutputCropSetting(uint16_t *width,
                                     uint16_t *height) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_GetOutputCropSetting(base_->device_, width, height));
  return true;
}

bool Imx500Hal::GetParameterHold(uint8_t *hold) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_GPH_FW_GetParamHold(base_->device_, hold));
  return true;
}

bool Imx500Hal::SetParameterHold(uint8_t hold) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_GPH_FW_SetParamHold(base_->device_, hold));
  return true;
}

bool Imx500Hal::GetDwpMode(uint8_t *mode) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_DWP_GetMode(base_->device_, mode));
  return true;
}

bool Imx500Hal::SetDwpMode(uint8_t mode) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_DWP_SetMode(base_->device_, mode));
  return true;
}

bool Imx500Hal::GetDwpCrop(uint16_t *hoffset, uint16_t *voffset,
                           uint16_t *hsize, uint16_t *vsize) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_DWP_GetScaling(base_->device_, hoffset, voffset, hsize, vsize));
  return true;
}

bool Imx500Hal::SetDwpCrop(uint16 hoffset, uint16 voffset, uint16 hsize,
                           uint16 vsize) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  return base_->SetDwpCrop(hoffset, voffset, hsize, vsize);
}

bool Imx500Hal::GetDwpOptValue(uint8_t *opt_value) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_DWP_GetOptValue(base_->device_, opt_value));
  return true;
}

bool Imx500Hal::SetDwpOptValue(uint8_t opt_value) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_DWP_SetOptValue(base_->device_, opt_value));
  return true;
}

bool Imx500Hal::GetRotation(uint8_t *angle) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_ROT_GetRotation(base_->device_, angle));
  return true;
}

bool Imx500Hal::SetRotation(uint8_t angle) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_ROT_SetRotation(base_->device_, angle));
  return true;
}

bool Imx500Hal::GetOrientation(bool *reverse_h, bool *reverse_v) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_GetImageOrientation(base_->device_, reverse_h, reverse_v));
  return true;
}

bool Imx500Hal::SetOrientation(bool reverse_h, bool reverse_v) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_SetImageOrientation(base_->device_, reverse_h, reverse_v));
  return true;
}

bool Imx500Hal::SetWdtNotification(int (*func)(void *),
                                   void *user_data) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_WDT_SetNotificationFunction(base_->device_, func, user_data));
  wdt_info_.func      = func;
  wdt_info_.user_data = user_data;
  return true;
}

bool Imx500Hal::GetExposureMode(uint8_t *isp_aemode) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_GetMode(base_->device_, isp_aemode));
  return true;
}

bool Imx500Hal::SetExposureMode(uint8_t isp_aemode) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_SetMode(base_->device_, isp_aemode));
  return true;
}

bool Imx500Hal::GetExposureMaxShutterLimitEnable(bool *enable) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint16 out_line_max;
  ES_API_ERROR_EXIT(
      esIMX500_AE_GetLineLimit(base_->device_, enable, &out_line_max));
  return true;
}

bool Imx500Hal::SetExposureMaxShutterLimitEnable(bool enable) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  bool out_enable;
  uint16 out_line_max;
  ES_API_ERROR_EXIT(
      esIMX500_AE_GetLineLimit(base_->device_, &out_enable, &out_line_max));
  ES_API_ERROR_EXIT(
      esIMX500_AE_SetLineLimit(base_->device_, enable, out_line_max));
  return true;
}

bool Imx500Hal::GetExposureMaxShutterLimit(uint16_t *line_max) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  bool out_enable;
  ES_API_ERROR_EXIT(
      esIMX500_AE_GetLineLimit(base_->device_, &out_enable, line_max));
  return true;
}

bool Imx500Hal::SetExposureMaxShutterLimit(uint16_t line_max) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  bool out_enable;
  uint16 out_line_max;
  ES_API_ERROR_EXIT(
      esIMX500_AE_GetLineLimit(base_->device_, &out_enable, &out_line_max));
  ES_API_ERROR_EXIT(
      esIMX500_AE_SetLineLimit(base_->device_, out_enable, line_max));
  return true;
}

bool Imx500Hal::GetExposureMinShutterLine(uint8_t *line_min) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_GetMinimumLine(base_->device_, line_min));
  return true;
}

bool Imx500Hal::SetExposureMinShutterLine(uint8_t line_min) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_SetMinimumLine(base_->device_, line_min));
  return true;
}

bool Imx500Hal::GetExposureAGCGain(uint8_t *agc_gain) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_GetAGCGain1Type1(base_->device_, agc_gain));
  return true;
}

bool Imx500Hal::SetExposureAGCGain(uint8_t agc_gain) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_SetAGCGain1Type1(base_->device_, agc_gain));
  return true;
}

bool Imx500Hal::GetAESpeed(uint8_t *ae_speed) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_GetConvergenceSpeed(base_->device_, ae_speed));
  return true;
}

bool Imx500Hal::SetAESpeed(uint8_t ae_speed) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_SetConvergenceSpeed(base_->device_, ae_speed));
  return true;
}

bool Imx500Hal::GetEVCompensationMode(int8_t *evsel) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint8_t out_p_gains[6], out_m_gains[6];
  ES_API_ERROR_EXIT(esIMX500_AE_GetEVCorrection(base_->device_, evsel,
                                                out_p_gains, out_m_gains));
  return true;
}

bool Imx500Hal::SetEVCompensationMode(int8_t evsel) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_AE_SetEVCorrection(base_->device_, evsel, NULL, NULL));
  return true;
}

bool Imx500Hal::GetEVCorrectionAmount(uint8_t *evsel_gain_p,
                                      uint8_t *evsel_gain_m) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  int8 out_value;
  ES_API_ERROR_EXIT(esIMX500_AE_GetEVCorrection(base_->device_, &out_value,
                                                evsel_gain_p, evsel_gain_m));
  return true;
}

bool Imx500Hal::SetEVCorrectionAmount(const uint8_t *evsel_gain_p,
                                      const uint8_t *evsel_gain_m) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  int8 out_value;
  uint8_t out_p_gains[6], out_m_gains[6];
  ES_API_ERROR_EXIT(esIMX500_AE_GetEVCorrection(base_->device_, &out_value,
                                                out_p_gains, out_m_gains));
  ES_API_ERROR_EXIT(esIMX500_AE_SetEVCorrection(base_->device_, out_value,
                                                evsel_gain_p, evsel_gain_m));
  return true;
}

bool Imx500Hal::GetExposureShutterPreset(uint16_t *shutter) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_AE_GetUserShutterSettting(base_->device_, shutter));
  return true;
}

bool Imx500Hal::SetExposureShutterPreset(uint16_t shutter) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_AE_SetUserShutterSettting(base_->device_, shutter));
  return true;
}

bool Imx500Hal::GetExposureGainMin(uint8_t *gain_min) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_GetAGCMin(base_->device_, gain_min));
  return true;
}

bool Imx500Hal::SetExposureGainMin(uint8_t gain_min) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_SetAGCMin(base_->device_, gain_min));
  return true;
}

bool Imx500Hal::GetExposureGainPreset(uint8_t *gain) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_GetUserAGCSetting(base_->device_, gain));
  return true;
}

bool Imx500Hal::SetExposureGainPreset(uint8_t gain) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_SetUserAGCSetting(base_->device_, gain));
  return true;
}

bool Imx500Hal::GetFlickerMode(uint8_t *flc_mode) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_GetFLCMode(base_->device_, flc_mode));
  return true;
}

bool Imx500Hal::SetFlickerMode(uint8_t flc_mode) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AE_SetFLCMode(base_->device_, flc_mode));
  return true;
}

bool Imx500Hal::GetWhiteBalanceMode(uint8_t *awb_mode) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AWB_GetMode(base_->device_, awb_mode));
  *awb_mode &= 0x0F;
  return true;
}

bool Imx500Hal::SetWhiteBalanceMode(uint8_t awb_mode) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  awb_mode &= 0x0F;
  uint8_t out_mode;
  ES_API_ERROR_EXIT(esIMX500_AWB_GetMode(base_->device_, &out_mode));
  awb_mode |= (out_mode & 0x30);
  ES_API_ERROR_EXIT(esIMX500_AWB_SetMode(base_->device_, awb_mode));
  return true;
}

bool Imx500Hal::GetWhiteBalancePreset(uint8_t index, uint16_t *user_r,
                                      uint16_t *user_b) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_AE_GetUserValues(base_->device_, index, user_r, user_b));
  return true;
}

bool Imx500Hal::SetWhiteBalancePreset(uint8_t index, uint16_t user_r,
                                      uint16_t user_b) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(
      esIMX500_AE_SetUserValues(base_->device_, index, user_r, user_b));
  return true;
}

bool Imx500Hal::GetWhiteBalanceGainStep(uint8_t *atw_gain) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AWB_GetGainStep(base_->device_, atw_gain));
  return true;
}

bool Imx500Hal::SetWhiteBalanceGainStep(uint8_t atw_gain) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AWB_SetGainStep(base_->device_, atw_gain));
  return true;
}

bool Imx500Hal::GetColorCorrectionEnable(bool *enable) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_CCM_GetEnable(base_->device_, enable));
  return true;
}

bool Imx500Hal::SetColorCorrectionEnable(bool enable) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_CCM_SetEnable(base_->device_, enable));
  return true;
}

bool Imx500Hal::GetColorCorrectionMatrix(uint16_t *matrix) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_CCM_GetMatrix(base_->device_, matrix));
  return true;
}

bool Imx500Hal::SetColorCorrectionMatrix(const uint16_t *matrix) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_CCM_SetMatrix(base_->device_, matrix));
  return true;
}

bool Imx500Hal::GetSaturationAdjustmentsHue(uint16_t *hue_coef_r,
                                            uint16_t *hue_coef_b) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint32_t huegain_coef[6] = {0};
  ES_API_ERROR_EXIT(
      esIMX500_HUE_GetSaturationAdjustments(base_->device_, huegain_coef));
  hue_coef_b[0] = (uint16_t)(huegain_coef[1] & 0x000001FF);
  hue_coef_b[1] = (uint16_t)((huegain_coef[1] >> 16) & 0x000001FF);
  hue_coef_b[2] = (uint16_t)(huegain_coef[2] & 0x000001FF);
  hue_coef_b[3] = (uint16_t)((huegain_coef[2] >> 16) & 0x000001FF);
  hue_coef_r[0] = (uint16_t)(huegain_coef[4] & 0x000001FF);
  hue_coef_r[1] = (uint16_t)((huegain_coef[4] >> 16) & 0x000001FF);
  hue_coef_r[2] = (uint16_t)(huegain_coef[5] & 0x000001FF);
  hue_coef_r[3] = (uint16_t)((huegain_coef[5] >> 16) & 0x000001FF);
  return true;
}

bool Imx500Hal::SetSaturationAdjustmentsHue(
    const uint16_t *hue_coef_r, const uint16_t *hue_coef_b) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint32_t huegain_coef[6] = {0};
  ES_API_ERROR_EXIT(
      esIMX500_HUE_GetSaturationAdjustments(base_->device_, huegain_coef));
  huegain_coef[1] = ((((uint32_t)hue_coef_b[1] << 16) & 0x01FF0000) |
                     ((uint32_t)hue_coef_b[0] & 0x000001FF));
  huegain_coef[2] = ((((uint32_t)hue_coef_b[3] << 16) & 0x01FF0000) |
                     ((uint32_t)hue_coef_b[2] & 0x000001FF));
  huegain_coef[4] = ((((uint32_t)hue_coef_r[1] << 16) & 0x01FF0000) |
                     ((uint32_t)hue_coef_r[0] & 0x000001FF));
  huegain_coef[5] = ((((uint32_t)hue_coef_r[3] << 16) & 0x01FF0000) |
                     ((uint32_t)hue_coef_r[2] & 0x000001FF));
  ES_API_ERROR_EXIT(
      esIMX500_HUE_SetSaturationAdjustments(base_->device_, huegain_coef));
  return true;
}

bool Imx500Hal::GetSaturationAdjustmentsGain(uint8_t *gain_coef_r,
                                             uint8_t *gain_coef_b) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint32_t huegain_coef[6] = {0};
  ES_API_ERROR_EXIT(
      esIMX500_HUE_GetSaturationAdjustments(base_->device_, huegain_coef));
  gain_coef_r[0] = (uint8_t)(huegain_coef[0] & 0x000000FF);
  gain_coef_r[1] = (uint8_t)((huegain_coef[0] >> 8) & 0x000000FF);
  gain_coef_r[2] = (uint8_t)((huegain_coef[0] >> 16) & 0x000000FF);
  gain_coef_r[3] = (uint8_t)((huegain_coef[0] >> 24) & 0x000000FF);
  gain_coef_b[0] = (uint8_t)(huegain_coef[3] & 0x000000FF);
  gain_coef_b[1] = (uint8_t)((huegain_coef[3] >> 8) & 0x000000FF);
  gain_coef_b[2] = (uint8_t)((huegain_coef[3] >> 16) & 0x000000FF);
  gain_coef_b[3] = (uint8_t)((huegain_coef[3] >> 24) & 0x000000FF);
  return true;
}

bool Imx500Hal::SetSaturationAdjustmentsGain(
    const uint8_t *gain_coef_r, const uint8_t *gain_coef_b) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint32_t huegain_coef[6] = {0};
  ES_API_ERROR_EXIT(
      esIMX500_HUE_GetSaturationAdjustments(base_->device_, huegain_coef));
  huegain_coef[0] = ((((uint32_t)gain_coef_r[3] << 24) & 0xFF000000) |
                     (((uint32_t)gain_coef_r[2] << 16) & 0x00FF0000) |
                     (((uint32_t)gain_coef_r[1] << 8) & 0x0000FF00) |
                     ((uint32_t)gain_coef_r[0] & 0x000000FF));

  huegain_coef[3] = ((((uint32_t)gain_coef_b[3] << 24) & 0xFF000000) |
                     (((uint32_t)gain_coef_b[2] << 16) & 0x00FF0000) |
                     (((uint32_t)gain_coef_b[1] << 8) & 0x0000FF00) |
                     ((uint32_t)gain_coef_b[0] & 0x000000FF));
  ES_API_ERROR_EXIT(
      esIMX500_HUE_SetSaturationAdjustments(base_->device_, huegain_coef));
  return true;
}

bool Imx500Hal::GetGammaKnotPoint(uint16_t *knot_point) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint32_t gmc_knotpoint[66] = {0};
  ES_API_ERROR_EXIT(esIMX500_GMC_GetKnotPoints(base_->device_, gmc_knotpoint));
  int cnt    = 0;
  int subcnt = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 21; j++) {
      knot_point[subcnt++] = (uint16_t)(gmc_knotpoint[cnt] & 0x000001FF);
      knot_point[subcnt++] =
          (uint16_t)((gmc_knotpoint[cnt] >> 16) & 0x000001FF);
      cnt++;
    }
    knot_point[subcnt++] = (uint16_t)(gmc_knotpoint[cnt] & 0x000001FF);
    cnt++;
  }
  return true;
}

bool Imx500Hal::SetGammaKnotPoint(const uint16_t *knot_point) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint32_t gmc_knotpoint[66] = {0};
  int cnt                    = 0;
  int subcnt                 = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 21; j++) {
      gmc_knotpoint[cnt] = ((uint32_t)knot_point[subcnt++] & 0x000001FF);
      gmc_knotpoint[cnt] |=
          (((uint32_t)knot_point[subcnt++] << 16) & 0x01FF0000);
      cnt++;
    }
    gmc_knotpoint[cnt] = ((uint32_t)knot_point[subcnt++] & 0x000001FF);
    cnt++;
  }
  ES_API_ERROR_EXIT(esIMX500_GMC_SetKnotPoints(base_->device_, gmc_knotpoint));
  return true;
}

bool Imx500Hal::GetShadingCorrectionIspEnable(bool *enable) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_LSC_GetEnable(base_->device_, enable));
  return true;
}

bool Imx500Hal::SetShadingCorrectionIspEnable(bool enable) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_LSC_SetEnable(base_->device_, enable));
  return true;
}

bool Imx500Hal::GetShadingCorrectionIspKnotPoint(
    uint16_t *knot_point) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint16_t lsc_knotpoint_r[192];
  uint16_t lsc_knotpoint_gr[192];
  uint16_t lsc_knotpoint_gb[192];
  uint16_t lsc_knotpoint_b[192];
  ES_API_ERROR_EXIT(esIMX500_LSC_GetKnotPointData(
      base_->device_, lsc_knotpoint_r, lsc_knotpoint_gr, lsc_knotpoint_gb,
      lsc_knotpoint_b));
  for (int i = 0; i < 192; i++) {
    knot_point[2 * i]       = lsc_knotpoint_r[i];
    knot_point[2 * i + 1]   = lsc_knotpoint_gr[i];
    knot_point[2 * i + 384] = lsc_knotpoint_gb[i];
    knot_point[2 * i + 385] = lsc_knotpoint_b[i];
  }
  return true;
}

bool Imx500Hal::SetShadingCorrectionIspKnotPoint(
    const uint16_t *knot_point) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint16_t lsc_knotpoint_r[192];
  uint16_t lsc_knotpoint_gr[192];
  uint16_t lsc_knotpoint_gb[192];
  uint16_t lsc_knotpoint_b[192];
  for (int i = 0; i < 192; i++) {
    lsc_knotpoint_r[i]  = knot_point[2 * i];
    lsc_knotpoint_gr[i] = knot_point[2 * i + 1];
    lsc_knotpoint_gb[i] = knot_point[2 * i + 384];
    lsc_knotpoint_b[i]  = knot_point[2 * i + 385];
  }
  ES_API_ERROR_EXIT(esIMX500_LSC_SetKnotPointData(
      base_->device_, lsc_knotpoint_r, lsc_knotpoint_gr, lsc_knotpoint_gb,
      lsc_knotpoint_b));
  ES_API_ERROR_EXIT(esIMX500_LSC_ReflectKnotPointData(base_->device_));
  return true;
}

bool Imx500Hal::GetPreWhiteBalanceGain(uint16_t *pre_wb_gain) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AWB_Get3200KGains(base_->device_, &pre_wb_gain[0],
                                               &pre_wb_gain[1]));
  return true;
}

bool Imx500Hal::SetPreWhiteBalanceGain(const uint16_t *pre_wb_gain) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AWB_Set3200KGains(base_->device_, pre_wb_gain[0],
                                               pre_wb_gain[1]));
  return true;
}

bool Imx500Hal::GetPreWhiteBalanceNorm(uint16_t *pre_wb_norm) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AWB_Get5800KFactors(
      base_->device_, &pre_wb_norm[0], &pre_wb_norm[1]));
  return true;
}

bool Imx500Hal::SetPreWhiteBalanceNorm(const uint16_t *pre_wb_norm) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_AWB_Set5800KFactors(base_->device_, pre_wb_norm[0],
                                                 pre_wb_norm[1]));
  return true;
}

bool Imx500Hal::GetShadingCorrectionRawEnable(bool *enable) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_PRE_LSC_GetEnable(base_->device_, enable));
  return true;
}

bool Imx500Hal::SetShadingCorrectionRawEnable(bool enable) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_PRE_LSC_SetEnable(base_->device_, enable));
  return true;
}

bool Imx500Hal::GetShadingCorrectionRawKnotPoint(
    uint16_t *knot_point) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint16_t lsc_raw_r[48];
  uint16_t lsc_raw_gr[48];
  uint16_t lsc_raw_gb[48];
  uint16_t lsc_raw_b[48];
  ES_API_ERROR_EXIT(esIMX500_PRE_LSC_GetKnotTable(
      base_->device_, 0, lsc_raw_r, lsc_raw_gr, lsc_raw_gb, lsc_raw_b));
  for (int i = 0; i < 48; i++) {
    knot_point[i]       = lsc_raw_r[i];
    knot_point[i + 48]  = lsc_raw_gr[i];
    knot_point[i + 96]  = lsc_raw_gb[i];
    knot_point[i + 144] = lsc_raw_b[i];
  }
  return true;
}

bool Imx500Hal::SetShadingCorrectionRawKnotPoint(
    const uint16_t *knot_point) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint16_t lsc_raw_r[48];
  uint16_t lsc_raw_gr[48];
  uint16_t lsc_raw_gb[48];
  uint16_t lsc_raw_b[48];
  for (int i = 0; i < 48; i++) {
    lsc_raw_r[i]  = knot_point[i];
    lsc_raw_gr[i] = knot_point[i + 48];
    lsc_raw_gb[i] = knot_point[i + 96];
    lsc_raw_b[i]  = knot_point[i + 144];
  }
  ES_API_ERROR_EXIT(esIMX500_PRE_LSC_SetKnotTable(
      base_->device_, 0, lsc_raw_r, lsc_raw_gr, lsc_raw_gb, lsc_raw_b));
  return true;
}

bool Imx500Hal::GetAEShutterTime(uint32_t *shutter_time) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint16_t apout_again, apout_dgain;
  uint8_t apout_pga;
  ES_API_ERROR_EXIT(esIMX500_AE_GetSetting(
      base_->device_, shutter_time, &apout_again, &apout_dgain, &apout_pga));
  return true;
}

bool Imx500Hal::GetAEAnalogGain(uint16_t *analog_gain) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint32_t apout_shutter;
  uint16_t apout_dgain;
  uint8_t apout_pga;
  ES_API_ERROR_EXIT(esIMX500_AE_GetSetting(
      base_->device_, &apout_shutter, analog_gain, &apout_dgain, &apout_pga));
  return true;
}

bool Imx500Hal::GetAEDigitalGain(uint16_t *digital_gain) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint32_t apout_shutter;
  uint16_t apout_again;
  uint8_t apout_pga;
  ES_API_ERROR_EXIT(esIMX500_AE_GetSetting(
      base_->device_, &apout_shutter, &apout_again, digital_gain, &apout_pga));
  return true;
}

bool Imx500Hal::GetAEDigitalAGC(uint8_t *pga_gain) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint32_t apout_shutter;
  uint16_t apout_again, apout_dgain;
  ES_API_ERROR_EXIT(esIMX500_AE_GetSetting(
      base_->device_, &apout_shutter, &apout_again, &apout_dgain, pga_gain));
  return true;
}

bool Imx500Hal::GetWhiteBalanceGainR(uint16_t *gain_r,
                                     uint16_t *gain_gr) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint16 out_gb, out_b;
  ES_API_ERROR_EXIT(
      esIMX500_AWB_Get(base_->device_, gain_r, gain_gr, &out_gb, &out_b));
  return true;
}

bool Imx500Hal::GetWhiteBalanceGainB(uint16_t *gain_gb,
                                     uint16_t *gain_b) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint16 out_r, out_gr;
  ES_API_ERROR_EXIT(
      esIMX500_AWB_Get(base_->device_, &out_r, &out_gr, gain_gb, gain_b));
  return true;
}

bool Imx500Hal::GetSensorTimePerH(uint32_t *time_per_h) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  ES_API_ERROR_EXIT(esIMX500_GetSensor1H(base_->device_, time_per_h));
  return true;
}

bool Imx500Hal::GetSensorTimePerFrame(uint32_t *time_per_frame) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);
  uint32_t out_fps;
  uint8_t out_mode, out_streaming_mode;
  ES_API_ERROR_EXIT(esIMX500_GetMode(base_->device_, &out_mode,
                                     &out_streaming_mode, &out_fps));
  if (out_fps == 0) {
    *time_per_frame = 0;
  } else {
    *time_per_frame = 100000000 / out_fps;
  }
  return true;
}

void Imx500Hal::SpiReceiveCallback(void* data, size_t size, void* arg) {
  Imx500Hal *imx500 = reinterpret_cast<Imx500Hal*>(arg);

  imx500->spi_resume_val_ = (imx500->spi_resume_val_ + 1) % 2; // 0 or 1
  ES_API_ERROR ret = esIMX500_SPI_M_SetResumeTransferSettings(
              imx500->base_->device_, imx500->spi_resume_val_ + 1);
  if (ret != ES_SUCCESS) {
    HAL_ERR_LOG("Failed to esIMX500_SPI_M_SetResumeTransferSettings:%d", ret);
  }
  return;
}

bool Imx500Hal::GetFrame(size_t size, void *dst) noexcept {
  std::lock_guard<std::mutex> lock(base_->mutex_);

  /* set SPI transfer method One-time: 1-255 */
  spi_trans_method_val_ = (spi_trans_method_val_ + 1) & 0xFF;
  if (spi_trans_method_val_ == 0) {
    spi_trans_method_val_ = 1;
  }
  ES_API_ERROR_EXIT(esIMX500_SPI_M_SetTransferSettings(base_->device_,
                                                    1, spi_trans_method_val_));

  if (USE_IMX500_HANDSHAKE) {
    spi_resume_val_ = (spi_resume_val_ + 1) % 2;  // 0 or 1
    ES_API_ERROR_EXIT(esIMX500_SPI_M_SetResumeTransferSettings(
                                        base_->device_, spi_resume_val_ + 1));

    ES_API_ERROR_EXIT(
      esIMX500_SPI_M_SetCallback(
        base_->device_, SpiReceiveCallback, reinterpret_cast<void*>(this))
    );
  }
  ES_API_ERROR_EXIT(esIMX500_SPI_M_ReceiveDNNData(base_->device_, &size, dst));
  return true;
}

Imx500Hal::SPIDnnMode Imx500Hal::GetSPIDnnMode(void) noexcept {
  return s_spi_dnn_mode;
}

void Imx500Hal::SetSPIDnnMode(Imx500Hal::SPIDnnMode spi_dnn_mode) noexcept {
  HAL_INF_LOG("[IMX500_HAL] %s:%d", __func__, spi_dnn_mode);
  s_spi_dnn_mode = spi_dnn_mode;
}
std::unique_ptr<Imx500Hal> Imx500Hal::GetInstance() noexcept {
  try {
    auto impl       = std::make_unique<Imx500Hal>();
    impl->base_     = Imx500HalBase::GetInstanceInImageOnlyMode();
    impl->wdt_info_ = Imx500Hal::WdtNotificationSettingsInfo{};
    if (impl->base_) {
      return impl;
    }
    return nullptr;
  } catch (...) {
    return nullptr;
  }
}
