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
  \file     es_imx500.h
  \version  1.0.0
  \brief    IMX500 control functions (Device Control Interface: IMX500 specific)
*/

#ifndef E_SDK_IMX500_H_
#define E_SDK_IMX500_H_
#ifdef __cplusplus
extern "C" {
#endif

// Includes --------------------------------------------------------------------
#include "es_device.h"

// Macros ----------------------------------------------------------------------
/**
 * \b ES_DEVICE_IMX500_ID represents the eSDK internal ID for IMX500
 */
#define ES_DEVICE_IMX500_ID 0x100001F4

/**
 * \b ES_IMX500_DEVICE_ID_LEN represents the length of the Device ID
 * which can be access through esIMX500_GetDeviceID()/esIMX500_SetDeviceID()
 */
#define ES_IMX500_DEVICE_ID_LEN 16

#define ES_IMX500_MODULE_DEFAULT_INCK 0

#define ES_IMX500_PRE_LSC_TABLE_NUM 48

#define ES_IMX500_MODE_STANDBY            0
#define ES_IMX500_MODE_STREAMING          1
#define ES_IMX500_ST_MODE_DNN_DISABLE     0
#define ES_IMX500_ST_MODE_DNN_ENABLE      4
#define ES_IMX500_SPI_MAX_TRANSFER_UNIT   (1024 * 1024)
#define ES_IMX500_ISP_LSCKNOT_NUM         192
#define ES_IMX500_ISP_EV_GAIN_NUM         6
#define ES_IMX500_ISP_LMTX_VAL_NUM        6
#define ES_IMX500_ISP_GMC_UINT32_NUM      66
#define ES_IMX500_ISP_HUE_UINT32_NUM      6
#define ES_IMX500_ISP_YGAMMA_UINT32_NUM   5
#define ES_IMX500_ISP_PL_YCMTX_UINT32_NUM 6

#define ES_IMX500_OTP_PAGE_NUM  14
#define ES_IMX500_OTP_PAGE_SIZE 64

// Enums -----------------------------------------------------------------------
/**
 * This enum is used to set or get each version in IMX500
 */
typedef enum {
  ES_IMX500_DD_VERSION_UNKNOWN = 0, /*!< UNKNOWN */
  //
  ES_IMX500_DD_LOADER_VERSION,     /*!< Loader version */
  ES_IMX500_DD_SCPU_FW_VERSION,    /*!< SCPU FW version */
  ES_IMX500_DD_DCPU_FW_VERSION,    /*!< DCPU FW version */
  ES_IMX500_DD_CRAM_PARAM_VERSION, /*!< CRAM initial parameter version */
  ES_IMX500_DD_DWP_CP_VERSION,     /*!< Dewarp control point version */
  ES_IMX500_DD_NETWORK_ID, /*!< Network ID ※Currently loaded Network identifier
                              hash */
  ES_IMX500_DD_CONVERTER_VERSION,  /*!< Converter version ※Currently loaded */
  ES_IMX500_DD_AP_PARAMS_REVISION, /*!< AP Params revision ※Currently loaded */
  ES_IMX500_DD_DNN_PARAMS_REVISION, /*!< DNN Params revision ※Currently loaded
                                     */
  ES_IMX500_DD_CFG_BLOB1_REVISION, /*!< CFG Blob1 revision ※Currently loaded */
  ES_IMX500_DD_CFG_BLOB2_REVISION, /*!< CFG Blob2 revision ※Currently loaded */
  ES_IMX500_DD_SDSP_A_REVISION,    /*!< SDSP-A revision ※Currently loaded */
  ES_IMX500_DD_SDSP_C_REVISION,    /*!< SDSP-C revision ※Currently loaded */
  ES_IMX500_DD_NETWORK_WEIGHTS_REVISION, /*!< Network Weights revision
                                            ※Currently loaded */
  ES_IMX500_DD_MODEL_VERSION,  /*!< Model version ※Currently loaded */
  ES_IMX500_DD_MAIN_FW_VERSION /*!< MAIN FW version */
} ES_IMX500_VERSION_TYPE;

typedef enum {
  ES_IMX500_YCMTRX_UNKNOWN = 0, /*!< UNKNOWN */
  //
  ES_IMX500_DNN0_YCMTRX0,        /*!< DNN0_YCMTRX0_K00 */
  ES_IMX500_DNN0_YCMTRX1,        /*!< DNN0_YCMTRX1_K03 */
  ES_IMX500_DNN0_YCMTRX2,        /*!< DNN0_YCMTRX2_K11 */
  ES_IMX500_DNN0_YCMTRX3,        /*!< DNN0_YCMTRX3_K13 */
  ES_IMX500_DNN0_YCMTRX4,        /*!< DNN0_YCMTRX4_K20 */
  ES_IMX500_DNN0_YCMTRX5,        /*!< DNN0_YCMTRX5_K22 */
  ES_IMX500_DNN0_YCMTRX_Y_CLIP,  /*!< DNN_DNN0_YCMTRX_Y_CLIP */
  ES_IMX500_DNN0_YCMTRX_CB_CLIP, /*!< DNN_DNN0_YCMTRX_CB_CLIP */
  ES_IMX500_DNN0_YCMTRX_CR_CLIP, /*!< DNN_DNN0_YCMTRX_CR_CLIP */
  ES_IMX500_DNN0_NORM_YM_CLIP,   /*!< DNN_DNN0_NORM_YM_CLIP */
  ES_IMX500_DNN0_NORM_CB_CLIP,   /*!< DNN_DNN0_NORM_CB_CLIP */
  ES_IMX500_DNN0_NORM_CR_CLIP    /*!< DNN_DNN0_NORM_CR_CLIP */
} ES_IMX500_YCMTRX;

/**
 * This enum represents the index of preset ISP settings
 */
typedef enum {
  ES_IMX500_ISP_SETTING_UNKNOWN = 0, /*!< UNKNOWN */
  //
  ES_IMX500_ISP_SETTING_DEFAULT, /*!< Default setting */
  //
  ES_IMX500_ISP_SETTING_FULL_RES =
      256, /*!< Full resolution 10bit with DNN processing enabled */
  ES_IMX500_ISP_SETTING_2_BINNING, /*!< 2 Binning (V:1/2, H:1/2) 10bit with DNN
                                      processing enabled */
  ES_IMX500_ISP_SETTING_SCALING, /*!< 1/2 Scaling (V:1/2, H:1/2) 10bit with DNN
                                    processing enabled */
  ES_IMX500_ISP_SETTING_CROP, /*!< 1/2 Crop at the center (Crop W*H = 2028*1520)
                                 10bit with DNN processing enabled */
  ES_IMX500_ISP_SETTING_SCALING_CROP, /*!< 3/4 Scaling and 67% Crop at the
                                         center (W*H = 2028*1520) 10bit with DNN
                                         processing enabled */
  //
  ES_IMX500_ISP_SETTING_FULL_RES_IMG_ONLY =
      512, /*!< Full resolution 10bit with Image only mode (No DNN processing)
            */
  ES_IMX500_ISP_SETTING_2_BINNING_IMG_ONLY, /*!< 2 Binning (V:1/2, H:1/2) 10bit
                                               with Image only mode (No DNN
                                               processing) */
  ES_IMX500_ISP_SETTING_SCALING_IMG_ONLY, /*!< 1/2 Scaling (V:1/2, H:1/2) 10bit
                                             with Image only mode (No DNN
                                             processing) */
  ES_IMX500_ISP_SETTING_CROP_IMG_ONLY, /*!< 1/2 Crop at the center (Crop W*H =
                                          2028*1520) 10bit with Image only mode
                                          (No DNN processing) */
  ES_IMX500_ISP_SETTING_SCALING_CROP_IMG_ONLY, /*!< 3/4 Scaling and 67% Crop at
                                                  the center (W*H = 2028*1520)
                                                  10bit with Image only mode (No
                                                  DNN processing) */

} ES_IMX500_ISP_SETTING;

// Functions -------------------------------------------------------------------
/**
 * \b esDeviceIsIMX500 checks whether the specified device handle is associated
 * with IMX500 or not.
 *
 * @param[in]     inDevice        Handle of the device
 * @return        Result code for the function. Returns ES_SUCCESS if the device
 * is IMX500
 */
ES_API_ERROR esDeviceIsIMX500(esDeviceHandle inDevice);

// Sensor general
/**
 * \b esIMX500_Init initializes IMX500
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inINCK          Frequency of the sensor INCK (0 means module's
 * default value)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Init(esDeviceHandle inDevice, uint32 inINCK);
// ES_API_ERROR esIMX500_H_Shading_Init(esDeviceHandle inDevice);
ES_API_ERROR esIMX500_H_Shading_Set_For_Binning(esDeviceHandle inDevice);
ES_API_ERROR esIMX500_H_Shading_Set_For_Other(esDeviceHandle inDevice);

/**
 * \b esIMX500_GetPLL retrieves PLL related settings
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outINCK         Frequency of the sensor INCK
 * @param[out]    outIVT_PREPLLCK_DIV   IVT_PREPLLCK_DIV
 * @param[out]    outIVT_PLL_MPY        IVT_PLL_MPY
 * @param[out]    outIOP_PREPLLCK_DIV   IOP_PREPLLCK_DIV
 * @param[out]    outIOP_PLL_MPY        IOP_PLL_MPY
 * @param[out]    outEXCK_FREQ          EXCK_FREQ
 * @param[out]    outIMAGING_ONLY_MODE  IMAGING_ONLY_MODE
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetPLL(esDeviceHandle inDevice, uint32 *outINCK,
                             uint8 *outIVT_PREPLLCK_DIV, uint16 *outIVT_PLL_MPY,
                             uint8 *outIOP_PREPLLCK_DIV, uint16 *outIOP_PLL_MPY,
                             uint16 *outEXCK_FREQ, uint8 *outIMAGING_ONLY_MODE);

/**
 * \b esIMX500_SetPLL retrieves PLL related settings
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inINCK          Frequency of the sensor INCK
 * @param[in]     inIVT_PREPLLCK_DIV    IVT_PREPLLCK_DIV
 * @param[in]     inIVT_PLL_MPY         IVT_PLL_MPY
 * @param[in]     inIOP_PREPLLCK_DIV    IOP_PREPLLCK_DIV
 * @param[in]     inIOP_PLL_MPY         IOP_PLL_MPY
 * @param[in]     inEXCK_FREQ           EXCK_FREQ
 * @param[in]     inIMAGING_ONLY_MODE   IMAGING_ONLY_MODE
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetPLL(esDeviceHandle inDevice, uint32 inINCK,
                             uint8 inIVT_PREPLLCK_DIV, uint16 inIVT_PLL_MPY,
                             uint8 inIOP_PREPLLCK_DIV, uint16 inIOP_PLL_MPY,
                             uint16 inEXCK_FREQ, uint8 inIMAGING_ONLY_MODE);

/**
 * \b esIMX500_GetBinning retrieves binning related settings
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 5-13 Normal capture mode settings (full and binning mode)
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outEnable         BINNING_MODE
 * @param[out]    outTypeH          BINNING_TYPE_H
 * @param[out]    outTypeV          BINNING_TYPE_V
 * @param[out]    outWeighting      BINNING_WEIGHTING
 * @param[out]    outPriorityH      BINNING_PRIORITY_H
 * @param[out]    outPriorityV      BINNING_PRIORITY_V
 * @param[out]    outTypeExtEN      BINNING_TYPE_EXT_EN
 * @param[out]    outTypeHExt       BINNING_TYPE_H_EXT
 * @param[out]    outAD8bitMode     AD_8BIT_MODE
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetBinning(esDeviceHandle inDevice, uint8 *outEnable,
                                 uint8 *outTypeH, uint8 *outTypeV,
                                 uint8 *outWeighting, uint8 *outPriorityH,
                                 uint8 *outPriorityV, uint8 *outTypeExtEN,
                                 uint8 *outTypeHExt, uint8 *outAD8bitMode);

/**
 * \b esIMX500_SetBinning sets binning related settings
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 5-13 Normal capture mode settings (full and binning mode)
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inEnable          BINNING_MODE
 * @param[in]     inTypeH           BINNING_TYPE_H
 * @param[in]     inTypeV           BINNING_TYPE_V
 * @param[in]     inWeighting       BINNING_WEIGHTING
 * @param[in]     inPriorityH       BINNING_PRIORITY_H
 * @param[in]     inPriorityV       BINNING_PRIORITY_V
 * @param[in]     inTypeExtEN       BINNING_TYPE_EXT_EN
 * @param[in]     inTypeHExt        BINNING_TYPE_H_EXT
 * @param[in]     inAD8bitMode      AD_8BIT_MODE
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetBinning(esDeviceHandle inDevice, uint8 inEnable,
                                 uint8 inTypeH, uint8 inTypeV,
                                 uint8 inWeighting, uint8 inPriorityH,
                                 uint8 inPriorityV, uint8 inTypeExtEN,
                                 uint8 inTypeHExt, uint8 inAD8bitMode);

/**
 * \b esIMX500_SetBinningSum sets the Sum setting register.
 *
 * @param[in]     inDevice             Handle of the device
 * @param[in]     inCudu               BINNING_CUDU
 * @param[in]     inDubeSumWeightMode  DUBE_SUM_WEIGHT_MODE
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetBinningSum(esDeviceHandle inDevice, uint8 inCudu,
                                    uint8 inDubeSumWeightMode);

/**
 * \b esIMX500_GetBinningWeighting retrieves the SUB_WEIGHTING (0x3250)
 * register.
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outEnableH        SUB_WEIGHTING Bit[1]
 * @param[out]    outEnableV        SUB_WEIGHTING Bit[0]
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetBinningWeighting(esDeviceHandle inDevice,
                                          bool *outEnableH, bool *outEnableV);

/**
 * \b esIMX500_SetBinningWeighting sets the SUB_WEIGHTING  (0x3250) register.
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inEnableH         SUB_WEIGHTING Bit[1]
 * @param[in]     inEnableV         SUB_WEIGHTING Bit[0]
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetBinningWeighting(esDeviceHandle inDevice,
                                          bool inEnableH, bool inEnableV);

/**
 * \b esIMX500_GetBinningParameters retrieves binning related parameters
 *
 * @param[in]     inDevice                  Handle of the device
 * @param[out]    out_HSUBBIN_EVN_VECTOR_2  HSUBBIN_EVN_VECTOR_2  (0xB34E)
 * @param[out]    out_HSUBBIN_ODD_VECTOR_2  HSUBBIN_ODD_VECTOR_2  (0xB351)
 * @param[out]    out_VGRAV_EVN_VECTOR_2    VGRAV_EVN_VECTOR_2    (0xB35C)
 * @param[out]    out_VGRAV_ODD_VECTOR_2    VGRAV_ODD_VECTOR_2    (0xB35E)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetBinningParameters(esDeviceHandle inDevice,
                                           uint8 *out_HSUBBIN_EVN_VECTOR_2,
                                           uint8 *out_HSUBBIN_ODD_VECTOR_2,
                                           uint8 *out_VGRAV_EVN_VECTOR_2,
                                           uint8 *out_VGRAV_ODD_VECTOR_2);

/**
 * \b esIMX500_GetBinningParameters retrieves binning related parameters
 *
 * @param[in]     inDevice                  Handle of the device
 * @param[in]     in_HSUBBIN_EVN_VECTOR_2   HSUBBIN_EVN_VECTOR_2  (0xB34E)
 * @param[in]     in_HSUBBIN_ODD_VECTOR_2   HSUBBIN_ODD_VECTOR_2  (0xB351)
 * @param[in]     in_VGRAV_EVN_VECTOR_2     VGRAV_EVN_VECTOR_2    (0xB35C)
 * @param[in]     in_VGRAV_ODD_VECTOR_2     VGRAV_ODD_VECTOR_2    (0xB35E)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetBinningParameters(esDeviceHandle inDevice,
                                           uint8 in_HSUBBIN_EVN_VECTOR_2,
                                           uint8 in_HSUBBIN_ODD_VECTOR_2,
                                           uint8 in_VGRAV_EVN_VECTOR_2,
                                           uint8 in_VGRAV_ODD_VECTOR_2);

/**
 * \b esIMX500_GetImageOrientation retrieves image rotation setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 4-4 Readout start position
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outReverseH       Image orientation for Horizontal direction
 * (false: normal, true: reverse) IMG_ORIENTATION_H
 * @param[out]    outReverseV       Image orientation for Vertical direction
 * (false: normal, true: reverse) IMG_ORIENTATION_V
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetImageOrientation(esDeviceHandle inDevice,
                                          bool *outReverseH, bool *outReverseV);

/**
 * \b esIMX500_SetImageOrientation sets image rotation setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 4-4 Readout start position
 *
 * Note: When using with libcamera, do not use this function.
 * Use the transform member variable of libcamera::CameraConfiguration
 * to set the image orientation instead. Otherwise changes in
 * the bayer patter orientation will not be handled properly
 * within Raspberry Pi's internal ISP.
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inReverseH        Image orientation for Horizontal direction
 * (false: normal, true: reverse) IMG_ORIENTATION_H
 * @param[in]     inReverseV        Image orientation for Vertical direction
 * (false: normal, true: reverse) IMG_ORIENTATION_V
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetImageOrientation(esDeviceHandle inDevice,
                                          bool inReverseH, bool inReverseV);

/**
 * \b esIMX500_GetFastStandbyControl retrieves FAST_STANDBY_CTL
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 7-7 Fast SW-standby related registers
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outControl        FAST_STANDBY_CTL
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetFastStandbyControl(esDeviceHandle inDevice,
                                            uint8 *outControl);

/**
 * \b esIMX500_SetDigitalCropSetting sets FAST_STANDBY_CTL
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 7-7 Fast SW-standby related registers
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inControl         FAST_STANDBY_CTL
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetFastStandbyControl(esDeviceHandle inDevice,
                                            uint8 inControl);

/**
 * \b esIMX500_GetScanMode retrieves SCAN_MODE
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 4-1 Imaging area determination registers
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outMode           SCAN_MODE
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetScanMode(esDeviceHandle inDevice, uint8 *outMode);

/**
 * \b esIMX500_SetDigitalCropSetting sets SCAN_MODE
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 4-1 Imaging area determination registers
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inMode            SCAN_MODE
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetScanMode(esDeviceHandle inDevice, uint8 inMode);

/**
 * \b esIMX500_GetDigitalCropSetting retrieves Analog crop setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 4-1 Imaging area determination registers
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outStartX         X_ADD_STA
 * @param[out]    outStartY         Y_ADD_STA
 * @param[out]    outEndX           X_ADD_END
 * @param[out]    outEndY           Y_ADD_END
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetAnalogCropSetting(esDeviceHandle inDevice,
                                           uint16 *outStartX, uint16 *outStartY,
                                           uint16 *outEndX, uint16 *outEndY);

/**
 * \b esIMX500_SetDigitalCropSetting sets Analog crop setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 4-1 Imaging area determination registers
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inStartX          X_ADD_STA
 * @param[in]     inStartY          Y_ADD_STA
 * @param[in]     inEndX            X_ADD_END
 * @param[in]     inEndY            Y_ADD_END
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetAnalogCropSetting(esDeviceHandle inDevice,
                                           uint16 inStartX, uint16 inStartY,
                                           uint16 inEndX, uint16 inEndY);

/**
 * \b esIMX500_GetWindowScanningSetting sets Window Scanning Mode setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 4-1 Imaging area determination registers
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outStartScanY     Y_ADD_STA_SCAN
 * @param[out]    outEndScanY       Y_ADD_END_SCAN
 * @param[out]    outStartReadY     Y_ADD_STA_READ
 * @param[out]    outEndReadY       Y_ADD_END_READ
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetWindowScanningSetting(esDeviceHandle inDevice,
                                               uint16 *outStartScanY,
                                               uint16 *outEndScanY,
                                               uint16 *outStartReadY,
                                               uint16 *outEndReadY);

/**
 * \b esIMX500_SetWindowScanningSetting sets Window Scanning Mode setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 4-1 Imaging area determination registers
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inStartScanY      Y_ADD_STA_SCAN
 * @param[in]     inEndScanY        Y_ADD_END_SCAN
 * @param[in]     inStartReadY      Y_ADD_STA_READ
 * @param[in]     inEndReadY        Y_ADD_END_READ
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetWindowScanningSetting(esDeviceHandle inDevice,
                                               uint16 inStartScanY,
                                               uint16 inEndScanY,
                                               uint16 inStartReadY,
                                               uint16 inEndReadY);

/**
 * \b esIMX500_GetDigitalCropSetting retrieves Digital crop setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 5-15 Digital crop setting
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outOffsetX        DIG_CROP_X_OFFSET
 * @param[out]    outOffsetY        DIG_CROP_Y_OFFSET
 * @param[out]    outCropWidth      DIG_CROP_IMAGE_WIDTH
 * @param[out]    outCropHeight     DIG_CROP_IMAGE_HEIGHT
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetDigitalCropSetting(esDeviceHandle inDevice,
                                            uint16 *outOffsetX,
                                            uint16 *outOffsetY,
                                            uint16 *outCropWidth,
                                            uint16 *outCropHeight);

/**
 * \b esIMX500_SetDigitalCropSetting sets Digital crop setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 5-15 Digital crop setting
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inOffsetX         DIG_CROP_X_OFFSET
 * @param[in]     inOffsetY         DIG_CROP_Y_OFFSET
 * @param[in]     inCropWidth       DIG_CROP_IMAGE_WIDTH
 * @param[in]     inCropHeight      DIG_CROP_IMAGE_HEIGHT
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetDigitalCropSetting(esDeviceHandle inDevice,
                                            uint16 inOffsetX, uint16 inOffsetY,
                                            uint16 inCropWidth,
                                            uint16 inCropHeight);

/**
 * \b esIMX500_GetOutputCropSetting retrieves output crop setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 5-17 Output crop setting
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outCropWidth      X_OUT_SIZE
 * @param[out]    outCropHeight     Y_OUT_SIZE
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetOutputCropSetting(esDeviceHandle inDevice,
                                           uint16 *outCropWidth,
                                           uint16 *outCropHeight);

/**
 * \b esIMX500_SetOutputCropSetting sets output crop setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 5-17 Output crop setting
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inCropWidth       X_OUT_SIZE
 * @param[in]     inCropHeight      Y_OUT_SIZE
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetOutputCropSetting(esDeviceHandle inDevice,
                                           uint16 inCropWidth,
                                           uint16 inCropHeight);

/**
 * \b esIMX500_GetScaleSetting retrieves scaling setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 5-16 Scaling related registers
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outMode           SCALE_MODE
 * @param[out]    outScaleFactor    SCALE_M
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetScaleSetting(esDeviceHandle inDevice, uint8 *outMode,
                                      uint16 *outScaleFactor);

/**
 * \b esIMX500_SetScaleSetting sets scaling setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 5-16 Scaling related registers
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inMode            SCALE_MODE
 * @param[in]     inScaleFactor     SCALE_M
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetScaleSetting(esDeviceHandle inDevice, uint8 inMode,
                                      uint16 inScaleFactor);

/**
 * \b esIMX500_GetScaleExtSetting retrieves scaling ex setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 5-16 Scaling related registers
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outMode           SCALE_MODE_EXT
 * @param[out]    outScaleFactor    SCALE_M_EXT
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetScaleExtSetting(esDeviceHandle inDevice,
                                         uint8 *outMode,
                                         uint16 *outScaleFactor);

/**
 * \b esIMX500_SetScaleExtSetting sets scaling ex setting
 * For detail, check IMX500_Software_Reference_Manual_v1.0.0.pdf
 * Table 5-16 Scaling related registers
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inMode            SCALE_MODE_EXT
 * @param[in]     inScaleFactor     SCALE_M_EXT
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetScaleExtSetting(esDeviceHandle inDevice, uint8 inMode,
                                         uint16 inScaleFactor);

/**
 * \b esIMX500_GetTemperatureSensorEnable retrieves Temperature Sensor
 * (Thermal meter) enable or disable setting (TEMP_SEN_CTL)
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outEnable         Temperature sensor enable/disable
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetTemperatureSensorEnable(esDeviceHandle inDevice,
                                                 bool *outEnable);

/**
 * \b esIMX500_SetTemperatureSensorEnable sets Temperature Sensor
 * (Thermal meter) enable or disable setting (TEMP_SEN_CTL)
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inEnable          Temperature sensor enable/disable
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetTemperatureSensorEnable(esDeviceHandle inDevice,
                                                 bool inEnable);

/**
 * \b esIMX500_GetTemperatureSensorValue retrieves Temperature Sensor
 * (Thermal meter) output (TEMP_SEN_OUT)
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outValue          Temperature sensor output (from -20C to 80C)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetTemperatureSensorValue(esDeviceHandle inDevice,
                                                int *outValue);

/**
 * \b esIMX500_GetTemperatureConstValue retrieves const value for calculating
 * temperature
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outWidth          Value of register TSIF_MEASR_WIDTH
 * @param[out]    outStrt           Value of register TSIF_MEASR_STRT
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetTemperatureConstValue(esDeviceHandle inDevice,
                                               uint16 *outWidth,
                                               uint16 *outStrt);

// PRE LSC : Lens Shading Correction in the PRE block in the S block
/**
 * \b esIMX500_PRE_LSC_GetEnable retrieves the shading correction on/off
 * setting.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outEnable       Shading correction on/off (0:OFF, 1:ON)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_PRE_LSC_GetEnable(esDeviceHandle inDevice,
                                        bool *outEnable);

/**
 * \b esIMX500_PRE_LSC_SetEnable set the shading correction on/off.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inEnable        Shading correction on/off (0:OFF, 1:ON)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_PRE_LSC_SetEnable(esDeviceHandle inDevice, bool inEnable);

/**
 * \b esIMX500_PRE_LSC_GetMode retrieves the shading correction mode settings.
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outCalcMode       LSC_CALC_MODE
 * @param[out]    outManualTableSel LSC_MANUAL_TABLE_SEL
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_PRE_LSC_GetMode(esDeviceHandle inDevice,
                                      uint8 *outCalcMode,
                                      uint8 *outManualTableSel);

/**
 * \b esIMX500_PRE_LSC_SetMode sets the shading correction mode settings.
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    inCalcMode        LSC_CALC_MODE
 * @param[out]    inManualTableSel  LSC_MANUAL_TABLE_SEL
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_PRE_LSC_SetMode(esDeviceHandle inDevice, uint8 inCalcMode,
                                      uint8 inManualTableSel);

/**
 * \b esIMX500_PRE_LSC_GetKnotFormat retrieves the shading correction mode
 * settings.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outR            KNOT_FORMAT_R
 * @param[out]    outGR           KNOT_FORMAT_GR
 * @param[out]    outGB           KNOT_FORMAT_GB
 * @param[out]    outB            KNOT_FORMAT_B
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_PRE_LSC_GetKnotFormat(esDeviceHandle inDevice,
                                            uint8 *outR, uint8 *outGR,
                                            uint8 *outGB, uint8 *outB);

/**
 * \b esIMX500_PRE_LSC_SetKnotFormat sets the shading correction mode settings.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inR             KNOT_FORMAT_R
 * @param[in]     inGR            KNOT_FORMAT_GR
 * @param[in]     inGB            KNOT_FORMAT_GB
 * @param[in]     inB             KNOT_FORMAT_B
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_PRE_LSC_SetKnotFormat(esDeviceHandle inDevice, uint8 inR,
                                            uint8 inGR, uint8 inGB, uint8 inB);

/**
 * \b esIMX500_PRE_LSC_GetKnotTable retrieves PRE LSC knot table data.
 * 48 data points in each channel (uint16[ES_IMX500_PRE_LSC_TABLE_NUM])
 * Please note that the PRE LSC is different from another LSC that exists
 * in the ISP block (S block vs I block).
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inTableIndex    0 = KNOT_POINT_TABLE1, 1 = KNOT_POINT_TABLE2,
 * 2 = KNOT_POINT_TABLE3
 * @param[out]    outR            R  LSC knot data
 * @param[out]    outGR           GR LSC knot data
 * @param[out]    outGB           GB LSC knot data
 * @param[out]    outB            B  LSC knot data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_PRE_LSC_GetKnotTable(esDeviceHandle inDevice,
                                           int inTableIndex, uint16 *outR,
                                           uint16 *outGR, uint16 *outGB,
                                           uint16 *outB);

/**
 * \b esIMX500_PRE_LSC_SetKnotTable sets PRE LSC knot table data.
 * 48 data points in each channel (uint16[ES_IMX500_PRE_LSC_TABLE_NUM])
 * Please note that the PRE LSC is different from another LSC that exists
 * in the ISP block (S block vs I block).
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inTableIndex    0 = KNOT_POINT_TABLE1, 1 = KNOT_POINT_TABLE2,
 * 2 = KNOT_POINT_TABLE3
 * @param[in]     inR             R  LSC knot data
 * @param[in]     inGR            GR LSC knot data
 * @param[in]     inGB            GB LSC knot data
 * @param[in]     inB             B  LSC knot data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_PRE_LSC_SetKnotTable(esDeviceHandle inDevice,
                                           int inTableIndex, const uint16 *inR,
                                           const uint16 *inGR,
                                           const uint16 *inGB,
                                           const uint16 *inB);

/**
 * \b esIMX500_PRE_LSC_GetConfigurationRegisters retrieves the sensor adjust
 * (auto) mode conifguration registers
 *
 * @param[in]     inDevice              Handle of the device
 * @param[out]    out_th_color_blend_1  LSC_TH_COLOR_BLEND_1
 * @param[out]    out_th_color_blend_2  LSC_TH_COLOR_BLEND_2
 * @param[out]    out_th_color_blend_3  LSC_TH_COLOR_BLEND_3
 * @param[out]    out_th_color_blend_4  LSC_TH_COLOR_BLEND_4
 * @param[out]    out_wbg_r_gr          WBG_R_GR
 * @param[out]    out_outdoor_th_in     LSC_OUTDOOR_TH_IN
 * @param[out]    out_outdoor_th_out    LSC_OUTDOOR_TH_OUT
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_PRE_LSC_GetConfigurationRegisters(
    esDeviceHandle inDevice, uint16 *out_th_color_blend_1,
    uint16 *out_th_color_blend_2, uint16 *out_th_color_blend_3,
    uint16 *out_th_color_blend_4, uint16 *out_wbg_r_gr,
    uint16 *out_outdoor_th_in, uint16 *out_outdoor_th_out);

/**
 * \b esIMX500_PRE_LSC_SetConfigurationRegisters sets the sensor adjust (auto)
 * mode conifguration registers
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     in_th_color_blend_1 LSC_TH_COLOR_BLEND_1
 * @param[in]     in_th_color_blend_2 LSC_TH_COLOR_BLEND_2
 * @param[in]     in_th_color_blend_3 LSC_TH_COLOR_BLEND_3
 * @param[in]     in_th_color_blend_4 LSC_TH_COLOR_BLEND_4
 * @param[in]     in_wbg_r_gr         WBG_R_GR
 * @param[in]     in_outdoor_th_in    LSC_OUTDOOR_TH_IN
 * @param[in]     in_outdoor_th_out   LSC_OUTDOOR_TH_OUT
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_PRE_LSC_SetConfigurationRegisters(
    esDeviceHandle inDevice, uint16 in_th_color_blend_1,
    uint16 in_th_color_blend_2, uint16 in_th_color_blend_3,
    uint16 in_th_color_blend_4, uint16 in_wbg_r_gr, uint16 in_outdoor_th_in,
    uint16 in_outdoor_th_out);

/**
 * \b esIMX500_GetMode retrieves FW version
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outVersion        Firmware Version
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetFirmwareVersion(esDeviceHandle inDevice,
                                         uint32 *outVersion);

/**
 * \b esIMX500_GetMode retrieves version information from IMX500
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inType            Type of version
 * @param[out]    outVersion        Version ([23:16]: major vesion (0...99)
 * [15:08]: minor vesion (0...99) [07:00]: revision (0...99))
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetVersion(esDeviceHandle inDevice,
                                 ES_IMX500_VERSION_TYPE inType,
                                 uint32 *outVersion);

/**
 * \b esIMX500_SetVersion sets version information from IMX500
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inType            Type of version
 * @param[in]     inVersion         Version ([23:16]: major vesion (0...99)
 * [15:08]: minor vesion (0...99) [07:00]: revision (0...99))
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetVersion(esDeviceHandle inDevice,
                                 ES_IMX500_VERSION_TYPE inType,
                                 uint32 inVersion);

/**
 * \b esIMX500_ReadOTP reads data from OTP.
 * Data length is 64 bytes (defined as ES_IMX500_OTP_PAGE_SIZE)
 * The total number of the OTP page is 14 (defined as ES_IMX500_OTP_PAGE_NUM)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inPage          OTP page number (0...13)
 * @param[out]    data            Data from OTP (64bytes =
 * ES_IMX500_OTP_PAGE_SIZE. Note that a buffer pointed by this parameter should
 * be larger than ES_IMX500_OTP_PAGE_SIZE)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_ReadOTP(esDeviceHandle inDevice, uint8 inPage,
                              uint8 *outData);

/**
 * \b esIMX500_GetDeviceID retrieves Device ID.
 * Device ID length is 16 bytes (defined as ES_IMX500_DEVICE_ID_LEN)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outDeviceID     Device ID (buffer should be larger than
 * ES_IMX500_DEVICE_ID_LEN)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetDeviceID(esDeviceHandle inDevice, uint8 *outDeviceID);

/**
 * \b esIMX500_SetDeviceID sets Device ID.
 * Device ID length is 16 bytes (defined as ES_IMX500_DEVICE_ID_LEN)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    inDeviceID      Device ID (buffer should be larger than
 * ES_IMX500_DEVICE_ID_LEN)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetDeviceID(esDeviceHandle inDevice,
                                  const uint8 *inDeviceID);

/**
 * \b esIMX500_GetFlashType retrieves SPI flash type
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outFlashType      Flash Type (0: x1-SPI, 1: x4-SPIm 2: x8-SPI)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetFlashType(esDeviceHandle inDevice,
                                   uint8 *outFlashType);

/**
 * \b esIMX500_SetFlashType sets SPI flash type
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inFlashType       Flash Type (0: x1-SPI, 1: x4-SPIm 2: x8-SPI)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetFlashType(esDeviceHandle inDevice, uint8 inFlashType);

/**
 * \b esIMX500_GetKeyGenerationNumber retrieves generation number of encryption
 * method
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outNum            Generation number of encryption method
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetKeyGenerationNumber(esDeviceHandle inDevice,
                                             uint16 *outNum);

/**
 * \b esIMX500_SetKeyGenerationNumber sets device mode settings
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inNum             Generation number of encryption method
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetKeyGenerationNumber(esDeviceHandle inDevice,
                                             uint16 inNum);

/**
 * \b esIMX500_GetMode retrieves device mode settings
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outMode           Sensor Mode (0:SW standby, 1:Streaming)
 * @param[out]    outStreamingMode  Streaming Mode (0:DNN disabled, 4:DNN
 * enabled)
 * @param[out]    outFPS            Streaming Frame Rate (x100 of the actual
 * value)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetMode(esDeviceHandle inDevice, uint8 *outMode,
                              uint8 *outStreamingMode, uint32 *outFPS);

/**
 * \b esIMX500_SetMode sets device mode settings
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inMode            Sensor Mode (0:SW standby, 1:Streaming)
 * @param[in]     inStreamingMode   Streaming Mode (0:DNN disabled, 4:DNN
 * enabled)
 * @param[in]     inFPS             Streaming Frame Rate (x100 of the actual
 * value)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetMode(esDeviceHandle inDevice, uint8 inMode,
                              uint8 inStreamingMode, uint32 inFPS);

/**
 * \b esIMX500_GetSensor1H retrieves 1H duration of the current sensor setting
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outDuration       1H duration (ns)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetSensor1H(esDeviceHandle inDevice, uint32 *outDuration);

/**
 * \b esIMX500_GetPowerSaveSettings retrieves power save mode settings
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outEnable         Sensor Mode (0:Normal mode, 1:Power save
 * mode)
 * @param[out]    outMaxRunTime     DNN Max Execution time under the power save
 * mode
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetPowerSaveSettings(esDeviceHandle inDevice,
                                           uint8 *outEnable,
                                           uint16 *outMaxRunTime);

/**
 * \b esIMX500_SetPowerSaveSettings sets device mode settings
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inEnable          Sensor Mode (0:Normal mode, 1:Power save
 * mode)
 * @param[in]     inMaxRunTime      DNN Max Execution time under the power save
 * mode
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetPowerSaveSettings(esDeviceHandle inDevice,
                                           uint8 inEnable, uint16 inMaxRunTime);

/**
 * \b esIMX500_GetImagingOnlyMode retrieves the imaging only mode on/off
 * setting.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outEnable       imaging only mode on/off (0:OFF, 1:ON)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetImagingOnlyMode(esDeviceHandle inDevice,
                                         bool *outEnable);

/**
 * \b esIMX500_SetImagingOnlyMode set the imaging only mode on/off.
 * NOTE: We need to call this function before calling esIMX500_Init() to take
 * effect
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inEnable        imaging only mode on/off (0:OFF, 1:ON)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetImagingOnlyMode(esDeviceHandle inDevice,
                                         bool inEnable);

/**
 * \b esIMX500_GetXVSOutput retrieves the XVS output setting.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outEnable       XVS output on/off (0:OFF, 1:ON)
 * @param[out]    outLowActive    XVS output polarity (0:high active, 1:low
 * active)
 * @param[out]    outWidth        XVS output pulse width (2^outWidth cycles of
 * VTPXCK)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetXVSOutput(esDeviceHandle inDevice, bool *outEnable,
                                   bool *outLowActive, uint8 *outWidth);

/**
 * \b esIMX500_SetXVSOutput sets the XVS output setting.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inEnable        XVS output on/off (0:OFF, 1:ON)
 * @param[in]     inLowActive     XVS output polarity (0:high active, 1:low
 * active)
 * @param[in]     inWidth         XVS output pulse width (2^outWidth cycles of
 * VTPXCK)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetXVSOutput(esDeviceHandle inDevice, bool inEnable,
                                   bool inLowActive, uint8 inWidth);

/**
 * \b esIMX500_GetLineLengthINCK retrieves the length of the line (INCK)
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outValue          Line length which is counted in INCK
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetLineLengthINCK(esDeviceHandle inDevice,
                                        uint16 *outValue);

/**
 * \b esIMX500_SetLineLengthINCK sets the length of the line (INCK)
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    inValue           Line length which is counted in INCK
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetLineLengthINCK(esDeviceHandle inDevice,
                                        uint16 inValue);

/**
 * \b esIMX500_GetLineLengthPCK retrieves the length of the line
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outValue          Line length
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetLineLengthPCK(esDeviceHandle inDevice,
                                       uint16 *outValue);

/**
 * \b esIMX500_SetLineLengthPCK sets the length of the line
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    inValue           Line length
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetLineLengthPCK(esDeviceHandle inDevice, uint16 inValue);

/**
 * \b esIMX500_GetFrameLengthLines retrieves the length of the frame
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outLines          Number of Lines in one frame
 * (FRM_LENGTH_LINES)
 * @param[out]    outShift          Frame length line number shift (FLL_LSHIFT)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetFrameLengthLines(esDeviceHandle inDevice,
                                          uint16 *outLines, uint8 *outShift);

/**
 * \b esIMX500_SetFrameLengthLines sets the length of the frame
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inLines           Number of Lines in one frame
 * (FRM_LENGTH_LINES)
 * @param[in]     inShift           Frame length line number shift (FLL_LSHIFT)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetFrameLengthLines(esDeviceHandle inDevice,
                                          uint16 inLines, uint8 inShift);

// WDT related functions
/**
 * \b esIMX500_WDT_SetNotificationFunction sets WDT notification callback
 * function
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFunc          WDT　Notification callback function. If the
 * specified callback function returns non-zero value, the library will not do
 * further checking of the WDT line. By specifying NULL to this argument,
 * ongoing WDT checking can be canceled.
 * @param[in]     inUserData      User data pointer which will be passed to the
 * notification function
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_WDT_SetNotificationFunction(esDeviceHandle inDevice,
                                                  int (*inFunc)(void *),
                                                  void *inUserData);

// MIPI related functions
/**
 * \b esIMX500_MIPI_GetOutputDataRate retrieves output data rate of the MIPI
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outRate           MIPI output data rate ([31:16] Integer,
 * [15:0]Decimal)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_MIPI_GetOutputDataRate(esDeviceHandle inDevice,
                                             uint32 *outRate);

/**
 * \b esIMX500_MIPI_SetOutputDataRate sets output data rate of the MIPI
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    inRate            MIPI output data rate ([31:16] Integer,
 * [15:0]Decimal)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_MIPI_SetOutputDataRate(esDeviceHandle inDevice,
                                             uint32 inRate);

/**
 * \b esIMX500_MIPI_GetLaneNumber retrieves the number of MIPI lanes settings
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outLaneNumber     Number of MIPI Lane (2 or 4 lanes)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_MIPI_GetLaneNumber(esDeviceHandle inDevice,
                                         uint8 *outLaneNumber);

/**
 * \b esIMX500_MIPI_SetLaneNumber sets the number of MIPI lanes settings
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inLaneNumber      Number of MIPI Lane (2 or 4 lanes)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_MIPI_SetLaneNumber(esDeviceHandle inDevice,
                                         uint8 inLaneNumber);

/**
 * \b esIMX500_MIPI_GetOutputControl retrieves MIPI output control settings
 *
 * @param[in]     inDevice            Handle of the device
 * @param[out]    outEnable           MIPI Output control (0:Disable, 1:Enable)
 * @param[out]    outVideoDataEnable  Video pixel data output control
 * (0:Disable, 1:Enable)
 * @param[out]    outMetaDataEnable   Metadata output control (0:Disable,
 * 1:Enable)
 *
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_MIPI_GetOutputControl(esDeviceHandle inDevice,
                                            uint8 *outEnable,
                                            uint8 *outVideoDataEnable,
                                            uint8 *outMetaDataEnable);

/**
 * \b esIMX500_MIPI_SetOutputControl sets MIPI output control settings
 *
 * @param[in]     inDevice            Handle of the device
 * @param[in]     inEnable            MIPI Output control (0:Disable, 1:Enable)
 * @param[in]     inVideoDataEnable   Video pixel data output control
 * (0:Disable, 1:Enable)
 * @param[in]     inMetaDataEnable    Metadata output control (0:Disable,
 * 1:Enable)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_MIPI_SetOutputControl(esDeviceHandle inDevice,
                                            uint8 inEnable,
                                            uint8 inVideoDataEnable,
                                            uint8 inMetaDataEnable);

/**
 * \b esIMX500_MIPI_GetSensorEmbeddedDataMode retrieves the embedded data line
 * (EMB) setting of IMX500 (Note: This Embedded Data is different from DNN Data
 * area)
 *
 * @param[in]     inDevice          Handle of the device
 * @param[out]    outEnable         Sensor EMB Mode (0:Disable EMB Line, 1:
 * Enable EMB lines)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_MIPI_GetSensorEmbeddedDataMode(esDeviceHandle inDevice,
                                                     bool *outEnable);

/**
 * \b esIMX500_MIPI_SetSensorEmbeddedDataMode sets the embedded data line (EMB)
 * setting of IMX500 (Note: This Embedded Data is different from DNN Data area)
 *
 * @param[in]     inDevice          Handle of the device
 * @param[in]     inEnable          Sensor EMB Mode (0:Disable EMB Line, 1:
 * Enable EMB lines)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_MIPI_SetSensorEmbeddedDataMode(esDeviceHandle inDevice,
                                                     bool inEnable);

// IXM500 command execution related functions
/**
 * \b esIMX500_Command_Begin begins IMX500 command execution
 *
 * @param[in]     inDevice            Handle of the device
 * @param[in]     inImageSize         DD_DOWNLOAD_FILE_SIZE (0xD008)
 * @param[in]     inFlashAddr         DD_FLASH_ADDR (0xD00C)
 * @param[in]     inCMD               DD_CMD_INT (0x3080)
 * @param[in]     inTransCMD          DD_TRANS_CMD (0xD000)
 * @param[in]     inUpdateCMD         DD_UPDATE_CMD (0xD001)
 * @param[in]     inLoadMode          DD_LOAD_MODE (0xD002)
 * @param[in]     inImageType         DD_IMAGE_TYPE (0xD003)
 * @param[out]    outImageDivNum      DD_DOWNLOAD_DIV_NUM (0xD004) The function
 * will set a calculated result
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Command_Begin(esDeviceHandle inDevice, size_t inImageSize,
                                    uint32 inFlashAddr, uint8 inCMD,
                                    uint8 inTransCMD, uint8 inUpdateCMD,
                                    uint8 inLoadMode, uint8 inImageType,
                                    size_t *outImageDivNum);

/**
 * \b esIMX500_Coomand_SPI_Start starts a SPI transaction during the IMX500
 * command execution
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inWsitStatus    Status Register wait value for CMD_REPLY_STS
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Coomand_SPI_Start(esDeviceHandle inDevice,
                                        uint8 inWsitStatus);

/**
 * \b esIMX500_Coomand_SPI_Wait wait the ongoing SPI transaction
 *  during the IMX500 command execution
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inWaitTimeout   Timeout value (ms)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Coomand_SPI_Wait(esDeviceHandle inDevice,
                                       uint32 inWaitTimeout);

/**
 * \b esIMX500_Coomand_SPI_Transfer does the SPI transaction during
 * the IMX500 command execution
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     ioDataSize      Transfer data size
 * @param[in]     inData          Pointer to a Transfer data size
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Coomand_SPI_Transfer(esDeviceHandle inDevice,
                                           size_t *ioDataSize,
                                           const void *inData);

/**
 * \b esIMX500_Command_Update_Cancel cancels the IMX500 update command execution
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inWaitTimeout   Timeout value (ms)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Command_Update_Cancel(esDeviceHandle inDevice,
                                            uint32 inWaitTimeout);

/**
 * \b esIMX500_Command_End finishes the IMX500 command execution
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inWsitStatus    Status Register wait value for CMD_REPLY_STS
 * @param[in]     inWaitTimeout   Timeout value (ms)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Command_End(esDeviceHandle inDevice, uint8 inWsitStatus,
                                  uint32 inWaitTimeout);

// SPI slave related functions
/**
 * \b esIMX500_SPI_BootLoaderFW downloads the specified Loader FW into IMX500
 * and execute the downloaded FW on the IMX500
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inImage         Pointer for the Loader FW on the memory
 * @param[in]     inImageSize     Size of the Loader FW
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_BootLoaderFW(esDeviceHandle inDevice,
                                       const void *inImage, size_t inImageSize);

/**
 * \b esIMX500_SPI_BootMainFW downloads the specified Main FW into IMX500
 * and execute the downloaded FW on the IMX500
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inImage         Pointer for the Main FW on the memory
 * @param[in]     inImageSize     Size of the Main FW
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_BootMainFW(esDeviceHandle inDevice,
                                     const void *inImage, size_t inImageSize);

/**
 * \b esIMX500_SPI_BootNetworkWeights downloads the specified Network Weights
 * into IMX500 and start the SDSP
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inImage         Pointer for the Network Weights on the memory
 * @param[in]     inImageSize     Size of the Network Weights
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_BootNetworkWeights(esDeviceHandle inDevice,
                                             const void *inImage,
                                             size_t inImageSize);

/**
 * \b esIMX500_SPI_UpdateNetworkWeights reloads the Network Weights in IMX500
 * with the specified image
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inImage         Pointer for the Network Weights on the memory
 * @param[in]     inImageSize     Size of the Network Weights
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_ReloadNetworkWeights(esDeviceHandle inDevice,
                                               const void *inImage,
                                               size_t inImageSize);

// Flash related functions
/**
 * \b esIMX500_Flash_BootLoaderFW lets IMX500 to load the Loader FW from the
 * flash and execute it on the IMX500
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFlashAddr     Address offset of Flash
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Flash_BootLoaderFW(esDeviceHandle inDevice,
                                         uint32 inFlashAddr);

/**
 * \b esIMX500_Flash_BootMainFW lets IMX500 to load the Main FW from the flash
 * and execute it on the IMX500
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFlashAddr     Address offset of Flash
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Flash_BootMainFW(esDeviceHandle inDevice,
                                       uint32 inFlashAddr);

/**
 * \b esIMX500_Flash_BootNetworkWeights lets IMX500 to load the Network Weights
 * from the flash and execute it on the IMX500
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFlashAddr     Address offset of Flash
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Flash_BootNetworkWeights(esDeviceHandle inDevice,
                                               uint32 inFlashAddr);

/**
 * \b esIMX500_Flash_UpdateLoaderFW updates LoaderFW on the flash memory
 * connected to the IMX500
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFlashAddr     Address to start update in the flash memory
 * @param[in]     inImage         Image for updating the flash
 * @param[in]     inImageSize     Size of the image
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Flash_UpdateLoaderFW(esDeviceHandle inDevice,
                                           uint32 inFlashAddr,
                                           const void *inImage,
                                           size_t inImageSize);

/**
 * \b esIMX500_Flash_UpdateMainFW updates MainFW on the flash memory
 * connected to the IMX500
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFlashAddr     Address to start update in the flash memory
 * @param[in]     inImage         Image for updating the flash
 * @param[in]     inImageSize     Size of the image
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Flash_UpdateMainFW(esDeviceHandle inDevice,
                                         uint32 inFlashAddr,
                                         const void *inImage,
                                         size_t inImageSize);

/**
 * \b esIMX500_Flash_UpdateNetworkWeights updates NetworkWeights on the flash
 * memory connected to the IMX500
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFlashAddr     Address to start update in the flash memory
 * @param[in]     inImage         Image for updating the flash
 * @param[in]     inImageSize     Size of the image
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Flash_UpdateNetworkWeights(esDeviceHandle inDevice,
                                                 uint32 inFlashAddr,
                                                 const void *inImage,
                                                 size_t inImageSize);

/**
 * \b esIMX500_Flash_ReloadNetworkWeights reloads NetworkWeights on the IMX500
 * from the flash
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFlashAddr     Address to start update in the flash memory
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Flash_ReloadNetworkWeights(esDeviceHandle inDevice,
                                                 uint32 inFlashAddr);

/**
 * \b esIMX500FlashErase erases the entire flash memory
 * connected to the IMX500
 *
 * @param[in]     inDevice        Handle of the device
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_Flash_Erase(esDeviceHandle inDevice);

// SPIM : SPI master related functions
/**
 * \b esIMX500_SPI_M_GetDNNOutputSettings retrieves DNN output settings from
 * the SPI master bus of the sensor
 *
 * @param[in]     inDevice            Handle of the device
 * @param[out]    outDNNResultEnable  DNN Result data output control via SPI
 * (0:Disable, 1:Enable)
 * @param[out]    outDNNInputEnable   DNN Input data output control via SPI
 * (0:Disable, 1:Enable)
 * @param[out]    outRawDataEnable    Sensor RAW data output control via SPI
 * (0:Disable, 1:Enable)
 * @param[out]    outSPIMode          DNN output SPI mode (0:MODE0, 1:MODE1,
 * 2:MODE2, 3:MODE3)
 * @param[out]    outSPIFrameLen      DNN output SPI frame length (0:8bit,
 * 1:16bit, 2:32bit)
 * @param[out]    outSPIFrameToggle   DNN output SPI frame toggle (0:Not
 * implent, 1:Implement)
 * @param[out]    outSPIFrequency     DNN output SPI SCLK frequency (Hz value)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_GetDNNOutputSettings(
    esDeviceHandle inDevice, uint8 *outDNNResultEnable,
    uint8 *outDNNInputEnable, uint8 *outRawDataEnable, uint8 *outSPIMode,
    uint8 *outSPIFrameLen, uint8 *outSPIFrameToggle, uint32 *outSPIFrequency);

/**
 * \b esIMX500_SPI_M_SetDNNOutputSettings sets DNN output settings from
 * the SPI master bus of the sensor
 *
 * @param[in]     inDevice            Handle of the device
 * @param[in]     inDNNResultEnable   DNN Result data output control via SPI
 * (0:Disable, 1:Enable)
 * @param[in]     inDNNInputEnable    DNN Input data output control via SPI
 * (0:Disable, 1:Enable)
 * @param[in]     inRawDataEnable     Sensor RAW data output control via SPI
 * (0:Disable, 1:Enable)
 * @param[in]     inSPIMode           DNN output SPI mode (0:MODE0, 1:MODE1,
 * 2:MODE2, 3:MODE3)
 * @param[in]     inSPIFrameLen       DNN output SPI frame length (0:8bit,
 * 1:16bit, 2:32bit)
 * @param[in]     inSPIFrameToggle    DNN output SPI frame toggle (0:Not
 * implent, 1:Implement)
 * @param[in]     inSPIFrequency      DNN output SPI SCLK frequency (Hz value)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_SetDNNOutputSettings(
    esDeviceHandle inDevice, uint8 inDNNResultEnable, uint8 inDNNInputEnable,
    uint8 inRawDataEnable, uint8 inSPIMode, uint8 inSPIFrameLen,
    uint8 inSPIFrameToggle, uint32 inSPIFrequency);

/**
 * \b esIMX500_SPI_M_GetDivTransferSettings retrieves SPI master divided
 * transfer settings
 *
 * @param[in]     inDevice            Handle of the device
 * @param[out]    outTransMaxSize     Max divided transfer size (multiple of
 * 32bytes)
 * @param[out]    outResumeSkipCount  Number of divided transfer V skip (zero
 * means no divided transfer)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_GetDivTransferSettings(esDeviceHandle inDevice,
                                                   uint32 *outTransMaxSize,
                                                   uint8 *outResumeSkipCount);

/**
 * \b esIMX500_SPI_M_SetDivTransferSettings sets SPI master divided transfer
 * settings
 *
 * @param[in]     inDevice            Handle of the device
 * @param[in]     inTransMaxSize      Max divided transfer size (multiple of
 * 32bytes)
 * @param[in]     inResumeSkipCount   Number of divided transfer V skip (zero
 * means no divided transfer)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_SetDivTransferSettings(esDeviceHandle inDevice,
                                                   uint32 inTransMaxSize,
                                                   uint8 inResumeSkipCount);

/**
 * \b esIMX500_SPI_M_GetTransferSettings retrieves SPI transfer settings from
 * the SPI master bus of the sensor
 *
 * @param[in]     inDevice            Handle of the device
 * @param[out]    outIndication       SPI Master transfer indication (0:
 * Disable, 1: Enable)
 * @param[out]    outMethod           SPI Master transfer method (0: Continuous,
 * 1-255: One-time)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_GetTransferSettings(esDeviceHandle inDevice,
                                                uint8 *outIndication,
                                                uint8 *outMethod);

/**
 * \b esIMX500_SPI_M_SetTransferSettings sets SPI transfer settings from
 * the SPI master bus of the sensor
 *
 * @param[in]     inDevice            Handle of the device
 * @param[in]     inIndication        SPI Master transfer indication (0:
 * Disable, 1: Enable)
 * @param[in]     inMethod            SPI Master transfer method (0: Continuous,
 * 1-255: One-time)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_SetTransferSettings(esDeviceHandle inDevice,
                                                uint8 inIndication,
                                                uint8 inMethod);

/**
 * \b esIMX500_SPI_M_SetResumeTransferSettings sets SPI resume transfer
 * settings from the SPI master bus of the sensor
 *
 * @param[in]     inDevice            Handle of the device
 * @param[in]     inMethod            SPI Master resume transfer method (0:
 * Continuous, 1-255: One-time)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_SetResumeTransferSettings(esDeviceHandle inDevice,
                                                      uint8 inMethod);

/**
 * \b esIMX500_SPI_M_GetReceiveTimeout gets a timeout value for SPI read operation
 * Note that this is the receiver (non-sensor) side setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outReadTimeout  Timeout value in milliseconds
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_GetReceiveTimeout(esDeviceHandle inDevice,
                                              int *outReadTimeout);

/**
 * \b esIMX500_SPI_M_SetReceiveTimeout sets a timeout value for SPI read
 * operation Note that this is the receiver (non-sensor) side setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inReadTimeout   Timeout value in milliseconds
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_SetReceiveTimeout(esDeviceHandle inDevice,
                                              int inReadTimeout);

/**
 * \b esIMX500_SPI_M_SetCallback  sets a callback function
 * for SPI master read operation. (non-async read)
 * The callback function should be
 * CallbackFunc(void *inBufferPtr, size_t inBufferSize, void *inUserDataPtr).
 * Where,
 *   inBufferPtr is the pointer for the SPI received data buffer
 *   inBufferSize is the size of the SPI received data buffer
 *   inUserDataPtr is the pointer for the user data specified with
 * esSPI_SetCallback()
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inCallback      Callback function which is called after each
 * divided SPI read finished
 * @param[in]     inCallbackUserData  User data which is passed to the callback
 * function (can be NULL)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_SetCallback(esDeviceHandle inDevice,
                                        void (*inCallback)(void *, size_t,
                                                           void *),
                                        void *inCallbackUserData);

/**
 * \b esIMX500_SPI_M_SetAsyncCallback  sets a callback function
 * for SPI　master async read operation
 * (Note : will not be called after non-async read operation)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inCallback      Callback function which is called after the
 * SPI async read finished
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_SetAsyncCallback(esDeviceHandle inDevice,
                                             void (*inCallback)(void *));

/**
 * \b esIMX500_SPI_M_ReceiveDNNData receives DNNData (input/output tensor)
 * via SPI-Master (Blocking function).
 *
 * @param[in]     inDevice        Handle of the device
 * @param[inout]  ioDataSize      Received data size in byte (Also need to set
 * the size of outData buffer)
 * @param[in]     outData         Buffer for received data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_ReceiveDNNData(esDeviceHandle inDevice,
                                           size_t *ioDataSize, void *outData);

/**
 * \b esIMX500_SPI_M_AsyncReceiveDNNData receives DNNData (input/output tensor)
 * asynchronously via SPI-Master (Non-Blocking function).
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inDataBuffer    Buffer for received data
 * @param[inout]  inDataSize      Data size in byte
 * @param[inout]  inCallbackUserData  Data passed to the Callback Function
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_AsyncReceiveDNNData(esDeviceHandle inDevice,
                                                void *inDataBuffer,
                                                size_t inDataSize,
                                                void *inCallbackUserData);

/**
 * \b esIMX500_SPI_M_AsyncWaitDNNData waits until receiving of DNNData
 * which was started by esIMX500_SPI_M_AsyncReceiveDNNData is finished
 * and returns received data size and its result code
 *
 * @param[in]     inDevice        Handle of the device
 * @param[inout]  outDataSize     Received data size in byte
 * @param[in]     inTimeout       Buffer for received data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SPI_M_AsyncWaitDNNData(esDeviceHandle inDevice,
                                             size_t *outDataSize,
                                             int32 inTimeout);

// DNN : DNN related settings
/**
 * \b esIMX500_DNN_GetExecNetwork retrieves index of DNN inference network
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outNetwork      Index of DNN Inference Network (0...2)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DNN_GetExecNetwork(esDeviceHandle inDevice,
                                         uint8 *outNetwork);

/**
 * \b esIMX500_DNN_SetExecNetwork sets index of DNN inference network
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inNetwork       Index of DNN Inference Network (0...2)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DNN_SetExecNetwork(esDeviceHandle inDevice,
                                         uint8 inNetwork);

/**
 * \b esIMX500_DNN_GetInputImageFormat retrieves iamge format of DNN input image
 * setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inDNN           DNN number (0...2)
 * @param[out]    outFormat       DNN input format (0:RGB, 1:Y, 2:YUV444,
 * 3:YUV420, 4:BGR)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DNN_GetInputImageFormat(esDeviceHandle inDevice,
                                              uint8 inDNN, uint8 *outFormat);

/**
 * \b esIMX500_DNN_SetInputImageFormat sets iamge format of DNN input image
 * setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inDNN           DNN number (0...2)
 * @param[in]     inFormat        DNN input format (0:RGB, 1:Y, 2:YUV444,
 * 3:YUV420, 4:BGR)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DNN_SetInputImageFormat(esDeviceHandle inDevice,
                                              uint8 inDNN, uint8 inFormat);

/**
 * \b esIMX500_DNN_GetNotificationSetting retrieves DNN notification settings
 * setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outEnable       DNN　Notification setting (0:Disable,
 * 1:Enable)
 * @param[out]    outResultCheck  Notification flag checking (0:Disable,
 * 1:Enable)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DNN_GetNotificationSetting(esDeviceHandle inDevice,
                                                 uint8 *outEnable,
                                                 uint8 *outResultCheck);

/**
 * \b esIMX500_DNN_SetNotificationSetting sets DNN notification settings
 * setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inEnable        DNN　Notification setting (0:Disable,
 * 1:Enable)
 * @param[in]     inResultCheck   Notification flag checking (0:Disable,
 * 1:Enable)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DNN_SetNotificationSetting(esDeviceHandle inDevice,
                                                 uint8 inEnable,
                                                 uint8 inResultCheck);
ES_API_ERROR esIMX500_DNN_SetNotificationFunction(esDeviceHandle inDevice,
                                                  void (*inFunc)(uint32,
                                                                 uint8));

/**
 * \b esIMX500_DNN_GetDigitalOverlapSetting retrieves DNN notification settings
 * setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outMode         DOL (Digital Overlap) setting (0...3)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DNN_GetDigitalOverlapSetting(esDeviceHandle inDevice,
                                                   uint8 *outMode);

/**
 * \b esIMX500_DNN_SetDigitalOverlapSetting sets DNN notification settings
 * setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inMode          DOL (Digital Overlap) setting (0...3)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DNN_SetDigitalOverlapSetting(esDeviceHandle inDevice,
                                                   uint8 inMode);

/**
 * \b esIMX500_DNN_GetOutputSetting retrieves DNN Output Setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    out_ch7_x       Output pixel count for CH7: Input Tensor
 * (16-2560 even val.)
 * @param[out]    out_ch7_y       Output line count for CH7: Input Tensor
 * (16-2046)
 * @param[out]    out_ch7_vcid    Virtual channel ID for CH7: Input Tensor(0-3)
 * @param[out]    out_ch7_dt      Data Type for CH7: Input Tensor (0x30-0x37)
 * @param[out]    out_ch7_packing Pixel to byte Packing for CH7: Input Tensor 2:
 * 8 bits / pixel 3: 10 bits / pixel
 * @param[out]    out_ch8_x       Output pixel count for CH7: Input Tensor
 * (16-2560 even val.)
 * @param[out]    out_ch8_y       Output line count for CH7: Input Tensor
 * (16-2046)
 * @param[out]    out_ch8_vcid    Virtual channel ID for CH7: Input Tensor(0-3)
 * @param[out]    out_ch8_dt      Data Type for CH7: Input Tensor (0x30-0x37)
 * @param[out]    out_ch8_packing Pixel to byte Packing for CH7: Input Tensor 2:
 * 8 bits / pixel 3: 10 bits / pixel
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DNN_GetOutputSetting(
    esDeviceHandle inDevice, uint16 *out_ch7_x, uint16 *out_ch7_y,
    uint8 *out_ch7_vcid, uint8 *out_ch7_dt, uint8 *out_ch7_packing,
    uint16 *out_ch8_x, uint16 *out_ch8_y, uint8 *out_ch8_vcid,
    uint8 *out_ch8_dt, uint8 *out_ch8_packing);

/**
 * \b esIMX500_DNN_GetOutputSetting sets DNN Output Setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     in_ch7_x        Output pixel count for CH7: Input Tensor
 * (16-2560 even val.)
 * @param[in]     in_ch7_y        Output line count for CH7: Input Tensor
 * (16-2046)
 * @param[in]     in_ch7_vcid     Virtual channel ID for CH7: Input Tensor(0-3)
 * @param[in]     in_ch7_dt       Data Type for CH7: Input Tensor (0x30-0x37)
 * @param[in]     in_ch7_packing  Pixel to byte Packing for CH7: Input Tensor 2:
 * 8 bits / pixel 3: 10 bits / pixel
 * @param[in]     in_ch8_x        Output pixel count for CH7: Input Tensor
 * (16-2560 even val.)
 * @param[in]     in_ch8_y        Output line count for CH7: Input Tensor
 * (16-2046)
 * @param[in]     in_ch8_vcid     Virtual channel ID for CH7: Input Tensor(0-3)
 * @param[in]     in_ch8_dt       Data Type for CH7: Input Tensor (0x30-0x37)
 * @param[in]     in_ch8_packing  Pixel to byte Packing for CH7: Input Tensor 2:
 * 8 bits / pixel 3: 10 bits / pixel
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DNN_SetOutputSetting(
    esDeviceHandle inDevice, uint16 in_ch7_x, uint16 in_ch7_y,
    uint8 in_ch7_vcid, uint8 in_ch7_dt, uint8 in_ch7_packing, uint16 in_ch8_x,
    uint16 in_ch8_y, uint8 in_ch8_vcid, uint8 in_ch8_dt, uint8 in_ch8_packing);

// ISP : General
/**
 * \b esIMX500_ISP_Init initializes IMX500's ISP for DNN with the preset
 * setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inSetting       Index of the preset setting
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_ISP_Init(esDeviceHandle inDevice,
                               ES_IMX500_ISP_SETTING inSetting);

/**
 * \b esIMX500_ISP_ImageAdjustment_Init initializes IMX500's ISP Image
 * Adjustment setting
 *
 * @param[in]     inDevice        Handle of the device
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_ISP_ImageAdjustment_Init(esDeviceHandle inDevice);

// OPB : Optical Black Level Adjust (OPB)
/**
 * \b esIMX500OPB_Get retrieves a black reference level of video signals
 * (clamp value setting).
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outR            Pixel Fixation Clamp Value R (0-4095)
 * @param[out]    outGR           Pixel Fixation Clamp Value GR (0-4095)
 * @param[out]    outGB           Pixel Fixation Clamp Value GB (0-4095)
 * @param[out]    outB            Pixel Fixation Clamp Value B (0-4095)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_OPB_Get(esDeviceHandle inDevice, uint16 *outR,
                              uint16 *outGR, uint16 *outGB, uint16 *outB);

/**
 * \b esIMX500OPB_Set sets a black reference level of video signals
 * (clamp value setting). Usually a preset value (standard 256)
 * should be set.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inR             Pixel Fixation Clamp Value R (0-4095)
 * @param[in]     inGR            Pixel Fixation Clamp Value GR (0-4095)
 * @param[in]     inGB            Pixel Fixation Clamp Value GB (0-4095)
 * @param[in]     inB             Pixel Fixation Clamp Value B (0-4095)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_OPB_Set(esDeviceHandle inDevice, uint16 inR, uint16 inGR,
                              uint16 inGB, uint16 inB);

// LSC : Lens Shading Correction
/**
 * \b esIMX500_LSC_GetEnable retrieves the shading correction on/off setting.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outEnable       Shading correction on/off (0:OFF, 1:ON)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LSC_GetEnable(esDeviceHandle inDevice, bool *outEnable);

/**
 * \b esIMX500_LSC_SetEnable set the shading correction on/off.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inEnable        Shading correction on/off (0:OFF, 1:ON)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LSC_SetEnable(esDeviceHandle inDevice, bool inEnable);

/**
 * \b esIMX500_LSC_GetEnabledCh retrieves the shading correction on/off setting
 * of each channel.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outR            R  Pixel correction (0:OFF, 1:ON)
 * @param[out]    outGR           GR Pixel correction (0:OFF, 1:ON)
 * @param[out]    outGB           GB Pixel correction (0:OFF, 1:ON)
 * @param[out]    outB            B  Pixel correction (0:OFF, 1:ON)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LSC_GetEnabledCh(esDeviceHandle inDevice, bool *outR,
                                       bool *outGR, bool *outGB, bool *outB);

/**
 * \b esIMX500_LSC_SetEnabledCh sets the shading correction on/off setting
 * of each channel.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inR             R  Pixel correction (0:OFF, 1:ON)
 * @param[in]     inGR            GR Pixel correction (0:OFF, 1:ON)
 * @param[in]     inGB            GB Pixel correction (0:OFF, 1:ON)
 * @param[in]     inB             B  Pixel correction (0:OFF, 1:ON)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LSC_SetEnabledCh(esDeviceHandle inDevice, bool inR,
                                       bool inGR, bool inGB, bool inB);

/**
 * \b esIMX500_LSC_GetKnotPointData retrieves Knot point data of LSC.
 * 192 data points in each channel (uint16[ES_IMX500_ISP_LSCKNOT_NUM])
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outR            R  Knot value (U2.8)
 * @param[out]    outGR           GR Knot value (U2.8)
 * @param[out]    outGB           GB Knot value (U2.8)
 * @param[out]    outB            B  Knot value (U2.8)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LSC_GetKnotPointData(esDeviceHandle inDevice,
                                           uint16 *outR, uint16 *outGR,
                                           uint16 *outGB, uint16 *outB);

/**
 * \b esIMX500_LSC_SetKnotPointData sets Knot point data of LSC.
 * 192 data points in each channel (uint16[ES_IMX500_ISP_LSCKNOT_NUM])
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inR             R  Knot value (U2.8)
 * @param[in]     inGR            GR Knot value (U2.8)
 * @param[in]     inGB            GB Knot value (U2.8)
 * @param[in]     inB             B  Knot value (U2.8)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LSC_SetKnotPointData(esDeviceHandle inDevice,
                                           const uint16 *inR,
                                           const uint16 *inGR,
                                           const uint16 *inGB,
                                           const uint16 *inB);

/**
 * \b esIMX500_LSC_ReflectKnotPointData reflects the knot point data to
 * the HW register (Toggle ISP_LSC_KNOTSRAM_RAMSEL_TOGGLE bit internally)
 *
 * @param[in]     inDevice        Handle of the device
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LSC_ReflectKnotPointData(esDeviceHandle inDevice);

// AE control
/**
 * \b esIMX500_AE_GetMode retrieves AE mode.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outMode         AE mode 0: Auto 1: HOLD 2: Manual AE 3: User0
 * 4: USER1 5: USER2 6: USER3 (*) 7 or more settings are valid only for lower
 * 3bit (*) Manualae is a mode that allows you to specify any point on the AE
 * diagram instead of setting the shutter and sensitivity individually
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetMode(esDeviceHandle inDevice, uint8 *outMode);

/**
 * \b esIMX500_AE_SetMode set AE mode.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inMode          AE mode 0: Auto 1: HOLD 2: Manual AE 3: User0
 * 4: USER1 5: USER2 6: USER3 (*) 7 or more settings are valid only for lower
 * 3bit (*) Manualae is a mode that allows you to specify any point on the AE
 * diagram instead of setting the shutter and sensitivity individually
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetMode(esDeviceHandle inDevice, uint8 inMode);

/**
 * \b esIMX500_AE_GetUserValues retrieves AE User setting values
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inIndex         User index (0..3)
 * @param[out]    outUserR        USER #n Fixed coordinates R/G (n = inIndex)
 * @param[out]    outUserB        USER #n Fixed coordinates B/G (n = inIndex)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetUserValues(esDeviceHandle inDevice, uint8 inIndex,
                                       uint16 *outUserR, uint16 *outUserB);

/**
 * \b esIMX500_AE_SetUserValues sets AE User setting values
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inIndex         User index (0..3)
 * @param[in]     inUserR         USER #n Fixed coordinates R/G (n = inIndex)
 * @param[in]     inUserB         USER #n Fixed coordinates B/G (n = inIndex)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetUserValues(esDeviceHandle inDevice, uint8 inIndex,
                                       uint16 inUserR, uint16 inUserB);

/**
 * \b esIMX500_AE_GetEnable retrieves the AE/AWB on/off setting.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outEnable       AE/AWB true (auto mode)/false (manual mode)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetEnable(esDeviceHandle inDevice, bool *outEnable);

/**
 * \b esIMX500_AE_SetEnable set the AE/AWB on/off.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inEnable        AE/AWB true (auto mode)/false (manual mode)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetEnable(esDeviceHandle inDevice, bool inEnable);

/**
 * \b esIMX500_AE_GetEnable retrieves the maximum shutter limiter on/off and
 * its setting value
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outEnable       Maximum shutter limiter on/off (false:OFF,
 * true:ON)
 * @param[out]    outLineMax      Maximum shutter limiter value (unit : 0.1ms)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetLineLimit(esDeviceHandle inDevice, bool *outEnable,
                                      uint16 *outLineMax);

/**
 * \b esIMX500_AE_GetEnable sets the maximum shutter limiter on/off and
 * its setting value
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inEnable        Maximum shutter limiter on/off (false:OFF,
 * true:ON)
 * @param[in]     inLineMax       Maximum shutter limiter value (unit : 0.1ms)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetLineLimit(esDeviceHandle inDevice, bool inEnable,
                                      uint16 inLineMax);

/**
 * \b esIMX500_AE_GetMinimumLine retrieves minimum shutter line
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outValue        Minimum shutter line. Specify the minimum
 * shutter line in number of lines When 0, use short Exposure mode to control
 * the shutter. If more than one, treat as the minimum line shutter value as
 * usual
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetMinimumLine(esDeviceHandle inDevice,
                                        uint8 *outValue);

/**
 * \b esIMX500_AE_SetMinimumLine sets minimum shutter line
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inValue         Minimum shutter line. Specify the minimum
 * shutter line in number of lines When 0, use short Exposure mode to control
 * the shutter. If more than one, treat as the minimum line shutter value as
 * usual
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetMinimumLine(esDeviceHandle inDevice, uint8 inValue);

/**
 * \b esIMX500_AE_GetISOLimit retrieves the maximum ISO sensitivity
 * (Gain Value Adjustable Range). The gain here is a total value of
 * an analog gain, digital gain and PGA gain.
 * The gain adjustment is carried out in order : analog gain ->
 * digital gain -> PGA
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outISOMAX       Maximum ISO sensitivity (0:No limit, 1to31 :
 * Limit ISO25-ISO25600)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetISOLimit(esDeviceHandle inDevice, uint8 *outISOMAX);

/**
 * \b esIMX500_AE_SetISOLimit sets the maximum ISO sensitivity
 * (Gain Value Adjustable Range). The gain here is a total value of
 * an analog gain, digital gain and PGA gain.
 * The gain adjustment is carried out in order : analog gain ->
 * digital gain -> PGA
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inISOMAX        Maximum ISO sensitivity (0:No limit, 1to31 :
 * Limit ISO25-ISO25600)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetISOLimit(esDeviceHandle inDevice, uint8 inISOMAX);

/**
 * \b esIMX500_AE_GetAGCInitial retrieves the digital AGC initial value
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outInitial      Digital AGC initial value
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetAGCInitial(esDeviceHandle inDevice,
                                       uint8 *outInitial);

/**
 * \b esIMX500_AE_SetAGCInitial sets the digital AGC initial value
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inInitial       Digital AGC initial value
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetAGCInitial(esDeviceHandle inDevice,
                                       uint8 inInitial);

/**
 * \b esIMX500_AE_GetAGCMin retrieves the AGC minimum value
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outMin          AGC minimum value (a unit of 0.3 dB)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetAGCMin(esDeviceHandle inDevice, uint8 *outMin);

/**
 * \b esIMX500_AE_SetAGCMin sets the AGC minimum value
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inMin           AGC minimum value (a unit of 0.3 dB)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetAGCMin(esDeviceHandle inDevice, uint8 inMin);

/**
 * \b esIMX500_AE_GetAGCInitial retrieves the AGC Control Region 1 value
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outGain1Type1   AGC Control Region 1
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetAGCGain1Type1(esDeviceHandle inDevice,
                                          uint8 *outGain1Type1);

/**
 * \b esIMX500_AE_SetAGCGain1Type1 sets the AGC Control Region 1 value
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inGain1Type1    AGC Control Region 1
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetAGCGain1Type1(esDeviceHandle inDevice,
                                          uint8 inGain1Type1);

/**
 * \b esIMX500_AE_GetSetting retrieves the shutter and gain values determined by
 * the AE.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outShutter      Shutter Time (Unit : usec)
 * @param[out]    outAnalogGain   Analog gain  (Unit : Gain)
 * @param[out]    outDigitalGain  Digital gain (Unit : Gain)
 * @param[out]    outPGAGain      Digital AGC  (Unit : Gain)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetSetting(esDeviceHandle inDevice, uint32 *outShutter,
                                    uint16 *outAnalogGain,
                                    uint16 *outDigitalGain, uint8 *outPGAGain);

/**
 * \b esIMX500_AE_GetFLCMode retrieves the AE Flicker-less mode
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outFLCMode      Flicker-less mode (Monitoring mode) 0: AUTO
 * Automatically detects flicker and enters flicker correction behavior., 1:50Hz
 * Flicker-less (startup) It rises in 50Hz flicker correction state when
 * PowerOn., 2:60Hz Flicker-less (startup) It rises in 60Hz flicker correction
 * state when PowerOn., 3:50Hz Flicker-less (forced) The flicker compensation of
 * 50Hz is always done., 4:60Hz Flicker-less (forced) The flicker compensation
 * of 60Hz is always done., 5:50Hz Flicker-less (fixed) It transitions to 50Hz
 * flicker correction state during flicker-less mode transition., 6:60Hz
 * Flicker-less (fixed) It transitions to the 60Hz flicker correction state
 * during the flicker-less mode transiti
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetFLCMode(esDeviceHandle inDevice, uint8 *outFLCMode);

/**
 * \b esIMX500_AE_SetFLCMode sets the AGC Control Region 1 value
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFLCMode       Flicker-less mode (Monitoring mode) 0: AUTO
 * Automatically detects flicker and enters flicker correction behavior., 1:50Hz
 * Flicker-less (startup) It rises in 50Hz flicker correction state when
 * PowerOn., 2:60Hz Flicker-less (startup) It rises in 60Hz flicker correction
 * state when PowerOn., 3:50Hz Flicker-less (forced) The flicker compensation of
 * 50Hz is always done., 4:60Hz Flicker-less (forced) The flicker compensation
 * of 60Hz is always done., 5:50Hz Flicker-less (fixed) It transitions to 50Hz
 * flicker correction state during flicker-less mode transition., 6:60Hz
 * Flicker-less (fixed) It transitions to the 60Hz flicker correction state
 * during the flicker-less mode transiti
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetFLCMode(esDeviceHandle inDevice, uint8 inFLCMode);

/**
 * \b esIMX500_AE_GetUserShutterSettting retrieves ae user shutter
 * value for mode 0
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outValue        Preset shutter settings for preset mode 0.
 * Setting value/10000 (s) will be exposure time
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetUserShutterSettting(esDeviceHandle inDevice,
                                                uint16 *outValue);

/**
 * \b esIMX500_AE_SetUserShutterSettting sets ae user shutter
 * value for mode 0
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inValue         Preset shutter settings for preset mode 0.
 * Setting value/10000 (s) will be exposure time
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetUserShutterSettting(esDeviceHandle inDevice,
                                                uint16 inValue);

/**
 * \b esIMX500_AE_GetUserAGCSetting retrieves ae user shutter
 * value for mode 0
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outValue        Preset AGC settings for preset mode 0.
 * Specifies the AGC gain increment from Agcmingain in 0.3 dB increments.
 * (Agcmingain + Setting value) * 0.3 is the AGC output gain (dB)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetUserAGCSetting(esDeviceHandle inDevice,
                                           uint8 *outValue);

/**
 * \b esIMX500_AE_SetUserAGCSetting sets ae user shutter
 * value for mode 0
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inValue         Preset AGC settings for preset mode 0.
 * Specifies the AGC gain increment from Agcmingain in 0.3 dB increments.
 * (Agcmingain + Setting value) * 0.3 is the AGC output gain (dB)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetUserAGCSetting(esDeviceHandle inDevice,
                                           uint8 inValue);

/**
 * \b esIMX500_AE_GetTargetBrightness retrieves the target value for brightness
 * (Covergence Luminance)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outValue        Covergence Luminance setting
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetTargetBrightness(esDeviceHandle inDevice,
                                             uint16 *outValue);

/**
 * \b esIMX500_AE_SetTargetBrightness sets the target value for brightness
 * (Covergence Luminance)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inValue         Covergence Luminance setting
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetTargetBrightness(esDeviceHandle inDevice,
                                             uint16 inValue);

/**
 * \b esIMX500_AE_GetEVCorrection retrieves the EV compensation mode value.
 * Mode value table:
 *  -6=-2EV, -5=-5/3EV, -4=-4/3EV, -3=-1EV, -2=-2/3EV, -1=-1/3EV
 *  0=OFF
 *  1=1/3EV, 2=2/3EV, 3=1EV, 4=4/3EV, 5=5/3EV, 6=2EV
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outValue        EV compensation mode value (-6 <= value <= 6)
 * @param[out]    outPGains       EV correction amount
 * (ES_IMX500_ISP_EV_GAIN_NUM(=6) values : P1_3...P6_3  Can be NULL to skip)
 * @param[out]    outMGains       EV correction amount
 * (ES_IMX500_ISP_EV_GAIN_NUM(=6) values : M1_3...M6_3  Can be NULL to skip)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetEVCorrection(esDeviceHandle inDevice,
                                         int8 *outValue, uint8 *outPGains,
                                         uint8 *outMGains);

/**
 * \b esIMX500_AE_SetEVCorrection sets the EV compensation mode value.
 * Mode value table:
 *  -6=-2EV, -5=-5/3EV, -4=-4/3EV, -3=-1EV, -2=-2/3EV, -1=-1/3EV
 *  0=OFF
 *  1=1/3EV, 2=2/3EV, 3=1EV, 4=4/3EV, 5=5/3EV, 6=2EV
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    inValue         EV compensation mode value (-6 <= value <= 6)
 * @param[in]     inPGains        EV correction amount
 * (ES_IMX500_ISP_EV_GAIN_NUM(=6) values : P1_3...P6_3  Can be NULL to skip)
 * @param[in]     inMGains        EV correction amount
 * (ES_IMX500_ISP_EV_GAIN_NUM(=6) values : M1_3...M6_3  Can be NULL to skip)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetEVCorrection(esDeviceHandle inDevice, int8 inValue,
                                         const uint8 *inPGains,
                                         const uint8 *inMGains);

/**
 * \b esIMX500_AE_GetConvergenceSpeed retrieves the AE convergence speed.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outValue        AE Convergence speed setting (Increasing the
 * value slows the convergence speed of the AE. The firstest value is 10 and 10
 * or less will be the same operation as 10)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_GetConvergenceSpeed(esDeviceHandle inDevice,
                                             uint8 *outValue);

/**
 * \b esIMX500_AE_GetConvergenceSpeed sets the AE convergence speed.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inValue         AE Convergence speed setting (Increasing the
 * value slows the convergence speed of the AE. The firstest value is 10 and 10
 * or less will be the same operation as 10)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AE_SetConvergenceSpeed(esDeviceHandle inDevice,
                                             uint8 inValue);

// Sensor Gain and Exposure
/**
 * \b esIMX500_GetIntegTime retrieves the coarse integration time of the sensor.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outLines        Coarse integration time (Unit : lines)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetIntegTime(esDeviceHandle inDevice, uint16 *outLines);

/**
 * \b esIMX500_SetIntegTime sets the coarse integration time of the sensor.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inLines         Coarse integration time (Unit : lines)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetIntegTime(esDeviceHandle inDevice, uint16 inLines);

/**
 * \b esIMX500_GetAnalogGain retrieves the analog gain for all color (channels).
 * Gain[times] = C0 / (C1 - Analog gain code)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outGain         Analog gain code (Range: 0 to 978)
 * @param[out]    outC0           C0 constant for Analog gain
 * @param[out]    outC1           C1 constant for Analog gain
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetAnalogGain(esDeviceHandle inDevice, uint16 *outGain,
                                    int16 *outC0, int16 *outC1);

/**
 * \b esIMX500_SetAnalogGain sets the digital analog for all color (channels).
 * Gain[times] = C0 / (C1 - Analog gain code)
 * (C0 and C1 can be retrieved by \b esIMX500_GetAnalogGain)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inGain          Analog gain code (Range: 0 to 978)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetAnalogGain(esDeviceHandle inDevice, uint16 inGain);

/**
 * \b esIMX500_GetDigitalGain retrieves the digital gain for all color
 * (channels). Gain[times] = Digital gain[15:8] + Digital gain[7:0] / 256
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outGain         Digital gain (Range: 0x0100 to 0xFFF.
 * 0-23.9dB)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GetDigitalGain(esDeviceHandle inDevice, uint16 *outGain);

/**
 * \b esIMX500_SetDigitalGain sets the digital gain for all color (channels).
 * Gain[times] = Digital gain[15:8] + Digital gain[7:0] / 256
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inGain          Digital gain (Range: 0x0100 to 0xFFF.
 * 0-23.9dB)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_SetDigitalGain(esDeviceHandle inDevice, uint16 inGain);

// PGA : Programmable Gain Amplifier
/**
 * \b esIMX500_PGA_GetGain retrieves the PGA gain value for all color
 * (channels).
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outGain         PGA Gain value (U3.5 Range: 0x20 to 0xFF.
 * 0-18.0dB)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_PGA_GetGain(esDeviceHandle inDevice, uint8 *outGain);

/**
 * \b esIMX500_PGA_SetGain sets the PGA gain for all color (channels).
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inGain          PGA Gain value (U3.5 Range: 0x20 to 0xFF.
 * 0-18.0dB)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_PGA_SetGain(esDeviceHandle inDevice, uint8 inGain);

// WBG : White Balance Gain
/**
 * \b esIMX500_WBG_Get retrieves the white balance manual gain value.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outR            White balance gain manual value R  (U4.8)
 * @param[out]    outGR           White balance gain manual value GR (U4.8)
 * @param[out]    outGB           White balance gain manual value GB (U4.8)
 * @param[out]    outB            White balance gain manual value B  (U4.8)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_WBG_Get(esDeviceHandle inDevice, uint16 *outR,
                              uint16 *outGR, uint16 *outGB, uint16 *outB);

/**
 * \b esIMX500_WBG_Set sets the white balance manual gain value.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inR             White balance gain manual value R  (U4.8)
 * @param[in]     inGR            White balance gain manual value GR (U4.8)
 * @param[in]     inGB            White balance gain manual value GB (U4.8)
 * @param[in]     inB             White balance gain manual value B  (U4.8)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_WBG_Set(esDeviceHandle inDevice, uint16 inR, uint16 inGR,
                              uint16 inGB, uint16 inB);

/**
 * \b esIMX500_WBG_GetGainThroughMode retrieves Gain-through mode for white
 * balance. Gain-through mode 0: Normal processing 1: Gain Through (Gain = 1.0)
 *  If a value greater than 1 is set, treat it as 1"
 *  (WBGAIN_THMODE 0xDB45)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outMode         Gain-through mode
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_WBG_GetGainThroughMode(esDeviceHandle inDevice,
                                             uint8 *outMode);

/**
 * \b esIMX500_WBG_SetGainThroughMode retrieves Gain-through mode for white
 * balance. Gain-through mode 0: Normal processing 1: Gain Through (Gain = 1.0)
 *  If a value greater than 1 is set, treat it as 1"
 *  (WBGAIN_THMODE 0xDB45)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inMode          Gain-through mode
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_WBG_SetGainThroughMode(esDeviceHandle inDevice,
                                             uint8 inMode);

// AWB control
/**
 * \b esIMX500_AWB_GetMode retrieves the AWB (Auto White Balance) mode.
 * ATW (Auto Tracking White Balance) mode performs white balance control
 * automatically. In the ATW mode, AWB indoor outdoor judgement mode can
 * be selected
 * AWB Mode
 *  [3:0] = [AWB mode] 0: ATW mode, 2: Hold mode
 *  [5:4] = [AWB Indoor outdoor judgement mode] 0:Indoor, 1:Outdoor, 2:Automatic
 * switching
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outMode         AWB mode value
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AWB_GetMode(esDeviceHandle inDevice, uint8 *outMode);

/**
 * \b esIMX500_AWB_SetMode sets the AWB (Auto White Balance) mode.
 * ATW (Auto Tracking White Balance) mode performs white balance control
 * automatically. In the ATW mode, AWB indoor outdoor judgement mode can
 * be selected
 * AWB Mode
 *  [3:0] = [AWB mode] 0: ATW mode, 2: Hold mode
 *  [5:4] = [AWB Indoor outdoor judgement mode] 0:Indoor, 1:Outdoor, 2:Automatic
 * switching
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inMode          AWB mode value
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AWB_SetMode(esDeviceHandle inDevice, uint8 inMode);

/**
 * \b esIMX500_AWB_GetGainStep retrieves a gain step value for AWB (Auto White
 * Balance) mode. Aim near-area gain step (for indoor and ATW mode) 1: Obtain
 * gain from calculated AIM 2 to FFh: The higher the value, the smaller the
 * change from the previous gain. If 0 is set, treat as 1
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outValue        Aim near-area gain step (for indoor and ATW
 * mode)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AWB_GetGainStep(esDeviceHandle inDevice, uint8 *outValue);

/**
 * \b esIMX500_AWB_SetGainStep sets a gain step value for AWB (Auto White
 * Balance) mode. Aim near-area gain step (for indoor and ATW mode) 1: Obtain
 * gain from calculated AIM 2 to FFh: The higher the value, the smaller the
 * change from the previous gain. If 0 is set, treat as 1
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inValue         Aim near-area gain step (for indoor and ATW
 * mode)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AWB_SetGainStep(esDeviceHandle inDevice, uint8 inValue);

/**
 * \b esIMX500_AWB_GetPreAdjModes retrieves the AWB pre-white balance
 * adjustment modes.
 * Adjustment sub-mode
 * 0: Stop
 * 1: 3200K Gain calculation instruction
 * 2: 3200K Gain calculation end
 * 3: 5800K Gain calculation instruction
 * 4: 5800K Gain calculation end
 * 5-0xFE: Not applicable
 * 0xFF: OPD Error
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outMode         Adjustment mode (0: Adjustment off mode. 1:
 * Pre-white balance adjustment mode)
 * @param[out]    outSubMode      Adjustment sub-mode (Valid only when pre-white
 * balance mode is enabled)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AWB_GetPreAdjModes(esDeviceHandle inDevice,
                                         uint8 *outMode, uint8 *outSubMode);

/**
 * \b esIMX500_AWB_GetPreAdjModes retrieves the AWB pre-white balance
 * adjustment modes.
 * Adjustment sub-mode
 * 0: Stop
 * 1: 3200K Gain calculation instruction
 * 2: 3200K Gain calculation end
 * 3: 5800K Gain calculation instruction
 * 4: 5800K Gain calculation end
 * 5-0xFE: Not applicable
 * 0xFF: OPD Error
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inMode          Adjustment mode (0: Adjustment off mode. 1:
 * Pre-white balance adjustment mode)
 * @param[in]     inSubMode       Adjustment sub-mode (Valid only when pre-white
 * balance mode is enabled)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AWB_SetPreAdjModes(esDeviceHandle inDevice, uint8 inMode,
                                         uint8 inSubMode);

/**
 * \b esIMX500_AWB_Get5800KFactors retrieves the AWB pre-white balance
 * 5800K normalization factors
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outFactorR      5800K normalization factor R (U4.12 1.0 = 0x
 * 1000)
 * @param[out]    outFactorB      5800K normalization factor B (U4.12 1.0 = 0x
 * 1000)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AWB_Get5800KFactors(esDeviceHandle inDevice,
                                          uint16 *outFactorR,
                                          uint16 *outFactorB);

/**
 * \b esIMX500_AWB_Set5800KFactors sets the AWB pre-white balance
 * 5800K normalization factors
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFactorR       5800K normalization factor R (U4.12 1.0 = 0x
 * 1000)
 * @param[in]     inFactorB       5800K normalization factor B (U4.12 1.0 = 0x
 * 1000)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AWB_Set5800KFactors(esDeviceHandle inDevice,
                                          uint16 inFactorR, uint16 inFactorB);

/**
 * \b esIMX500_AWB_Get3200KGains retrieves the AWB pre-white balance
 * 3800K gains
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outGainR        3200K gain R (U4.8 1.0 = 0x 100)
 * @param[out]    outGainB        3200K gain B (U4.8 1.0 = 0x 100)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AWB_Get3200KGains(esDeviceHandle inDevice,
                                        uint16 *outGainR, uint16 *outGainB);

/**
 * \b esIMX500_AWB_Set3200KGains sets the AWB pre-white balance
 * 3800K gains
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inGainR         3200K gain R (U4.8 1.0 = 0x 100)
 * @param[in]     inGainB         3200K gain B (U4.8 1.0 = 0x 100)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AWB_Set3200KGains(esDeviceHandle inDevice, uint16 inGainR,
                                        uint16 inGainB);

/**
 * \b esIMX500_AWB_Get retrieves the AWB gain values.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outR            White Balance Gain R
 * @param[out]    outGR           White Balance Gain GR
 * @param[out]    outGB           White Balance Gain GB
 * @param[out]    outB            White Balance Gain B
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AWB_Get(esDeviceHandle inDevice, uint16 *outR,
                              uint16 *outGR, uint16 *outGB, uint16 *outB);

/**
 * \b esIMX500_AWB_Set sets the AWB gain values.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inR             White Balance Gain R
 * @param[in]     inGR            White Balance Gain GR
 * @param[in]     inGB            White Balance Gain GB
 * @param[in]     inB             White Balance Gain B
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_AWB_Set(esDeviceHandle inDevice, uint16 inR, uint16 inGR,
                              uint16 inGB, uint16 inB);

// DMS : Demosaic
// No control

// CCM : Color Correction Matrix
/**
 * \b esIMX500_CCM_GetEnable retrieves the color correction on/off setting.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outEnable       Color correction on/off (false:OFF, true:ON)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_CCM_GetEnable(esDeviceHandle inDevice, bool *outEnable);

/**
 * \b esIMX500_CCM_SetEnable sets the color correction on/off setting.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inEnable        Color correction on/off (0:OFF, 1:ON)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_CCM_SetEnable(esDeviceHandle inDevice, bool inEnable);

/**
 * \b esIMX500_CCM_GetMatrix retrieves the color correction matrix.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outMatrix       Color correction matrix
 * coefficient(6=ES_IMX500_ISP_LMTX_VAL_NUM values. S2.7)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_CCM_GetMatrix(esDeviceHandle inDevice, uint16 *outMatrix);

/**
 * \b esIMX500_CCM_SetMatrix sets the color correction matrix.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inMatrix        Color correction matrix
 * coefficient(6=ES_IMX500_ISP_LMTX_VAL_NUM values. S2.7)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_CCM_SetMatrix(esDeviceHandle inDevice,
                                    const uint16 *inMatrix);

// GMC : Gamma Correction
/**
 * \b esIMX500_GMC_GetEnable retrieves the gamma correction on/off setting.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outEnable       Gamma correction on/off (0:OFF, 1:ON)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GMC_GetEnable(esDeviceHandle inDevice, bool *outEnable);

/**
 * \b esIMX500_GMC_SetEnable sets the gamma correction on/off setting.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inEnable        Gamma correction on/off (0:OFF, 1:ON)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GMC_SetEnable(esDeviceHandle inDevice, bool inEnable);

/**
 * \b esIMX500_GMC_GetKnotPoints retrieves the gamma correction KNOT points.
 * 43 knot points x 3ch = 129 points in total
 * 0xD958 - 0xD850 = 0x108 = 264bytes / 4 = 66 uint32 entries =
 * ES_IMX500_ISP_GMC_UINT32_NUM
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outKnotPoints   Gamma correction KNOT Points data(129 points
 * in total)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GMC_GetKnotPoints(esDeviceHandle inDevice,
                                        uint32 *outKnotPoints);

/**
 * \b esIMX500_GMC_SetKnotPoints sets the gamma correction KNOT points.
 * 43 knot points x 3ch = 129 points in total
 * 0xD958 - 0xD850 = 0x108 = 264bytes / 4 = 66 uint32 entries =
 * ES_IMX500_ISP_GMC_UINT32_NUM
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inKnotPoints    Gamma correction KNOT Points data(129 points
 * in total)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GMC_SetKnotPoints(esDeviceHandle inDevice,
                                        const uint32 *inKnotPoints);

// HUE : Hue and Gain Control
/**
 * \b esIMX500_HUE_GetSaturationAdjustments retrieves
 * the Saturation Adjustment coefficient.
 * 0xD960 - 0xD978 = 0x18 = 24bytes / 4 = 6 uint32 entries =
 * ES_IMX500_ISP_HUE_UINT32_NUM
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outAdjustments  Saturation Adjustment coefficient
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_HUE_GetSaturationAdjustments(esDeviceHandle inDevice,
                                                   uint32 *outAdjustments);

/**
 * \b esIMX500_HUE_SetSaturationAdjustments sets
 * the Saturation Adjustment coefficient.
 * 0xD960 - 0xD978 = 0x18 = 24bytes / 4 = 6 uint32 entries =
 * ES_IMX500_ISP_HUE_UINT32_NUM
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inAdjustments   Saturation Adjustment coefficient
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_HUE_SetSaturationAdjustments(esDeviceHandle inDevice,
                                                   const uint32 *inAdjustments);

// Y-Gamma
/**
 * \b esIMX500_YGM_GetMode retrieves the Y-Gamma correction mode.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outMode         Y Gamma mode (0: x2mode, 1: x1mode)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_YGM_GetMode(esDeviceHandle inDevice, uint8 *outMode);

/**
 * \b esIMX500_YGM_SetMode sets the Y-Gamma correction mode.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inMode          Y Gamma mode (0: x2mode, 1: x1mode)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_YGM_SetMode(esDeviceHandle inDevice, uint8 inMode);

/**
 * \b esIMX500_YGM_GetKnotPoints retrieves the Y-Gamma correction KNOT points.
 * (17 points in total)
 * 0xD83C - 0xD828 = 0x14 = 20bytes / 4 = 5 uint32 entries =
 * ES_IMX500_ISP_YGAMMA_UINT32_NUM
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outKnotPoints   Y-Gamma correction KNOT Points data(17 points
 * in total)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_YGM_GetKnotPoints(esDeviceHandle inDevice,
                                        uint32 *outKnotPoints);

/**
 * \b esIMX500_YGM_SetKnotPoints sets the Y-Gamma correction KNOT points.
 * 0x000-0x1FF (512 points in total)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inKnotPoints    Y-Gamma correction KNOT Points data(17 points
 * in total)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_YGM_SetKnotPoints(esDeviceHandle inDevice,
                                        const uint32 *inKnotPoints);

// DWP : Dewarp
/**
 * \b esIMX500_DWP_GetScaling retrieves the scaling parameter of the dewarp
 * module.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outHOffset      Horizontal offset value for virtual corrected
 * image (0-4056)
 * @param[out]    outVOffset      Vertical offset value for virtual corrected
 * image (0-3040)
 * @param[out]    outHSize        Horizontal clip value (width) for virtual
 * corrected image (0-4056)
 * @param[out]    outVSize        Vertical clip value (height) for virtual
 * corrected image (0-3040)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DWP_GetScaling(esDeviceHandle inDevice,
                                     uint16 *outHOffset, uint16 *outVOffset,
                                     uint16 *outHSize, uint16 *outVSize);

/**
 * \b esIMX500_DWP_SetScaling sets the scaling parameter of the dewarp
 * module.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inHOffset       Horizontal offset value for virtual corrected
 * image (0-4056)
 * @param[in]     inVOffset       Vertical offset value for virtual corrected
 * image (0-3040)
 * @param[in]     inHSize         Horizontal clip value (width) for virtual
 * corrected image (0-4056)
 * @param[in]     inVSize         Vertical clip value (height) for virtual
 * corrected image (0-3040)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DWP_SetScaling(esDeviceHandle inDevice, uint16 inHOffset,
                                     uint16 inVOffset, uint16 inHSize,
                                     uint16 inVSize);

/**
 * \b esIMX500_DWP_GetPPFLevel retrieves the poly phase filter for scale
 * for the dewarp
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outHLevel       PolyPhaseFilter for scaling horizontal level
 * (U2.6 0.0 < value <= 3.0)
 * @param[out]    outVLevel       PolyPhaseFilter for scaling vertical level
 * (U2.6 0.0 < value <= 3.0)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DWP_GetPPFLevel(esDeviceHandle inDevice, uint8 *outHLevel,
                                      uint8 *outVLevel);

/**
 * \b esIMX500_DWP_SetPPFLevel retrieves the poly phase filter for scale
 * for the dewarp
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inHLevel        PolyPhaseFilter for scaling horizontal level
 * (U2.6 0.0 < value <= 3.0)
 * @param[in]     inVLevel        PolyPhaseFilter for scaling vertical level
 * (U2.6 0.0 < value <= 3.0)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DWP_SetPPFLevel(esDeviceHandle inDevice, uint8 inHLevel,
                                      uint8 inVLevel);

/**
 * \b esIMX500_DWP_GetMode retrieves the Dewarp control point mode.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outMode         Distortion correction (Control point mode) (0:
 * disabled, 1: enabled)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DWP_GetMode(esDeviceHandle inDevice, uint8 *outMode);

/**
 * \b esIMX500_DWP_SetMode sets the Dewarp control point mode.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inMode          Distortion correction (Control point mode) (0:
 * disabled, 1: enabled)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DWP_SetMode(esDeviceHandle inDevice, uint8 inMode);

/**
 * \b esIMX500_DWP_GetOptValue retrieves the Dewarp control point mode.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outOptValue     Magnification for converting the scaled image
 * to the output image. The maximum value is 128 (1.0 times)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DWP_GetOptValue(esDeviceHandle inDevice,
                                      uint8 *outOptValue);

/**
 * \b esIMX500_DWP_SetOptValue sets the Dewarp control point mode.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inOptValue      Magnification for converting the scaled image
 * to the output image. The maximum value is 128 (1.0 times)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DWP_SetOptValue(esDeviceHandle inDevice,
                                      uint8 inOptValue);
ES_API_ERROR esIMX500_DWP_UpdateControlPoints(esDeviceHandle inDevice,
                                              void *inData, size_t inDataSize);

// LEV : Level Adjust
/**
 * \b esIMX500_LEV_GetNormalizationParameters retrieves normalization parameters
 * of sensor output
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inDNN           Number of DNN (0...2)
 * @param[in]     inCH            LEV Channel (0...2)
 * @param[out]    outValue        Normalized value
 * @param[out]    outShift        Normalized right shift (0:0bit shift, 1:1bit
 * shit)
 * @param[out]    outClipMax      Normalized clip value max
 * @param[out]    outClipMin      Normalized clip value min
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LEV_GetNormalizationParameters(
    esDeviceHandle inDevice, uint8 inDNN, uint8 inCH, uint16 *outValue,
    uint8 *outShift, uint16 *outClipMax, uint16 *outClipMin);

/**
 * \b esIMX500_LEV_SetNormalizationParameters sets normalization parameters
 * of sensor output
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inDNN           Number of DNN (0...2)
 * @param[in]     inCH            LEV Channel (0...2)
 * @param[in]     inValue         Normalized value
 * @param[in]     inShift         Normalized right shift (0:0bit shift, 1:1bit
 * shit)
 * @param[in]     inClipMax       Normalized clip value max
 * @param[in]     inClipMin       Normalized clip value min
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LEV_SetNormalizationParameters(
    esDeviceHandle inDevice, uint8 inDNN, uint8 inCH, uint16 inValue,
    uint8 inShift, uint16 inClipMax, uint16 inClipMin);

/**
 * \b esIMX500_LEV_GetYCConversionFactors retrieves the YC conversion factor
 * of the level correction
 * 12 Conversion coefficients in total
 * 0xD61C - 0xD604 = 0x18 = 24bytes / 4 = 6 uint32 entries =
 * ES_IMX500_ISP_PL_YCMTX_UINT32_NUM
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outFactors      YC conversion factor (12 coefficients. S1.10
 * and S8.4)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LEV_GetYCConversionFactors(esDeviceHandle inDevice,
                                                 uint32 *outFactors);

/**
 * \b esIMX500_LEV_SetYCConversionFactors sets the YC conversion factor
 * of the level correction
 * 12 Conversion coefficients in total
 * 0xD61C - 0xD604 = 0x18 = 24bytes / 4 = 6 uint32 entries =
 * ES_IMX500_ISP_PL_YCMTX_UINT32_NUM
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFactors       YC conversion factor (12 coefficients. S1.10
 * and S8.4)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LEV_SetYCConversionFactors(esDeviceHandle inDevice,
                                                 const uint32 *inFactors);

/**
 * \b esIMX500_LEV_GetYCConversionYClipValues retrieves clip values for Y
 * signals of YC conversion. (LEV_PL_YCMTRX_Y_CLIP : 0xD61C)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outYClipMin     Minimum clip value for Y signal of YC
 * conversion (S8.0)
 * @param[out]    outYClipMax     Maximum clip value for Y signal of YC
 * conversion (S8.0)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LEV_GetYCConversionYClipValues(esDeviceHandle inDevice,
                                                     int16 *outYClipMin,
                                                     int16 *outYClipMax);

/**
 * \b esIMX500_LEV_SetYCConversionYClipValues sets clip values for Y signals of
 * YC conversion (LEV_PL_YCMTRX_Y_CLIP : 0xD61C)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    inYClipMin      Minimum clip value for Y signal of YC
 * conversion (S8.0)
 * @param[out]    inYClipMax      Maximum clip value for Y signal of YC
 * conversion (S8.0)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LEV_SetYCConversionYClipValues(esDeviceHandle inDevice,
                                                     int16 inYClipMin,
                                                     int16 inYClipMax);

/**
 * \b esIMX500_LEV_GetYAdditionValue retrieves addition value for Y signal that
 * is for latter stage output in pipeline of signal processing.
 * (LEV_PL_NORM_YP_YADD : 0xD62A)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outValue        Addition value for Y signal (S8.0)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LEV_GetYAdditionValue(esDeviceHandle inDevice,
                                            int16 *outValue);

/**
 * \b esIMX500_LEV_SetYAdditionValue retrieves addition value for Y signal that
 * is for latter stage output in pipeline of signal processing.
 * (LEV_PL_NORM_YP_YADD : 0xD62A)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    inValue         Addition value for Y signal (S8.0)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LEV_SetYAdditionValue(esDeviceHandle inDevice,
                                            int16 inValue);

/**
 * \b esIMX500_LEV_GetYClipValues retrieves clip values for Y signals that is
 * for output to MDET and FDET. (LEV_PL_NORM_YP_CLIP : 0xD62C)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outYClipMin     Minimum clip value for Y signal that is for
 * output to MDET and FDET (S8.0)
 * @param[out]    outYClipMax     Maximum clip value for Y signal that is for
 * output to MDET and FDET (S8.0)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LEV_GetYClipValues(esDeviceHandle inDevice,
                                         int16 *outYClipMin,
                                         int16 *outYClipMax);

/**
 * \b esIMX500_LEV_SetYClipValues sets clip values for Y signals that is for
 * output to MDET and FDET. (LEV_PL_NORM_YP_CLIP : 0xD62C)
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    inYClipMin      Minimum clip value for Y signal that is for
 * output to MDET and FDET (S8.0)
 * @param[out]    inYClipMax      Maximum clip value for Y signal that is for
 * output to MDET and FDET (S8.0)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LEV_SetYClipValues(esDeviceHandle inDevice,
                                         int16 inYClipMin, int16 inYClipMax);

/**
 * \b esIMX500_LEV_GetYUVClipValues retrieves clip values for Y/CB/CR signals
 * that is for output to YUV.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inDNN           Number of DNN (0...2)
 * @param[out]    outYMClipMin    Minimum clip value for Y signal that is for
 * output to YUV
 * @param[out]    outYMClipMax    Maximum clip value for Y signal that is for
 * output to YUV
 * @param[out]    outCBClipMin    Minimum clip value for CB signal that is for
 * output to YUV
 * @param[out]    outCBClipMax    Maximum clip value for CB signal that is for
 * output to YUV
 * @param[out]    outCRClipMin    Minimum clip value for CR signal that is for
 * output to YUV
 * @param[out]    outCRClipMax    Maximum clip value for CR signal that is for
 * output to YUV
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LEV_GetYUVClipValues(
    esDeviceHandle inDevice, uint8 inDNN, int16 *outYMClipMin,
    int16 *outYMClipMax, int16 *outCBClipMin, int16 *outCBClipMax,
    int16 *outCRClipMin, int16 *outCRClipMax);

/**
 * \b esIMX500_LEV_SetYUVClipValues sets clip values for Y/CB/CR signals that is
 * for output to YUV.
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inDNN           Number of DNN (0...2)
 * @param[in]     inYMClipMin     Minimum clip value for Y signal that is for
 * output to YUV
 * @param[in]     inYMClipMax     Maximum clip value for Y signal that is for
 * output to YUV
 * @param[in]     inCBClipMin     Minimum clip value for CB signal that is for
 * output to YUV
 * @param[in]     inCBClipMax     Maximum clip value for CB signal that is for
 * output to YUV
 * @param[in]     inCRClipMin     Minimum clip value for CR signal that is for
 * output to YUV
 * @param[in]     inCRClipMax     Maximum clip value for CR signal that is for
 * output to YUV
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_LEV_SetYUVClipValues(esDeviceHandle inDevice, uint8 inDNN,
                                           int16 inYMClipMin, int16 inYMClipMax,
                                           int16 inCBClipMin, int16 inCBClipMax,
                                           int16 inCRClipMin,
                                           int16 inCRClipMax);

// ROT : Crop, Rotation and Scaling
/**
 * \b esIMX500_ROT_GetRotation retrieves the angle of the ISP output image.
 * Angle:
 * 0 : 0   degree
 * 1 : 90  degree
 * 2 : 180 degree
 * 3 : 270 degree
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outAngle        Angle of the ISP output image
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_ROT_GetRotation(esDeviceHandle inDevice, uint8 *outAngle);

/**
 * \b esIMX500_ROT_SetRotation sets the angle of the ISP output image.
 * Angle:
 * 0 : 0   degree
 * 1 : 90  degree
 * 2 : 180 degree
 * 3 : 270 degree
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inAngle         Angle of the ISP output image
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_ROT_SetRotation(esDeviceHandle inDevice, uint8 inAngle);

// GPH : Grouped Parameter Hold
/**
 * \b esIMX500_GPH_GetParamHold retrieves the grouped parameter hold status
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outHold         Hold status (0: no hold, 1: hold)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GPH_GetParamHold(esDeviceHandle inDevice, uint8 *outHold);

/**
 * \b esIMX500_GPH_GetParamHold sets the grouped parameter hold status
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inHold          Hold status (0: no hold, 1: hold)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GPH_SetParamHold(esDeviceHandle inDevice, uint8 inHold);

/**
 * \b esIMX500_GPH_FW_GetSetting retrieves the fW grouped parameter hold setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outSetting      GPH Setting (0:GRP_PARAM_HOLD,
 * 1:DD_GRP_PARAM_HOLD_PDH, 2:No GPH)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GPH_FW_GetSetting(esDeviceHandle inDevice,
                                        uint8 *outSetting);

/**
 * \b esIMX500_GPH_FW_SetSetting sets the fW grouped parameter hold setting
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inSetting       GPH Setting (0:GRP_PARAM_HOLD,
 * 1:DD_GRP_PARAM_HOLD_PDH, 2:No GPH)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GPH_FW_SetSetting(esDeviceHandle inDevice,
                                        uint8 inSetting);

/**
 * \b esIMX500_GPH_FW_GetParamHold retrieves the fW grouped parameter hold
 * status
 *
 * @param[in]     inDevice        Handle of the device
 * @param[out]    outHold         Hold status (0: no hold, 1: hold)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GPH_FW_GetParamHold(esDeviceHandle inDevice,
                                          uint8 *outHold);

/**
 * \b esIMX500_GPH_FW_SetParamHold sets the fW grouped parameter hold status
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inHold          Hold status (0: no hold, 1: hold)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_GPH_FW_SetParamHold(esDeviceHandle inDevice,
                                          uint8 inHold);

ES_API_ERROR esIMX500_GetYCMTRXValues(esDeviceHandle inDevice,
                                      ES_IMX500_YCMTRX index, uint32 *outValue);
ES_API_ERROR esIMX500_SetYCMTRXValues(esDeviceHandle inDevice,
                                      ES_IMX500_YCMTRX index, uint32 inValue);

ES_API_ERROR esIMX500_DBG_AWB_AE_Print(esDeviceHandle inDevice);
ES_API_ERROR esIMX500_DBG_SetNotificationFunctionDLog(void (*inFunc)(void *));
ES_API_ERROR esIMX500_DBG_SetPrintI2C(bool isDbg);

/**
 * \b esIMX500_ReadReg_8bit read value(8bit) of IMX500 register address
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inRegAddr       Register address of IMX500 for read
 * @param[out]    outValue8       Read Value
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_ReadReg_8bit(esDeviceHandle inDevice, uint16 inRegAddr,
                                   uint8 *outValue8);

/**
 * \b esIMX500_ReadReg_16bit read value(16bit) of IMX500 register address
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inRegAddr       Register address of IMX500 for read
 * @param[out]    outValue16      Read Value
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_ReadReg_16bit(esDeviceHandle inDevice, uint16 inRegAddr,
                                    uint16 *outValue16);

/**
 * \b esIMX500_ReadReg_32bit read value(32bit) of IMX500 register address
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inRegAddr       Register address of IMX500 for read
 * @param[out]    outValue32      Read Value
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_ReadReg_32bit(esDeviceHandle inDevice, uint16 inRegAddr,
                                    uint32 *outValue32);

/**
 * \b esIMX500_WriteReg_8bit write value(8bit) of IMX500 register address
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inRegAddr       Register address of IMX500 for write
 * @param[out]    outValue8       Write Value
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_WriteReg_8bit(esDeviceHandle inDevice, uint16 inRegAddr,
                                    uint8 outValue8);

/**
 * \b esIMX500_WriteReg_16bit write value(16bit) of IMX500 register address
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inRegAddr       Register address of IMX500 for write
 * @param[out]    outValue16      Write Value
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_WriteReg_16bit(esDeviceHandle inDevice, uint16 inRegAddr,
                                     uint16 outValue16);

/**
 * \b esIMX500_WriteReg_32bit write value(32bit) of IMX500 register address
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inRegAddr       Register address of IMX500 for write
 * @param[out]    outValue32      Write Value
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_WriteReg_32bit(esDeviceHandle inDevice, uint16 inRegAddr,
                                     uint32 outValue32);
#ifdef __cplusplus
}
#endif
#endif  // E_SDK_IMX500_H_
