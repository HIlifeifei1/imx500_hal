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

#include <memory>

class Imx500HalBase;

class Imx500Hal {
 public:
  Imx500Hal();

  ~Imx500Hal() noexcept;

#define USE_IMX500_HANDSHAKE (1)
#define DNN_NUM_MAX          (3)
#define NORM_DNN_CH_MAX      (3)
  struct NormParam {
    uint16_t norm_val;
    uint8_t norm_shift;
    uint8_t reserved;
    uint16_t norm_clip_max;
    uint16_t norm_clip_min;
  };
  struct CustomNormalizationParam {
    uint16_t m_inputTensorFormat;
    uint16_t m_inputTensorNorm_K00;
    uint16_t m_inputTensorNorm_K02;
    uint16_t m_inputTensorNorm_K03;
    uint16_t m_inputTensorNorm_K11;
    uint16_t m_inputTensorNorm_K13;
    uint16_t m_inputTensorNorm_K20;
    uint16_t m_inputTensorNorm_K22;
    uint16_t m_inputTensorNorm_K23;
    uint16_t m_inputTensorNorm_YAdd;
    uint8_t m_inputTensorNorm_YGain;
    uint32_t m_yClip;
    uint32_t m_cbClip;
    uint32_t m_crClip;
  };
  enum E_DNN_INPUT_FORMAT {
    E_DNN_INPUT_FORMAT_RGB,
    E_DNN_INPUT_FORMAT_Y,
    E_DNN_INPUT_FORMAT_YUV444,
    E_DNN_INPUT_FORMAT_YUV420,
    E_DNN_INPUT_FORMAT_BGR,
    E_DNN_INPUT_FORMAT_MAX
  };
  struct InputFormatParam {
    E_DNN_INPUT_FORMAT m_dnnInputFormat;
  };
  typedef enum {
    SPIDnnModeDisable,
    SPIDnnModeInputOnly,
    SPIDnnModeOutputOnly,
    SPIDnnModeInOut
  } SPIDnnMode;
  bool LoadFirmware(const uint8_t *loader, size_t loader_size,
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
  bool GetDnnInputFormat(InputFormatParam param[NORM_DNN_CH_MAX]) noexcept;
  bool GetNormalizationParameters(NormParam (*param)[NORM_DNN_CH_MAX]) noexcept;
  bool GetYCMTRXValues(CustomNormalizationParam *param) noexcept;
  bool SetMode(uint8_t mode) noexcept;
  bool GetFrameRate(uint32_t *fps) noexcept;
  bool GetRegister8bit(uint16_t reg_addr, uint8_t *value) noexcept;
  bool SetRegister8bit(uint16_t reg_addr, uint8_t value) noexcept;
  bool GetRegister16bit(uint16_t reg_addr, uint16_t *value) noexcept;
  bool SetRegister16bit(uint16_t reg_addr, uint16_t value) noexcept;
  bool GetRegister32bit(uint16_t reg_addr, uint32_t *value) noexcept;
  bool SetRegister32bit(uint16_t reg_addr, uint32_t value) noexcept;
  bool GetTemperature(int *value) noexcept;
  bool GetTemperatureEnable(bool *enable) noexcept;
  bool SetTemperatureEnable(bool enable) noexcept;
  bool SetDriveMode(uint32_t setting_mode, uint32_t fps) noexcept;
  bool GetFwVersion(uint32_t *lo_ver, uint32_t *fw_ver, uint8_t *device_id,
                    uint16_t *key_gen) noexcept;
  bool GetDnnModelVersion(uint32_t *converter_ver, uint32_t *network_id,
                          uint16_t *network_ver) noexcept;
  bool GetOutputCropSetting(uint16_t *width, uint16_t *height) noexcept;
  bool GetParameterHold(uint8_t *hold) noexcept;
  bool SetParameterHold(uint8_t hold) noexcept;
  bool ReloadNetworkWeights(const uint8_t *dewarp, size_t dewarp_size) noexcept;
  bool GetDwpMode(uint8_t *mode) noexcept;
  bool SetDwpMode(uint8_t mode) noexcept;
  bool GetDwpCrop(uint16_t *hoffset, uint16_t *voffset, uint16_t *hsize,
                  uint16_t *vsize) noexcept;
  bool SetDwpCrop(uint16_t hoffset, uint16_t voffset, uint16_t hsize,
                  uint16_t vsize) noexcept;
  bool GetDwpOptValue(uint8_t *opt_value) noexcept;
  bool SetDwpOptValue(uint8_t opt_value) noexcept;
  bool GetRotation(uint8_t *angle) noexcept;
  bool SetRotation(uint8_t angle) noexcept;
  bool GetOrientation(bool *reverse_h, bool *reverse_v) noexcept;
  bool SetOrientation(bool reverse_h, bool reverse_v) noexcept;
  bool SetWdtNotification(int (*func)(void *), void *user_data) noexcept;

  bool GetExposureMode(uint8_t *isp_aemode) noexcept;
  bool SetExposureMode(uint8_t isp_aemode) noexcept;
  bool GetExposureMaxShutterLimitEnable(bool *enable) noexcept;
  bool SetExposureMaxShutterLimitEnable(bool enable) noexcept;
  bool GetExposureMaxShutterLimit(uint16_t *line_max) noexcept;
  bool SetExposureMaxShutterLimit(uint16_t line_max) noexcept;
  bool GetExposureMinShutterLine(uint8_t *line_min) noexcept;
  bool SetExposureMinShutterLine(uint8_t line_min) noexcept;
  bool GetExposureAGCGain(uint8_t *agc_gain) noexcept;
  bool SetExposureAGCGain(uint8_t agc_gain) noexcept;
  bool GetAESpeed(uint8_t *ae_speed) noexcept;
  bool SetAESpeed(uint8_t ae_speed) noexcept;
  bool GetEVCompensationMode(int8_t *evsel) noexcept;
  bool SetEVCompensationMode(int8_t evsel) noexcept;
  bool GetEVCorrectionAmount(uint8_t *evsel_gain_p,
                             uint8_t *evsel_gain_m) noexcept;
  bool SetEVCorrectionAmount(const uint8_t *evsel_gain_p,
                             const uint8_t *evsel_gain_m) noexcept;
  bool GetExposureShutterPreset(uint16_t *shutter) noexcept;
  bool SetExposureShutterPreset(uint16_t shutter) noexcept;
  bool GetExposureGainMin(uint8_t *gain_min) noexcept;
  bool SetExposureGainMin(uint8_t gain_min) noexcept;
  bool GetExposureGainPreset(uint8_t *gain) noexcept;
  bool SetExposureGainPreset(uint8_t gain) noexcept;
  bool GetFlickerMode(uint8_t *flc_mode) noexcept;
  bool SetFlickerMode(uint8_t flc_mode) noexcept;
  bool GetWhiteBalanceMode(uint8_t *awb_mode) noexcept;
  bool SetWhiteBalanceMode(uint8_t awb_mode) noexcept;
  bool GetWhiteBalancePreset(uint8_t index, uint16_t *user_r,
                             uint16_t *user_b) noexcept;
  bool SetWhiteBalancePreset(uint8_t index, uint16_t user_r,
                             uint16_t user_b) noexcept;
  bool GetWhiteBalanceGainStep(uint8_t *atw_gain) noexcept;
  bool SetWhiteBalanceGainStep(uint8_t atw_gain) noexcept;
  bool GetColorCorrectionEnable(bool *enable) noexcept;
  bool SetColorCorrectionEnable(bool enable) noexcept;
  bool GetColorCorrectionMatrix(uint16_t *matrix) noexcept;
  bool SetColorCorrectionMatrix(const uint16_t *matrix) noexcept;
  bool GetSaturationAdjustmentsHue(uint16_t *hue_coef_r,
                                   uint16_t *hue_coef_b) noexcept;
  bool SetSaturationAdjustmentsHue(const uint16_t *hue_coef_r,
                                   const uint16_t *hue_coef_b) noexcept;
  bool GetSaturationAdjustmentsGain(uint8_t *gain_coef_r,
                                    uint8_t *gain_coef_b) noexcept;
  bool SetSaturationAdjustmentsGain(const uint8_t *gain_coef_r,
                                    const uint8_t *gain_coef_b) noexcept;
  bool GetGammaKnotPoint(uint16_t *knot_point) noexcept;
  bool SetGammaKnotPoint(const uint16_t *knot_point) noexcept;
  bool GetShadingCorrectionIspEnable(bool *enable) noexcept;
  bool SetShadingCorrectionIspEnable(bool enable) noexcept;
  bool GetShadingCorrectionIspKnotPoint(uint16_t *knot_point) noexcept;
  bool SetShadingCorrectionIspKnotPoint(const uint16_t *knot_point) noexcept;
  bool GetPreWhiteBalanceGain(uint16_t *pre_wb_gain) noexcept;
  bool SetPreWhiteBalanceGain(const uint16_t *pre_wb_gain) noexcept;
  bool GetPreWhiteBalanceNorm(uint16_t *pre_wb_norm) noexcept;
  bool SetPreWhiteBalanceNorm(const uint16_t *pre_wb_norm) noexcept;
  bool GetShadingCorrectionRawEnable(bool *enable) noexcept;
  bool SetShadingCorrectionRawEnable(bool enable) noexcept;
  bool GetShadingCorrectionRawKnotPoint(uint16_t *knot_point) noexcept;
  bool SetShadingCorrectionRawKnotPoint(const uint16_t *knot_point) noexcept;

  bool GetAEShutterTime(uint32_t *shutter_time) noexcept;
  bool GetAEAnalogGain(uint16_t *analog_gain) noexcept;
  bool GetAEDigitalGain(uint16_t *digital_gain) noexcept;
  bool GetAEDigitalAGC(uint8_t *pga_gain) noexcept;
  bool GetWhiteBalanceGainR(uint16_t *gain_r, uint16_t *gain_gr) noexcept;
  bool GetWhiteBalanceGainB(uint16_t *gain_gb, uint16_t *gain_b) noexcept;
  bool GetSensorTimePerH(uint32_t *time_per_h) noexcept;
  bool GetSensorTimePerFrame(uint32_t *time_per_frame) noexcept;
  bool GetFrame(size_t size, void *dst) noexcept;
  SPIDnnMode GetSPIDnnMode(void) noexcept;
  void SetSPIDnnMode(SPIDnnMode spi_dnn_mode) noexcept;

  static std::unique_ptr<Imx500Hal> GetInstance() noexcept;

 private:
  std::shared_ptr<Imx500HalBase> base_;
  uint8_t spi_trans_method_val_;
  uint8_t spi_resume_val_;
  static void SpiReceiveCallback(void *data, size_t size, void *arg);

  struct WdtNotificationSettingsInfo {
    int (*func)(void *);
    void *user_data;
  } wdt_info_;
};
