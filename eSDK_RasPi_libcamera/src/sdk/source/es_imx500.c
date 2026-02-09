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

// Includes --------------------------------------------------------------------
#include "device/es_imx500.h"

#include <stdio.h>

#include "es_i2c.h"
#include "es_spi.h"
#include "hal_device.h"
#include "hal_esdk.h"
#include "imx500.h"

#define TOTAL_NUM_OF_IVTPX_CH (4)
// #define PIXEL_RATE_FOR_CALC_FRM_RATE            ((210000000 - 500000) *
// TOTAL_NUM_OF_IVTPX_CH)
#define VTPLL                     (2100000000)
#define DEF_VAL_DNN_MAX_RUN_TIME  (33)
#define FRM_LENGTH_LINES_SIZE_MAX (65535)

ES_IMX500_ISP_SETTING gSetting                = ES_IMX500_ISP_SETTING_2_BINNING;
uint32 gFPS                                   = 2997;
static void (*g_callbackFuncDebugI2C)(void *) = NULL;
// -----------------------------------------------------------------------------
//  esDeviceIsIMX500
// -----------------------------------------------------------------------------
ES_API_ERROR esDeviceIsIMX500(esDeviceHandle inDevice) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_Init
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Init(esDeviceHandle inDevice, uint32 inINCK) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  return hal_IMX500_Init(index, inINCK);
}

// -----------------------------------------------------------------------------
//
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_H_Shading_Set_For_Binning(esDeviceHandle inDevice) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DPC2D_ZAF_MIX_CMP_EN_M06, 0x01));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DPC2D_ZAF_MIX_CMP_EN_M07, 0x01));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, VGRAV_MANU_BYPASS, 0x00));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DTCMEM_2DS_DLY, 0x0000));

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, CIT_MARGIN_CU00, 0x16));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(
      i2cHandle, IMX500_I2C_ADDR, RG_DPC2DS_TOGGLE_HBLK_NUM_DUB, 0x0000));

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        RG_PSTSCL_HBLK_CLK_GATE_EN_DUB, 0x00));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN0_SUN_OFF_T0_UP_R, 0x000A));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN0_SUN_OFF_T0_DN_R, 0x012A));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN1_SUN_OFF_T0_UP_R, 0x0000));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN1_SUN_OFF_T0_DN_R, 0x0081));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN2_SUN_OFF_T0_UP_R, 0x0000));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN2_SUN_OFF_T0_DN_R, 0x0081));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN3_SUN_OFF_T0_UP_R, 0x0000));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN3_SUN_OFF_T0_DN_R, 0x0081));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DEFAULT_10BIT_WID07_R, 0x0031));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DEFAULT_10BIT_WID08_R, 0x0060));

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        WAIT_PIX_CNT_MAX_MODEA, 0x08));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        VSUNPLV_MODEA_OPB_VISIBLE_RNG0, 0x1E));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        VSUNPLV_MODEA_OPB_VISIBLE_RNG1, 0x1E));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        VSUNPLV_MODEA_OPB_VISIBLE_RNG2, 0x1E));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        VSUNPLV_MODEA_OPB_VISIBLE_RNG3, 0x1E));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        VSUNPLV_MODEA_OPB_VISIBLE_RNG4, 0x1E));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        VSUNPLV_MODEA_OPB_VISIBLE_RNG5, 0x1E));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, GLINK_ADTHR_EN, 0x02));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DGCLPDITHER_AGAINTH_EN_DUF, 0x01));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        ADTHRCLK_ADTHR_MODEB_DEF_RNG0, 0x68));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          HFR_10BIT_WID05_R, 0x003F));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          HFR_10BIT_WID07_R, 0x001C));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          HFR_10BIT_WID08_R, 0x003D));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          HFR_10BIT_WID10_R, 0x00A6));

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        SELBILM_MODEB_DEF_RNG0, 0x1D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        SELBILM_MODEB_DEF_RNG1, 0x1D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        SELBILM_MODEB_DEF_RNG2, 0x1D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        SELBILM_MODEB_DEF_RNG3, 0x23));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        SELBILM_MODEB_DEF_RNG4, 0x23));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(
      i2cHandle, IMX500_I2C_ADDR, DG_CM_XPC_PAC_S_DEFAULT_T1_UP_R, 0x0112));

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        WAIT_PIX_CNT_MAX_MODEB, 0x00));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG0, 0x28));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG1, 0x2D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG2, 0x2D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG3, 0x2D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG4, 0x2D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG5, 0x2D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG0, 0x04));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG1, 0x04));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG2, 0x04));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG3, 0x06));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG4, 0x06));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG5, 0x0C));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG6, 0x0C));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG7, 0x0C));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG0, 0x0010));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG1, 0x001A));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG2, 0x001A));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG3, 0x0027));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG4, 0x0027));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG5, 0x0044));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG6, 0x0044));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG7, 0x0044));

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_DEFAULT_RNG0, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_DEFAULT_RNG1, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_DEFAULT_RNG2, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_DEFAULT_RNG3, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_MODEB_DEF_RNG0, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_MODEB_DEF_RNG1, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_MODEB_DEF_RNG2, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_MODEB_DEF_RNG3, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEA_OPB_VISIBLE_RNG0, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEA_OPB_VISIBLE_RNG1, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEA_OPB_VISIBLE_RNG2, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEA_OPB_VISIBLE_RNG3, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEB_OPB_VISIBLE_RNG0, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEB_OPB_VISIBLE_RNG1, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEB_OPB_VISIBLE_RNG2, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEB_OPB_VISIBLE_RNG3, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_DEFAULT_RNG0, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_DEFAULT_RNG1, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_DEFAULT_RNG2, 0x21));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_DEFAULT_RNG3, 0x31));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_MODEB_DEF_RNG0, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_MODEB_DEF_RNG1, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_MODEB_DEF_RNG2, 0x21));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_MODEB_DEF_RNG3, 0x31));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEA_OPB_VISIBLE_RNG0, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEA_OPB_VISIBLE_RNG1, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEA_OPB_VISIBLE_RNG2, 0x21));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEA_OPB_VISIBLE_RNG3, 0x31));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEB_OPB_VISIBLE_RNG0, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEB_OPB_VISIBLE_RNG1, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEB_OPB_VISIBLE_RNG2, 0x21));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEB_OPB_VISIBLE_RNG3, 0x31));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_DEFAULT_RNG0, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_DEFAULT_RNG1, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_DEFAULT_RNG2, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_DEFAULT_RNG3, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_MODEB_DEF_RNG0, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_MODEB_DEF_RNG1, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_MODEB_DEF_RNG2, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_MODEB_DEF_RNG3, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEA_OPB_VISIBLE_RNG0, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEA_OPB_VISIBLE_RNG1, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEA_OPB_VISIBLE_RNG2, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEA_OPB_VISIBLE_RNG3, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEB_OPB_VISIBLE_RNG0, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEB_OPB_VISIBLE_RNG1, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEB_OPB_VISIBLE_RNG2, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEB_OPB_VISIBLE_RNG3, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_DEFAULT_RNG0, 0x55));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_DEFAULT_RNG1, 0x50));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_DEFAULT_RNG2, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_DEFAULT_RNG3, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_DEF_RNG0, 0x55));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_DEF_RNG1, 0x50));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_DEF_RNG2, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_DEF_RNG3, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEA_OPB_VISIBLE_RNG0, 0x55));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEA_OPB_VISIBLE_RNG1, 0x50));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEA_OPB_VISIBLE_RNG2, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEA_OPB_VISIBLE_RNG3, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_OPB_VISIBLE_RNG0, 0x55));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_OPB_VISIBLE_RNG1, 0x50));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_OPB_VISIBLE_RNG2, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_OPB_VISIBLE_RNG3, 0x4B));

  return ES_SUCCESS;
}

ES_API_ERROR esIMX500_H_Shading_Set_For_Other(esDeviceHandle inDevice) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DPC2D_ZAF_MIX_CMP_EN_M06, 0x01));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DPC2D_ZAF_MIX_CMP_EN_M07, 0x01));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, VGRAV_MANU_BYPASS, 0x00));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DTCMEM_2DS_DLY, 0x0000));

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, CIT_MARGIN_CU00, 0x16));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(
      i2cHandle, IMX500_I2C_ADDR, RG_DPC2DS_TOGGLE_HBLK_NUM_DUB, 0x0000));

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        RG_PSTSCL_HBLK_CLK_GATE_EN_DUB, 0x00));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN0_SUN_OFF_T0_UP_R, 0x000A));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN0_SUN_OFF_T0_DN_R, 0x012A));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN1_SUN_OFF_T0_UP_R, 0x0000));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN1_SUN_OFF_T0_DN_R, 0x0081));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN2_SUN_OFF_T0_UP_R, 0x0000));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN2_SUN_OFF_T0_DN_R, 0x0081));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN3_SUN_OFF_T0_UP_R, 0x0000));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SUNEN3_SUN_OFF_T0_DN_R, 0x0081));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DEFAULT_10BIT_WID07_R, 0x0026));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DEFAULT_10BIT_WID08_R, 0x006B));

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        WAIT_PIX_CNT_MAX_MODEA, 0x00));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        VSUNPLV_MODEA_OPB_VISIBLE_RNG0, 0x28));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        VSUNPLV_MODEA_OPB_VISIBLE_RNG1, 0x2D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        VSUNPLV_MODEA_OPB_VISIBLE_RNG2, 0x2D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        VSUNPLV_MODEA_OPB_VISIBLE_RNG3, 0x2D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        VSUNPLV_MODEA_OPB_VISIBLE_RNG4, 0x2D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        VSUNPLV_MODEA_OPB_VISIBLE_RNG5, 0x2D));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, GLINK_ADTHR_EN, 0x01));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DGCLPDITHER_AGAINTH_EN_DUF, 0x00));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        ADTHRCLK_ADTHR_MODEB_DEF_RNG0, 0x00));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          HFR_10BIT_WID05_R, 0x0049));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          HFR_10BIT_WID07_R, 0x0030));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          HFR_10BIT_WID08_R, 0x003B));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          HFR_10BIT_WID10_R, 0x00B0));

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        SELBILM_MODEB_DEF_RNG0, 0x18));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        SELBILM_MODEB_DEF_RNG1, 0x18));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        SELBILM_MODEB_DEF_RNG2, 0x18));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        SELBILM_MODEB_DEF_RNG3, 0x1D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        SELBILM_MODEB_DEF_RNG4, 0x1D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(
      i2cHandle, IMX500_I2C_ADDR, DG_CM_XPC_PAC_S_DEFAULT_T1_UP_R, 0x010C));

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        WAIT_PIX_CNT_MAX_MODEB, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG0, 0x1E));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG1, 0x1E));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG2, 0x1E));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG3, 0x1E));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG4, 0x1E));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG5, 0x1E));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG0, 0x04));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG1, 0x04));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG2, 0x04));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG3, 0x06));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG4, 0x06));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG5, 0x0C));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG6, 0x0C));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPGAIN18_DEFAULT_RNG7, 0x0C));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG0, 0x0010));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG1, 0x001A));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG2, 0x001A));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG3, 0x0027));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG4, 0x0027));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG5, 0x0044));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG6, 0x0044));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DACOMPGAIN28_DEFAULT_RNG7, 0x0044));

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_DEFAULT_RNG0, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_DEFAULT_RNG1, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_DEFAULT_RNG2, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_DEFAULT_RNG3, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_MODEB_DEF_RNG0, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_MODEB_DEF_RNG1, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_MODEB_DEF_RNG2, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL18_MODEB_DEF_RNG3, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEA_OPB_VISIBLE_RNG0, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEA_OPB_VISIBLE_RNG1, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEA_OPB_VISIBLE_RNG2, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEA_OPB_VISIBLE_RNG3, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEB_OPB_VISIBLE_RNG0, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEB_OPB_VISIBLE_RNG1, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEB_OPB_VISIBLE_RNG2, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL18_MODEB_OPB_VISIBLE_RNG3, 0x0A));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_DEFAULT_RNG0, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_DEFAULT_RNG1, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_DEFAULT_RNG2, 0x21));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_DEFAULT_RNG3, 0x31));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_MODEB_DEF_RNG0, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_MODEB_DEF_RNG1, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_MODEB_DEF_RNG2, 0x21));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHL28_MODEB_DEF_RNG3, 0x31));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEA_OPB_VISIBLE_RNG0, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEA_OPB_VISIBLE_RNG1, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEA_OPB_VISIBLE_RNG2, 0x21));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEA_OPB_VISIBLE_RNG3, 0x31));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEB_OPB_VISIBLE_RNG0, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEB_OPB_VISIBLE_RNG1, 0x12));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEB_OPB_VISIBLE_RNG2, 0x21));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHL28_MODEB_OPB_VISIBLE_RNG3, 0x31));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_DEFAULT_RNG0, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_DEFAULT_RNG1, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_DEFAULT_RNG2, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_DEFAULT_RNG3, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_MODEB_DEF_RNG0, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_MODEB_DEF_RNG1, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_MODEB_DEF_RNG2, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DACOMPPHD_MODEB_DEF_RNG3, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEA_OPB_VISIBLE_RNG0, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEA_OPB_VISIBLE_RNG1, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEA_OPB_VISIBLE_RNG2, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEA_OPB_VISIBLE_RNG3, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEB_OPB_VISIBLE_RNG0, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEB_OPB_VISIBLE_RNG1, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEB_OPB_VISIBLE_RNG2, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DACOMPPHD_MODEB_OPB_VISIBLE_RNG3, 0x0D));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_DEFAULT_RNG0, 0x55));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_DEFAULT_RNG1, 0x50));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_DEFAULT_RNG2, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_DEFAULT_RNG3, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_DEF_RNG0, 0x55));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_DEF_RNG1, 0x50));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_DEF_RNG2, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_DEF_RNG3, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEA_OPB_VISIBLE_RNG0, 0x55));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEA_OPB_VISIBLE_RNG1, 0x50));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEA_OPB_VISIBLE_RNG2, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEA_OPB_VISIBLE_RNG3, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_OPB_VISIBLE_RNG0, 0x55));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_OPB_VISIBLE_RNG1, 0x50));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_OPB_VISIBLE_RNG2, 0x4B));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        GAINSEL_MODEB_OPB_VISIBLE_RNG3, 0x4B));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetPLL
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetPLL(esDeviceHandle inDevice, uint32 *outINCK,
                             uint8 *outIVT_PREPLLCK_DIV, uint16 *outIVT_PLL_MPY,
                             uint8 *outIOP_PREPLLCK_DIV, uint16 *outIOP_PLL_MPY,
                             uint16 *outEXCK_FREQ,
                             uint8 *outIMAGING_ONLY_MODE) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;

  // inINCK and inEXCK_FREQ should be matched. But will not check here
  ES_API_ERROR_EXIT(hal_IMX500_GetINCK(index, outINCK));

  ES_API_ERROR_EXIT(hal_DeviceGetI2C_Handle(index, &i2cHandle, 0));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, IMAGING_ONLY_MODE,
                         outIMAGING_ONLY_MODE));  // We really need this here?

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       IVT_PREPLLCK_DIV, outIVT_PREPLLCK_DIV));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         IVT_PLL_MPY, outIVT_PLL_MPY));

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       IOP_PREPLLCK_DIV, outIOP_PREPLLCK_DIV));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         IOP_PLL_MPY, outIOP_PLL_MPY));

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, EXCK_FREQ,
                                         outEXCK_FREQ));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetPLL
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetPLL(esDeviceHandle inDevice, uint32 inINCK,
                             uint8 inIVT_PREPLLCK_DIV, uint16 inIVT_PLL_MPY,
                             uint8 inIOP_PREPLLCK_DIV, uint16 inIOP_PLL_MPY,
                             uint16 inEXCK_FREQ, uint8 inIMAGING_ONLY_MODE) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;

  // inINCK and inEXCK_FREQ should be matched. But will not check here
  ES_API_ERROR_EXIT(hal_IMX500_SetINCK(index, inINCK));

  ES_API_ERROR_EXIT(hal_DeviceGetI2C_Handle(index, &i2cHandle, 0));

  // Issue software reset
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, SW_RESET, 0x01));

  hal_esdk_wait(500);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, IMAGING_ONLY_MODE,
                          inIMAGING_ONLY_MODE));  // We really need this here?

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        IVT_PREPLLCK_DIV, inIVT_PREPLLCK_DIV));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          IVT_PLL_MPY, inIVT_PLL_MPY));

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        IOP_PREPLLCK_DIV, inIOP_PREPLLCK_DIV));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          IOP_PLL_MPY, inIOP_PLL_MPY));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, EXCK_FREQ,
                                          inEXCK_FREQ));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetFirmwareVersion
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetFirmwareVersion(esDeviceHandle inDevice,
                                         uint32 *outVersion) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR, 0xD018, outVersion);
}

// -----------------------------------------------------------------------------
//  esIMX500_GetVersion
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetVersion(esDeviceHandle inDevice,
                                 ES_IMX500_VERSION_TYPE inType,
                                 uint32 *outVersion) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  uint8 data8;
  uint16 addr, data16;
  bool is8bitRegister  = false;
  bool is16bitRegister = false;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  switch (inType) {
    case ES_IMX500_DD_LOADER_VERSION:
      addr = DD_LOADER_VERSION;
      break;
    case ES_IMX500_DD_SCPU_FW_VERSION:
      addr = DD_SCPU_FW_VERSION;
      break;
    case ES_IMX500_DD_DCPU_FW_VERSION:
      addr = DD_DCPU_FW_VERSION;
      break;
    case ES_IMX500_DD_CRAM_PARAM_VERSION:
      addr = DD_CRAM_PARAM_VERSION;
      break;
    case ES_IMX500_DD_DWP_CP_VERSION:
      addr = DD_DWP_CP_VERSION;
      break;
    case ES_IMX500_DD_NETWORK_ID:
      addr = DD_NETWORK_ID;
      break;
    case ES_IMX500_DD_CONVERTER_VERSION:
      addr = DD_CONVERTER_VERSION;
      break;
    //
    case ES_IMX500_DD_AP_PARAMS_REVISION:  // Updated 2021/01/04
      addr           = DD_AP_PARAMS_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_DNN_PARAMS_REVISION:  // Updated 2021/01/04
      addr           = DD_DNN_PARAMS_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_CFG_BLOB1_REVISION:  // Updated 2021/01/04
      addr           = DD_CFG_BLOB1_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_CFG_BLOB2_REVISION:  // Updated 2021/01/04
      addr           = DD_CFG_BLOB2_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_SDSP_A_REVISION:  // Updated 2021/01/04
      addr           = DD_SDSP_A_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_SDSP_C_REVISION:  // Updated 2021/01/04
      addr           = DD_SDSP_C_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_NETWORK_WEIGHTS_REVISION:  // Updated 2021/01/04
      addr           = DD_NETWORK_WEIGHTS_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_MODEL_VERSION:  // Added 2021/01/04
      addr            = DD_MODEL_VERSION;
      is16bitRegister = true;
      break;
    case ES_IMX500_DD_MAIN_FW_VERSION:  // Added 2021/01/04
      addr = DD_MAIN_FW_VERSION;
      break;
    default:
      return ES_INVALID_PARAM_ERROR;
      break;
  }

  if (is8bitRegister) {
    ES_API_ERROR_EXIT(
        esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, addr, &data8));
    *outVersion = data8;
  } else if (is16bitRegister) {
    ES_API_ERROR_EXIT(
        esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, addr, &data16));
    *outVersion = ((uint32)data16 << 8);
  } else {
    ES_API_ERROR_EXIT(
        esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR, addr, outVersion));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetVersion
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetVersion(esDeviceHandle inDevice,
                                 ES_IMX500_VERSION_TYPE inType,
                                 uint32 inVersion) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  uint8 data8;
  uint16 addr, data16;
  bool is8bitRegister  = false;
  bool is16bitRegister = false;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  switch (inType) {
    case ES_IMX500_DD_LOADER_VERSION:
      addr = DD_LOADER_VERSION;
      break;
    case ES_IMX500_DD_SCPU_FW_VERSION:
      addr = DD_SCPU_FW_VERSION;
      break;
    case ES_IMX500_DD_DCPU_FW_VERSION:
      addr = DD_DCPU_FW_VERSION;
      break;
    case ES_IMX500_DD_CRAM_PARAM_VERSION:
      addr = DD_CRAM_PARAM_VERSION;
      break;
    case ES_IMX500_DD_DWP_CP_VERSION:
      addr = DD_DWP_CP_VERSION;
      break;
    case ES_IMX500_DD_NETWORK_ID:
      addr = DD_NETWORK_ID;
      break;
    case ES_IMX500_DD_CONVERTER_VERSION:
      addr = DD_CONVERTER_VERSION;
      break;
    //
    case ES_IMX500_DD_AP_PARAMS_REVISION:  // Updated 2021/01/04
      addr           = DD_AP_PARAMS_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_DNN_PARAMS_REVISION:  // Updated 2021/01/04
      addr           = DD_DNN_PARAMS_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_CFG_BLOB1_REVISION:  // Updated 2021/01/04
      addr           = DD_CFG_BLOB1_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_CFG_BLOB2_REVISION:  // Updated 2021/01/04
      addr           = DD_CFG_BLOB2_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_SDSP_A_REVISION:  // Updated 2021/01/04
      addr           = DD_SDSP_A_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_SDSP_C_REVISION:  // Updated 2021/01/04
      addr           = DD_SDSP_C_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_NETWORK_WEIGHTS_REVISION:  // Updated 2021/01/04
      addr           = DD_NETWORK_WEIGHTS_REVISION;
      is8bitRegister = true;
      break;
    case ES_IMX500_DD_MODEL_VERSION:  // Added 2021/01/04
      addr            = DD_MODEL_VERSION;
      is16bitRegister = true;
      break;
    case ES_IMX500_DD_MAIN_FW_VERSION:  // Added 2021/01/04
      addr = DD_MAIN_FW_VERSION;
      break;
    default:
      return ES_INVALID_PARAM_ERROR;
      break;
  }

  if (is8bitRegister) {
    data8 = (uint8)(inVersion & 0xFF);
    ES_API_ERROR_EXIT(
        esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, addr, data8));
  } else if (is16bitRegister) {
    data16 = (uint16)((inVersion >> 8) & 0xFFFF);
    ES_API_ERROR_EXIT(
        esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, addr, data16));
  } else {
    ES_API_ERROR_EXIT(
        esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR, addr, inVersion));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_ReadOTP
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_ReadOTP(esDeviceHandle inDevice, uint8 inPage,
                              uint8 *outData) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  // Do we need the following check?
  // if (inPage >= ES_IMX500_OTP_PAGE_NUM)
  //    return ES_INVALID_PARAM_ERROR;

  // Set the OTP page number, N (=0, 1, … 13)
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, OTP_PAGE, inPage));
  // Set up for OTP read transfer mode.
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, OTP_COMMAND, 0x01));

  // Read OTP status register. This is not mandatory.
  //  0d: = OTP access is in progress.
  //  1d: = OTP read has completed.
  //  5d: = OTP read has failed.
  result =
      esI2C_WaitRegister(i2cHandle, IMX500_I2C_ADDR, OTP_STATUS, 0x01, 5000, 0);
  HANDLE_ES_API_ERROR(result);

  //  Read Data0-Data63 in the page N, as required.
  for (int i = 0; i < ES_IMX500_OTP_PAGE_SIZE; i++) {
    ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                         OTP_DATA0 + i, &(outData[i])));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetDeviceID
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetDeviceID(esDeviceHandle inDevice, uint8 *outDeviceID) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  for (int i = 0; i < ES_IMX500_DEVICE_ID_LEN; i++)
    ES_API_ERROR_EXIT(esI2C_ReadRegister(
        i2cHandle, IMX500_I2C_ADDR, DD_DEVICE_ID_00 + i, &(outDeviceID[i])));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetDeviceID
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetDeviceID(esDeviceHandle inDevice,
                                  const uint8 *inDeviceID) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  for (int i = 0; i < ES_IMX500_DEVICE_ID_LEN; i++)
    ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                          DD_DEVICE_ID_00 + i, inDeviceID[i]));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetFlashType
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetFlashType(esDeviceHandle inDevice,
                                   uint8 *outFlashType) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DD_FLASH_TYPE,
                            outFlashType);
}

// -----------------------------------------------------------------------------
//  esIMX500_SetFlashType
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetFlashType(esDeviceHandle inDevice, uint8 inFlashType) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DD_FLASH_TYPE,
                             inFlashType);
}

// -----------------------------------------------------------------------------
//  esIMX500_GetKeyGenerationNumber
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetKeyGenerationNumber(esDeviceHandle inDevice,
                                             uint16 *outNum) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, DD_KEY_GENERAION,
                              outNum);
}

// -----------------------------------------------------------------------------
//  esIMX500_SetKeyGenerationNumber
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetKeyGenerationNumber(esDeviceHandle inDevice,
                                             uint16 inNum) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, DD_KEY_GENERAION,
                               inNum);
}

// -----------------------------------------------------------------------------
//  esIMX500_GetBinning
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetBinning(esDeviceHandle inDevice, uint8 *outEnable,
                                 uint8 *outTypeH, uint8 *outTypeV,
                                 uint8 *outWeighting, uint8 *outPriorityH,
                                 uint8 *outPriorityV, uint8 *outTypeExtEN,
                                 uint8 *outTypeHExt, uint8 *outAD8bitMode) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, BINNING_MODE, outEnable));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, BINNING_TYPE_H, &value));
  *outTypeH = value & 0x0F;
  *outTypeV = (value >> 4) & 0x0F;
  //
  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       BINNING_WEIGHTING, outWeighting));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       BINNING_PRIORITY_V, outPriorityH));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       BINNING_PRIORITY_H, outPriorityV));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       BINNING_TYPE_EXT_EN, outTypeExtEN));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       BINNING_TYPE_H_EXT, outTypeHExt));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, AD_8BIT_MODE,
                                       outAD8bitMode));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetBinning
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetBinning(esDeviceHandle inDevice, uint8 inEnable,
                                 uint8 inTypeH, uint8 inTypeV,
                                 uint8 inWeighting, uint8 inPriorityH,
                                 uint8 inPriorityV, uint8 inTypeExtEN,
                                 uint8 inTypeHExt, uint8 inAD8bitMode) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, BINNING_MODE, inEnable));
  value = inTypeH & 0x0F;
  value += (inTypeV << 4);
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, BINNING_TYPE_H, value));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        BINNING_WEIGHTING, inWeighting));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, BINNING_PRIORITY_V,
      inPriorityH));  // 設定するのはinPriorityHで合っているか？
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, BINNING_PRIORITY_H,
      inPriorityV));  // 設定するのはinPriorityVで合っているか？
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        BINNING_TYPE_EXT_EN, inTypeExtEN));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        BINNING_TYPE_H_EXT, inTypeHExt));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        AD_8BIT_MODE, inAD8bitMode));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetBinningSum
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetBinningSum(esDeviceHandle inDevice, uint8 inCudu,
                                    uint8 inDubeSumWeightMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, BINNING_CUDU, inCudu));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DUBE_SUM_WEIGHT_MODE, inDubeSumWeightMode));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetBinningWeighting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetBinningWeighting(esDeviceHandle inDevice,
                                          bool *outEnableH, bool *outEnableV) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, SUB_WEIGHTING, &value));

  if ((value & 0x01) == 0)
    *outEnableV = false;
  else
    *outEnableV = true;

  if ((value & 0x02) == 0)
    *outEnableH = false;
  else
    *outEnableH = true;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetBinningWeighting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetBinningWeighting(esDeviceHandle inDevice,
                                          bool inEnableH, bool inEnableV) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  value = 0;
  if (inEnableV == true) value += 0x01;
  if (inEnableH == true) value += 0x02;

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, SUB_WEIGHTING, value));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetBinningParameters
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetBinningParameters(esDeviceHandle inDevice,
                                           uint8 *out_HSUBBIN_EVN_VECTOR_2,
                                           uint8 *out_HSUBBIN_ODD_VECTOR_2,
                                           uint8 *out_VGRAV_EVN_VECTOR_2,
                                           uint8 *out_VGRAV_ODD_VECTOR_2) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       HSUBBIN_EVN_VECTOR_2,
                                       out_HSUBBIN_EVN_VECTOR_2));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       HSUBBIN_ODD_VECTOR_2,
                                       out_HSUBBIN_ODD_VECTOR_2));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(
      i2cHandle, IMX500_I2C_ADDR, VGRAV_EVN_VECTOR_2, out_VGRAV_EVN_VECTOR_2));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(
      i2cHandle, IMX500_I2C_ADDR, VGRAV_ODD_VECTOR_2, out_VGRAV_ODD_VECTOR_2));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetBinningParameters
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetBinningParameters(esDeviceHandle inDevice,
                                           uint8 in_HSUBBIN_EVN_VECTOR_2,
                                           uint8 in_HSUBBIN_ODD_VECTOR_2,
                                           uint8 in_VGRAV_EVN_VECTOR_2,
                                           uint8 in_VGRAV_ODD_VECTOR_2) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        HSUBBIN_EVN_VECTOR_2,
                                        in_HSUBBIN_EVN_VECTOR_2));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        HSUBBIN_ODD_VECTOR_2,
                                        in_HSUBBIN_ODD_VECTOR_2));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VGRAV_EVN_VECTOR_2, in_VGRAV_EVN_VECTOR_2));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, VGRAV_ODD_VECTOR_2, in_VGRAV_ODD_VECTOR_2));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetImageOrientation
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetImageOrientation(esDeviceHandle inDevice,
                                          bool *outReverseH,
                                          bool *outReverseV) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, IMG_ORIENTATION, &value));
  if ((value & 0x01) == 0)
    *outReverseH = false;
  else
    *outReverseH = true;
  if ((value & 0x02) == 0)
    *outReverseV = false;
  else
    *outReverseV = true;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetImageOrientation
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetImageOrientation(esDeviceHandle inDevice,
                                          bool inReverseH, bool inReverseV) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  value = 0;
  if (inReverseH == true) value += 0x01;
  if (inReverseV == true) value += 0x02;

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, IMG_ORIENTATION, value));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetFastStandbyControl
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetFastStandbyControl(esDeviceHandle inDevice,
                                            uint8 *outControl) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       FAST_STANDBY_CTL, outControl));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetFastStandbyControl
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetFastStandbyControl(esDeviceHandle inDevice,
                                            uint8 inControl) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        FAST_STANDBY_CTL, inControl));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetScanMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetScanMode(esDeviceHandle inDevice, uint8 *outMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, SCAN_MODE, outMode));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetScanMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetScanMode(esDeviceHandle inDevice, uint8 inMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, SCAN_MODE, inMode));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetAnalogCropSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetAnalogCropSetting(esDeviceHandle inDevice,
                                           uint16 *outStartX, uint16 *outStartY,
                                           uint16 *outEndX, uint16 *outEndY) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, X_ADD_STA, outStartX));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, Y_ADD_STA, outStartY));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, X_ADD_END, outEndX));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, Y_ADD_END, outEndY));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetAnalogCropSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetAnalogCropSetting(esDeviceHandle inDevice,
                                           uint16 inStartX, uint16 inStartY,
                                           uint16 inEndX, uint16 inEndY) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, X_ADD_STA, inStartX));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, Y_ADD_STA, inStartY));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, X_ADD_END, inEndX));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, Y_ADD_END, inEndY));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetWindowScanningSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetWindowScanningSetting(esDeviceHandle inDevice,
                                               uint16 *outStartScanY,
                                               uint16 *outEndScanY,
                                               uint16 *outStartReadY,
                                               uint16 *outEndReadY) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         Y_ADD_STA_SCAN, outStartScanY));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         Y_ADD_END_SCAN, outEndScanY));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         Y_ADD_STA_READ, outStartReadY));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         Y_ADD_END_READ, outEndReadY));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetWindowScanningSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetWindowScanningSetting(esDeviceHandle inDevice,
                                               uint16 inStartScanY,
                                               uint16 inEndScanY,
                                               uint16 inStartReadY,
                                               uint16 inEndReadY) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          Y_ADD_STA_SCAN, inStartScanY));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          Y_ADD_END_SCAN, inEndScanY));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          Y_ADD_STA_READ, inStartReadY));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          Y_ADD_END_READ, inEndReadY));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetDigitalCropSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetDigitalCropSetting(esDeviceHandle inDevice,
                                            uint16 *outOffsetX,
                                            uint16 *outOffsetY,
                                            uint16 *outCropWidth,
                                            uint16 *outCropHeight) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         DIG_CROP_X_OFFSET, outOffsetX));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         DIG_CROP_Y_OFFSET, outOffsetY));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         DIG_CROP_IMAGE_WIDTH, outCropWidth));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         DIG_CROP_IMAGE_HEIGHT, outCropHeight));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetDigitalCropSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetDigitalCropSetting(esDeviceHandle inDevice,
                                            uint16 inOffsetX, uint16 inOffsetY,
                                            uint16 inCropWidth,
                                            uint16 inCropHeight) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DIG_CROP_X_OFFSET, inOffsetX));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DIG_CROP_Y_OFFSET, inOffsetY));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DIG_CROP_IMAGE_WIDTH, inCropWidth));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DIG_CROP_IMAGE_HEIGHT, inCropHeight));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetOutputCropSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetOutputCropSetting(esDeviceHandle inDevice,
                                           uint16 *outCropWidth,
                                           uint16 *outCropHeight) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, X_OUT_SIZE,
                                         outCropWidth));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, Y_OUT_SIZE,
                                         outCropHeight));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetOutputCropSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetOutputCropSetting(esDeviceHandle inDevice,
                                           uint16 inCropWidth,
                                           uint16 inCropHeight) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          X_OUT_SIZE, inCropWidth));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          Y_OUT_SIZE, inCropHeight));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetScaleSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetScaleSetting(esDeviceHandle inDevice, uint8 *outMode,
                                      uint16 *outScaleFactor) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, SCALE_MODE, outMode));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, SCALE_M,
                                         outScaleFactor));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetScaleSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetScaleSetting(esDeviceHandle inDevice, uint8 inMode,
                                      uint16 inScaleFactor) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, SCALE_MODE, inMode));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, SCALE_M,
                                          inScaleFactor));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetScaleExtSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetScaleExtSetting(esDeviceHandle inDevice,
                                         uint8 *outMode,
                                         uint16 *outScaleFactor) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, SCALE_MODE_EXT, outMode));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         SCALE_M_EXT, outScaleFactor));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetScaleExtSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetScaleExtSetting(esDeviceHandle inDevice, uint8 inMode,
                                         uint16 inScaleFactor) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, SCALE_MODE_EXT, inMode));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          SCALE_M_EXT, inScaleFactor));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetTemperatureSensorEnable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetTemperatureSensorEnable(esDeviceHandle inDevice,
                                                 bool *outEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, TEMP_SEN_CTL, &value));

  if ((value & 0x01) == 0)
    *outEnable = false;
  else
    *outEnable = true;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetTemperatureSensorEnable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetTemperatureSensorEnable(esDeviceHandle inDevice,
                                                 bool inEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inEnable == false)
    value = 0x00;  // disable
  else
    value = 0x01;  // enable
  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, TEMP_SEN_CTL, value);
}

// -----------------------------------------------------------------------------
//  esIMX500_GetTemperatureSensorValue
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetTemperatureSensorValue(esDeviceHandle inDevice,
                                                int *outValue) {
  uint16 data;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, TEMPERATURE_AVE, &data));
  *outValue = data & 0x07FF;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetTemperatureConstValue
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetTemperatureConstValue(esDeviceHandle inDevice,
                                               uint16 *outWidth,
                                               uint16 *outStrt) {
  uint16 data;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         TSIF_MEASR_WIDTH, &data));
  *outWidth = data & 0x03FF;

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, TSIF_MEASR_STRT, &data));
  *outStrt = data & 0x03FF;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_PRE_LSC_GetEnable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_PRE_LSC_GetEnable(esDeviceHandle inDevice,
                                        bool *outEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, SHD_CORR_EN, &value));

  if (value == 0)
    *outEnable = false;
  else
    *outEnable = true;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_PRE_LSC_SetEnable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_PRE_LSC_SetEnable(esDeviceHandle inDevice,
                                        bool inEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inEnable == false)
    value = 0x00;  // OFF
  else
    value = 0x01;  // ON
  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, SHD_CORR_EN, value);
}

// -----------------------------------------------------------------------------
//  esIMX500_PRE_LSC_GetMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_PRE_LSC_GetMode(esDeviceHandle inDevice,
                                      uint8 *outCalcMode,
                                      uint8 *outManualTableSel) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       LSC_CALC_MODE, outCalcMode));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(
      i2cHandle, IMX500_I2C_ADDR, LSC_MANUAL_TABLE_SEL, outManualTableSel));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_PRE_LSC_SetMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_PRE_LSC_SetMode(esDeviceHandle inDevice, uint8 inCalcMode,
                                      uint8 inManualTableSel) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        LSC_CALC_MODE, inCalcMode));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, LSC_MANUAL_TABLE_SEL, inManualTableSel));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_PRE_LSC_GetKnotFormat
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_PRE_LSC_GetKnotFormat(esDeviceHandle inDevice,
                                            uint8 *outR, uint8 *outGR,
                                            uint8 *outGB, uint8 *outB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, KNOT_FORMAT_R, outR));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, KNOT_FORMAT_GR, outGR));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, KNOT_FORMAT_GB, outGB));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, KNOT_FORMAT_B, outB));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_PRE_LSC_SetKnotFormat
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_PRE_LSC_SetKnotFormat(esDeviceHandle inDevice, uint8 inR,
                                            uint8 inGR, uint8 inGB, uint8 inB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, KNOT_FORMAT_R, inR));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, KNOT_FORMAT_GR, inGR));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, KNOT_FORMAT_GB, inGB));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, KNOT_FORMAT_B, inB));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_PRE_LSC_GetKnotTable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_PRE_LSC_GetKnotTable(esDeviceHandle inDevice,
                                           int inTableIndex, uint16 *outR,
                                           uint16 *outGR, uint16 *outGB,
                                           uint16 *outB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  uint16 startAddr = PRE_LSC_TABLE1_R00;
  if (inTableIndex == 1) startAddr = PRE_LSC_TABLE2_R00;
  if (inTableIndex == 2) startAddr = PRE_LSC_TABLE3_R00;

  for (int i = 0; i < ES_IMX500_PRE_LSC_TABLE_NUM; i++) {
    ES_API_ERROR_EXIT(esI2C_ReadRegister16(
        i2cHandle, IMX500_I2C_ADDR, startAddr + 0x000 + i * 2, &(outR[i])));
    ES_API_ERROR_EXIT(esI2C_ReadRegister16(
        i2cHandle, IMX500_I2C_ADDR, startAddr + 0x060 + i * 2, &(outGR[i])));
    ES_API_ERROR_EXIT(esI2C_ReadRegister16(
        i2cHandle, IMX500_I2C_ADDR, startAddr + 0x0C0 + i * 2, &(outGB[i])));
    ES_API_ERROR_EXIT(esI2C_ReadRegister16(
        i2cHandle, IMX500_I2C_ADDR, startAddr + 0x120 + i * 2, &(outB[i])));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_PRE_LSC_SetKnotTable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_PRE_LSC_SetKnotTable(esDeviceHandle inDevice,
                                           int inTableIndex, const uint16 *inR,
                                           const uint16 *inGR,
                                           const uint16 *inGB,
                                           const uint16 *inB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  uint16 startAddr = PRE_LSC_TABLE1_R00;
  if (inTableIndex == 1) startAddr = PRE_LSC_TABLE2_R00;
  if (inTableIndex == 2) startAddr = PRE_LSC_TABLE3_R00;

  for (int i = 0; i < ES_IMX500_PRE_LSC_TABLE_NUM; i++) {
    ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                            startAddr + 0x000 + i * 2, inR[i]));
    ES_API_ERROR_EXIT(esI2C_WriteRegister16(
        i2cHandle, IMX500_I2C_ADDR, startAddr + 0x060 + i * 2, inGR[i]));
    ES_API_ERROR_EXIT(esI2C_WriteRegister16(
        i2cHandle, IMX500_I2C_ADDR, startAddr + 0x0C0 + i * 2, inGB[i]));
    ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                            startAddr + 0x120 + i * 2, inB[i]));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_PRE_LSC_GetConfigurationRegisters
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_PRE_LSC_GetConfigurationRegisters(
    esDeviceHandle inDevice, uint16 *out_th_color_blend_1,
    uint16 *out_th_color_blend_2, uint16 *out_th_color_blend_3,
    uint16 *out_th_color_blend_4, uint16 *out_wbg_r_gr,
    uint16 *out_outdoor_th_in, uint16 *out_outdoor_th_out) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(
      i2cHandle, IMX500_I2C_ADDR, LSC_TH_COLOR_BLEND_1, out_th_color_blend_1));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(
      i2cHandle, IMX500_I2C_ADDR, LSC_TH_COLOR_BLEND_2, out_th_color_blend_2));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(
      i2cHandle, IMX500_I2C_ADDR, LSC_TH_COLOR_BLEND_3, out_th_color_blend_3));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(
      i2cHandle, IMX500_I2C_ADDR, LSC_TH_COLOR_BLEND_4, out_th_color_blend_4));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, WBG_R_GR, out_wbg_r_gr));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         LSC_OUTDOOR_TH_IN, out_outdoor_th_in));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(
      i2cHandle, IMX500_I2C_ADDR, LSC_OUTDOOR_TH_OUT, out_outdoor_th_out));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_PRE_LSC_SetConfigurationRegisters
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_PRE_LSC_SetConfigurationRegisters(
    esDeviceHandle inDevice, uint16 in_th_color_blend_1,
    uint16 in_th_color_blend_2, uint16 in_th_color_blend_3,
    uint16 in_th_color_blend_4, uint16 in_wbg_r_gr, uint16 in_outdoor_th_in,
    uint16 in_outdoor_th_out) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(
      i2cHandle, IMX500_I2C_ADDR, LSC_TH_COLOR_BLEND_1, in_th_color_blend_1));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(
      i2cHandle, IMX500_I2C_ADDR, LSC_TH_COLOR_BLEND_2, in_th_color_blend_2));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(
      i2cHandle, IMX500_I2C_ADDR, LSC_TH_COLOR_BLEND_3, in_th_color_blend_3));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(
      i2cHandle, IMX500_I2C_ADDR, LSC_TH_COLOR_BLEND_4, in_th_color_blend_4));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, WBG_R_GR, in_wbg_r_gr));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          LSC_OUTDOOR_TH_IN, in_outdoor_th_in));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(
      i2cHandle, IMX500_I2C_ADDR, LSC_OUTDOOR_TH_OUT, in_outdoor_th_out));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetMode(esDeviceHandle inDevice, uint8 *outMode,
                              uint8 *outStreamingMode, uint32 *outFPS) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, MODE_SEL, outMode);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DD_STRM_MODE_SEL,
                              outStreamingMode);
  HANDLE_ES_API_ERROR(result);

  *outFPS = gFPS;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetMode(esDeviceHandle inDevice, uint8 inMode,
                              uint8 inStreamingMode, uint32 inFPS) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  if (inFPS != 0) {
    ES_FRAMERATE_TYPE framerateType;
    uint16 outDnnMaxRunTime;
    uint8 outEnable;
    ES_API_ERROR_EXIT(
        esIMX500_GetPowerSaveSettings(inDevice, &outEnable, &outDnnMaxRunTime));
    switch (gSetting) {
      case ES_IMX500_ISP_SETTING_FULL_RES:
      case ES_IMX500_ISP_SETTING_FULL_RES_IMG_ONLY:
        switch (inFPS) {
          case 999:
            framerateType = ES_FRAMERATE_TYPE_FULL_999;
            break;
          case 99:
            framerateType = ES_FRAMERATE_TYPE_FULL_99;
            break;
          default:
            return ES_INVALID_PARAM_ERROR;
        }
        break;
      case ES_IMX500_ISP_SETTING_2_BINNING:
      case ES_IMX500_ISP_SETTING_2_BINNING_IMG_ONLY:
        switch (inFPS) {
          case 2997:
            framerateType = ES_FRAMERATE_TYPE_BINNING_2997;
            break;
          case 2497:
            framerateType = ES_FRAMERATE_TYPE_BINNING_2497;
            break;
          case 1998:
            framerateType = ES_FRAMERATE_TYPE_BINNING_1998;
            break;
          case 1498:
            framerateType = ES_FRAMERATE_TYPE_BINNING_1498;
            break;
          case 1248:
            framerateType = ES_FRAMERATE_TYPE_BINNING_1248;
            break;
          case 999:
            framerateType = ES_FRAMERATE_TYPE_BINNING_999;
            break;
          case 99:
            framerateType = ES_FRAMERATE_TYPE_BINNING_99;
            break;
          default:
            return ES_INVALID_PARAM_ERROR;
        }
        break;
      case ES_IMX500_ISP_SETTING_SCALING:
      case ES_IMX500_ISP_SETTING_SCALING_IMG_ONLY:
        switch (inFPS) {
          case 1998:
            framerateType = ES_FRAMERATE_TYPE_SCALE_1998;
            break;
          case 1498:
            framerateType = ES_FRAMERATE_TYPE_SCALE_1498;
            break;
          case 1248:
            framerateType = ES_FRAMERATE_TYPE_SCALE_1248;
            break;
          case 999:
            framerateType = ES_FRAMERATE_TYPE_SCALE_999;
            break;
          case 99:
            framerateType = ES_FRAMERATE_TYPE_SCALE_99;
            break;
          default:
            return ES_INVALID_PARAM_ERROR;
        }
        break;
      case ES_IMX500_ISP_SETTING_CROP:
      case ES_IMX500_ISP_SETTING_CROP_IMG_ONLY:
        switch (inFPS) {
          case 1998:
            framerateType = ES_FRAMERATE_TYPE_CROP_1998;
            break;
          case 1498:
            framerateType = ES_FRAMERATE_TYPE_CROP_1498;
            break;
          case 1248:
            framerateType = ES_FRAMERATE_TYPE_CROP_1248;
            break;
          case 999:
            framerateType = ES_FRAMERATE_TYPE_CROP_999;
            break;
          case 99:
            framerateType = ES_FRAMERATE_TYPE_CROP_99;
            break;
          default:
            return ES_INVALID_PARAM_ERROR;
        }
        break;
      case ES_IMX500_ISP_SETTING_SCALING_CROP:
      case ES_IMX500_ISP_SETTING_SCALING_CROP_IMG_ONLY:
        switch (inFPS) {
          case 1998:
            framerateType = ES_FRAMERATE_TYPE_SCALE_CROP_1998;
            break;
          case 1498:
            framerateType = ES_FRAMERATE_TYPE_SCALE_CROP_1498;
            break;
          case 1248:
            framerateType = ES_FRAMERATE_TYPE_SCALE_CROP_1248;
            break;
          case 999:
            framerateType = ES_FRAMERATE_TYPE_SCALE_CROP_999;
            break;
          case 99:
            framerateType = ES_FRAMERATE_TYPE_SCALE_CROP_99;
            break;
          default:
            return ES_INVALID_PARAM_ERROR;
        }
        break;
      default:
        return ES_INVALID_PARAM_ERROR;
    }
    ES_API_ERROR_EXIT(esIMX500_SetLineLengthPCK(
        inDevice, gFramerateSettings[framerateType].lineLengthPck));
    ES_API_ERROR_EXIT(esIMX500_SetLineLengthINCK(
        inDevice, gFramerateSettings[framerateType].lineLengthInck));
    ES_API_ERROR_EXIT(esIMX500_SetFrameLengthLines(
        inDevice, gFramerateSettings[framerateType].frmLineLen,
        gFramerateSettings[framerateType].fllLshift));
    ES_API_ERROR_EXIT(esIMX500_SetPowerSaveSettings(
        inDevice, outEnable, gFramerateSettings[framerateType].dnnMaxRunTime));
    ES_API_ERROR_EXIT(esIMX500_SetIntegTime(
        inDevice, gFramerateSettings[framerateType].integTime));

    gFPS = inFPS;
  }

  esI2C_RegisterData table[] = {
      {DD_STRM_MODE_SEL,
       0x00},            // 0: DD_STRM_MODE_SEL (0: DNN Disable, 4:DNN Enable)
      {MODE_SEL, 0x00},  // 1: MODE_SEL (0: Disable, 1:Enable)
      {0x00, ES_I2C_REG_DATA_TABLE_EOT}};

  if (inStreamingMode ==
      0)  // 0: DD_STRM_MODE_SEL (0: DNN Disable, 4:DNN Enable)
    table[0].data = 0x00;
  else
    table[0].data = 0x04;
  if (inMode == 0)  // 1: MODE_SEL (0: SW Standby, 1:Streaming)
    table[1].data = 0x00;
  else
    table[1].data = 0x01;

  return esI2C_WriteRegisterTable(i2cHandle, IMX500_I2C_ADDR, table);
}

// -----------------------------------------------------------------------------
//  esIMX500_GetSensor1H
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetSensor1H(esDeviceHandle inDevice,
                                  uint32 *outDuration) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  uint16 lineLengthPck;
  uint32 ivtpxck;

  result = esiIMX500_GetIVTPXCK(index, i2cHandle, &ivtpxck);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, LINE_LENGTH_PCK,
                                &lineLengthPck);
  HANDLE_ES_API_ERROR(result);

  uint64 v, t;
  v = lineLengthPck;
  v = v * 1000000;     // for ns output
  t = ivtpxck / 1000;  // for ns output
  v = v / t / 4;
  if (v > UINT32_MAX) {
    return ES_INVALID_PARAM_ERROR;
  }
  *outDuration = (uint32_t)v;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetPowerSaveSettings
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetPowerSaveSettings(esDeviceHandle inDevice,
                                           uint8 *outEnable,
                                           uint16 *outMaxRunTime) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, POWER_SAVE_ENABLE,
                              outEnable);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, DD_DNN_MAX_RUN_TIME,
                              outMaxRunTime);
}

// -----------------------------------------------------------------------------
//  esIMX500_SetPowerSaveSettings
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetPowerSaveSettings(esDeviceHandle inDevice,
                                           uint8 inEnable,
                                           uint16 inMaxRunTime) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  uint8 value;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  //  POWER_SAVE_ENABLE
  if (inEnable == 0)
    value = 0x00;  // Normal Streaming mode
  else
    value = 0x01;  // PowerSave Mode
  result =
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, POWER_SAVE_ENABLE, value);
  HANDLE_ES_API_ERROR(result);

  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, DD_DNN_MAX_RUN_TIME,
                               inMaxRunTime);
}

// -----------------------------------------------------------------------------
//  esIMX500_GetImagingOnlyMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetImagingOnlyMode(esDeviceHandle inDevice,
                                         bool *outEnable) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  return hal_IMX500_GetImagingOnlyMode(index, outEnable);
}

// -----------------------------------------------------------------------------
//  esIMX500_SetImagingOnlyMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetImagingOnlyMode(esDeviceHandle inDevice,
                                         bool inEnable) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  return hal_IMX500_SetImagingOnlyMode(index, inEnable);
}

// -----------------------------------------------------------------------------
//  esIMX500_GetXVSOutput
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetXVSOutput(esDeviceHandle inDevice, bool *outEnable,
                                   bool *outLowActive, uint8 *outWidth) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, XVS_IO_CTRL, &value));
  if (value == 0)
    *outEnable = false;
  else
    *outEnable = true;

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, EXTOUT_XVS_POL, &value));
  if (value == 0)
    *outLowActive = false;
  else
    *outLowActive = true;

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, EXTOUT_XVS_WID, outWidth));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SetXVSOutput
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetXVSOutput(esDeviceHandle inDevice, bool inEnable,
                                   bool inLowActive, uint8 inWidth) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inEnable == false)
    value = 0x00;
  else
    value = 0x01;
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, XVS_IO_CTRL, value));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, EXTOUT_EN, value));

  if (inLowActive == false)
    value = 0x00;
  else
    value = 0x01;
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, EXTOUT_XVS_POL, value));

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, EXTOUT_XVS_WID, inWidth));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GetLineLengthINCK
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetLineLengthINCK(esDeviceHandle inDevice,
                                        uint16 *outValue) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, LINE_LENGTH_INCK,
                              outValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_SetLineLengthINCK
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetLineLengthINCK(esDeviceHandle inDevice,
                                        uint16 inValue) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, LINE_LENGTH_INCK,
                               inValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_GetLineLengthPCK
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetLineLengthPCK(esDeviceHandle inDevice,
                                       uint16 *outValue) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, LINE_LENGTH_PCK,
                              outValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_SetLineLengthPCK
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetLineLengthPCK(esDeviceHandle inDevice,
                                       uint16 inValue) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, LINE_LENGTH_PCK,
                               inValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_GetFrameLengthLines
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetFrameLengthLines(esDeviceHandle inDevice,
                                          uint16 *outLines, uint8 *outShift) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, FRM_LENGTH_LINES,
                                outLines);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, FLL_LSHIFT, outShift);
}

// -----------------------------------------------------------------------------
//  esIMX500_SetFrameLengthLines
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetFrameLengthLines(esDeviceHandle inDevice,
                                          uint16 inLines, uint8 inShift) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, FRM_LENGTH_LINES,
                                 inLines);
  HANDLE_ES_API_ERROR(result);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, FLL_LSHIFT, inShift);
}

// -----------------------------------------------------------------------------
//  esIMX500_WDT_SetNotificationFunction
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_WDT_SetNotificationFunction(esDeviceHandle inDevice,
                                                  int (*inFunc)(void *),
                                                  void *inUserData) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  return hal_IMX500_WDT_SetNotificationFunction(index, inFunc, inUserData);
}

// -----------------------------------------------------------------------------
//  esIMX500_MIPI_GetLaneNumber
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_MIPI_GetLaneNumber(esDeviceHandle inDevice,
                                         uint8 *outLaneNumber) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  uint8 value;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  result =
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, CSI_LANE_MODE, &value);
  HANDLE_ES_API_ERROR(result);

  if (value == 0x01)
    *outLaneNumber = 2;
  else
    *outLaneNumber = 4;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_MIPI_SetLaneNumber
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_MIPI_SetLaneNumber(esDeviceHandle inDevice,
                                         uint8 inLaneNumber) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  uint8 value;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  //  Lane Number
  if (inLaneNumber == 2)
    value = 0x01;  // CSI 2 lane mode
  else
    value = 0x03;  // CSI 4 lane mode
  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, CSI_LANE_MODE, value);
}

// -----------------------------------------------------------------------------
//  esIMX500_MIPI_GetOutputDataRate
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_MIPI_GetOutputDataRate(esDeviceHandle inDevice,
                                             uint32 *outRate) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR, REQ_LINK_BIT_RATE_MBP,
                              outRate);
}

// -----------------------------------------------------------------------------
//  esIMX500_MIPI_SetOutputDataRate
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_MIPI_SetOutputDataRate(esDeviceHandle inDevice,
                                             uint32 inRate) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR,
                               REQ_LINK_BIT_RATE_MBP, inRate);
}

// -----------------------------------------------------------------------------
//  esIMX500_MIPI_GetOutputControl
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_MIPI_GetOutputControl(esDeviceHandle inDevice,
                                            uint8 *outEnable,
                                            uint8 *outVideoDataEnable,
                                            uint8 *outMetaDataEnable) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  result =
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, MIPI_OUTPUT, outEnable);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                              MIPI_DATA_VIDEO_OUT_SEL, outVideoDataEnable);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                            MIPI_DATA_METADATA_OUT_SEL, outMetaDataEnable);
}

// -----------------------------------------------------------------------------
//  esIMX500_MIPI_SetOutputControl
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_MIPI_SetOutputControl(esDeviceHandle inDevice,
                                            uint8 inEnable,
                                            uint8 inVideoDataEnable,
                                            uint8 inMetaDataEnable) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  uint8 value;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  //  MIPI_OUTPUT
  if (inEnable == 0)
    value = 0x00;  // MIPI Output disabled.
  else
    value = 0x01;  // MIPI Output enabled.
  result = esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, MIPI_OUTPUT, value);
  HANDLE_ES_API_ERROR(result);

  //  MIPI_DATA_VIDEO_OUT_SEL
  if (inVideoDataEnable == 0)
    value = 0x00;  // MIPI output frame includes no pixel data.
  else
    value = 0x01;  // MIPI output frame includes pixels data.
  result = esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                               MIPI_DATA_VIDEO_OUT_SEL, value);
  HANDLE_ES_API_ERROR(result);

  //  MIPI_DATA_METADATA_OUT_SEL
  if (inMetaDataEnable == 0)
    value = 0x00;  // MIPI output frame includes no meta data.
  else
    value = 0x01;  // MIPI output frame includes meta data.
  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                             MIPI_DATA_METADATA_OUT_SEL, value);
}

// -----------------------------------------------------------------------------
//  esIMX500_MIPI_GetSensorEmbeddedDataMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_MIPI_GetSensorEmbeddedDataMode(esDeviceHandle inDevice,
                                                     bool *outEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, EBD_SIZE_V, &value));

  if (value == 0)
    *outEnable = false;
  else
    *outEnable = true;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_MIPI_SetSensorEmbeddedDataMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_MIPI_SetSensorEmbeddedDataMode(esDeviceHandle inDevice,
                                                     bool inEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inEnable == false)
    value = 0x00;  // OFF
  else
    value = 0x02;  // ON

  if (inEnable == true)
    ES_API_ERROR_EXIT(
        esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, 0xC706, 0x2B));
  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, EBD_SIZE_V, value);
}

// -----------------------------------------------------------------------------
//  esIMX500_Command_Begin
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Command_Begin(esDeviceHandle inDevice, size_t inImageSize,
                                    uint32 inFlashAddr, uint8 inCMD,
                                    uint8 inTransCMD, uint8 inUpdateCMD,
                                    uint8 inLoadMode, uint8 inImageType,
                                    size_t *outImageDivNum) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  ES_API_ERROR result;
  int commandData;
  result = hal_DeviceGetCommandData(index, &commandData);
  HANDLE_ES_API_ERROR(result);
  if (commandData != -1) return ES_INVALID_PARAM_ERROR;

  esI2C_Handle i2cHandle;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  uint8 reply_sts_cnt = 0x00;
  result = esiIMX500_CommandBegin(i2cHandle, inImageSize, inFlashAddr, inCMD,
                                  inTransCMD, inUpdateCMD, inLoadMode,
                                  inImageType, &reply_sts_cnt, outImageDivNum);
  HANDLE_ES_API_ERROR(result);

  return hal_DeviceSetCommandData(index, reply_sts_cnt);
}

// -----------------------------------------------------------------------------
//  esIMX500_Coomand_SPI_Start
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Coomand_SPI_Start(esDeviceHandle inDevice,
                                        uint8 inWsitStatus) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  ES_API_ERROR result;
  int commandData;
  result = hal_DeviceGetCommandData(index, &commandData);
  HANDLE_ES_API_ERROR(result);
  if (commandData == -1) return ES_INVALID_PARAM_ERROR;

  esI2C_Handle i2cHandle;
  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  uint8 reply_sts_cnt = commandData;
  result = esiIMX500_CoomandSPI_Start(index, i2cHandle, &reply_sts_cnt,
                                      inWsitStatus);
  HANDLE_ES_API_ERROR(result);

  return hal_DeviceSetCommandData(index, reply_sts_cnt);
}

// -----------------------------------------------------------------------------
//  esIMX500_Coomand_SPI_Transfer
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Coomand_SPI_Transfer(esDeviceHandle inDevice,
                                           size_t *ioDataSize,
                                           const void *inData) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  ES_API_ERROR result;
  int commandData;
  result = hal_DeviceGetCommandData(index, &commandData);
  HANDLE_ES_API_ERROR(result);
  if (commandData == -1) return ES_INVALID_PARAM_ERROR;

  esSPI_Handle spiHandle;

  result = hal_DeviceGetSPI_Handle(index, &spiHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esSPI_Write(spiHandle, ioDataSize, inData);
}

// -----------------------------------------------------------------------------
//  esIMX500_Coomand_SPI_Wait
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Coomand_SPI_Wait(esDeviceHandle inDevice,
                                       uint32 inWaitTimeout) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  ES_API_ERROR result;
  int commandData;
  result = hal_DeviceGetCommandData(index, &commandData);
  HANDLE_ES_API_ERROR(result);
  if (commandData == -1) return ES_INVALID_PARAM_ERROR;

  esI2C_Handle i2cHandle;
  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esiIMX500_CoomandSPI_Wait(i2cHandle, inWaitTimeout);
}

// -----------------------------------------------------------------------------
//  esIMX500_Command_Update_Cancel
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Command_Update_Cancel(esDeviceHandle inDevice,
                                            uint32 inWaitTimeout) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  ES_API_ERROR result;
  int commandData;
  result = hal_DeviceGetCommandData(index, &commandData);
  HANDLE_ES_API_ERROR(result);
  if (commandData == -1) return ES_INVALID_PARAM_ERROR;

  // Call this first
  result = hal_DeviceSetCommandData(index, -1);
  HANDLE_ES_API_ERROR(result);

  esI2C_Handle i2cHandle;
  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  uint8 reply_sts_cnt = commandData;
  return esiIMX500_CommandUpdateCancel(i2cHandle, reply_sts_cnt, inWaitTimeout);
}

// -----------------------------------------------------------------------------
//  esIMX500_Command_End
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Command_End(esDeviceHandle inDevice, uint8 inWsitStatus,
                                  uint32 inWaitTimeout) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  ES_API_ERROR result;
  int commandData;
  result = hal_DeviceGetCommandData(index, &commandData);
  HANDLE_ES_API_ERROR(result);
  if (commandData == -1) return ES_INVALID_PARAM_ERROR;

  // Call this first
  result = hal_DeviceSetCommandData(index, -1);
  HANDLE_ES_API_ERROR(result);

  esI2C_Handle i2cHandle;
  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  uint8 reply_sts_cnt = commandData;
  return esiIMX500_CommandEnd(i2cHandle, reply_sts_cnt, inWsitStatus,
                              inWaitTimeout);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_BootLoaderFW
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_BootLoaderFW(esDeviceHandle inDevice,
                                       const void *inImage,
                                       size_t inImageSize) {
  return esiIMX500_Command(inDevice, inImage, inImageSize, 0x0, 0x00, 0x00,
                           0x00, 0x00, 0x00, DD_CRS__STATE_TRANSITION_READY,
                           DD_CRS__STATE_TRANSITION_DONE, 5000);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_BootMainFW
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_BootMainFW(esDeviceHandle inDevice,
                                     const void *inImage, size_t inImageSize) {
  return esiIMX500_Command(inDevice, inImage, inImageSize, 0x0, 0x00, 0x01,
                           0x00, 0x00, 0x01, DD_CRS__STATE_TRANSITION_READY,
                           DD_CRS__STATE_TRANSITION_DONE, 5000);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_BootNetworkWeights
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_BootNetworkWeights(esDeviceHandle inDevice,
                                             const void *inImage,
                                             size_t inImageSize) {
  return esiIMX500_Command(inDevice, inImage, inImageSize, 0x0, 0x00, 0x02,
                           0x00, 0x00, 0x02, DD_CRS__STATE_TRANSITION_READY,
                           DD_CRS__STATE_TRANSITION_DONE, 5000);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_ReloadNetworkWeights
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_ReloadNetworkWeights(esDeviceHandle inDevice,
                                               const void *inImage,
                                               size_t inImageSize) {
  return esiIMX500_Command(inDevice, inImage, inImageSize, 0x0, 0x01, 0x00,
                           0x00, 0x00, 0x02, DD_CRS__UPDATE_READY,
                           DD_CRS__UPDATE_DONE, 5000);
}

// -----------------------------------------------------------------------------
//  esIMX500_Flash_BootLoaderFW
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Flash_BootLoaderFW(esDeviceHandle inDevice,
                                         uint32 inFlashAddr) {
  return esiIMX500_Command(inDevice, NULL, 0, inFlashAddr, 0x00, 0x00, 0x00,
                           0x01, 0x00, DD_CRS__STATE_TRANSITION_READY,
                           DD_CRS__STATE_TRANSITION_DONE, 5000);
}

// -----------------------------------------------------------------------------
//  esIMX500_Flash_BootMainFW
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Flash_BootMainFW(esDeviceHandle inDevice,
                                       uint32 inFlashAddr) {
  return esiIMX500_Command(inDevice, NULL, 0, inFlashAddr, 0x00, 0x01, 0x00,
                           0x01, 0x01, DD_CRS__STATE_TRANSITION_READY,
                           DD_CRS__STATE_TRANSITION_DONE, 5000);
}

// -----------------------------------------------------------------------------
//  esIMX500_Flash_BootNetworkWeights
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Flash_BootNetworkWeights(esDeviceHandle inDevice,
                                               uint32 inFlashAddr) {
  return esiIMX500_Command(inDevice, NULL, 0, inFlashAddr, 0x00, 0x02, 0x00,
                           0x01, 0x02, DD_CRS__STATE_TRANSITION_READY,
                           DD_CRS__STATE_TRANSITION_DONE, 5000);
}

// -----------------------------------------------------------------------------
//  esIMX500_Flash_UpdateLoaderFW
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Flash_UpdateLoaderFW(esDeviceHandle inDevice,
                                           uint32 inFlashAddr,
                                           const void *inImage,
                                           size_t inImageSize) {
  return esiIMX500_Command(inDevice, inImage, inImageSize, inFlashAddr, 0x01,
                           0x00, 0x01, 0x00, 0x00, DD_CRS__UPDATE_READY,
                           DD_CRS__UPDATE_DONE, 120 * 1000);
}

// -----------------------------------------------------------------------------
//  esIMX500_Flash_UpdateMainFW
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Flash_UpdateMainFW(esDeviceHandle inDevice,
                                         uint32 inFlashAddr,
                                         const void *inImage,
                                         size_t inImageSize) {
  return esiIMX500_Command(inDevice, inImage, inImageSize, inFlashAddr, 0x01,
                           0x00, 0x01, 0x00, 0x01, DD_CRS__UPDATE_READY,
                           DD_CRS__UPDATE_DONE, 120 * 1000);
}

// -----------------------------------------------------------------------------
//  esIMX500_Flash_UpdateNetworkWeights
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Flash_UpdateNetworkWeights(esDeviceHandle inDevice,
                                                 uint32 inFlashAddr,
                                                 const void *inImage,
                                                 size_t inImageSize) {
  return esiIMX500_Command(inDevice, inImage, inImageSize, inFlashAddr, 0x01,
                           0x00, 0x01, 0x00, 0x02, DD_CRS__UPDATE_READY,
                           DD_CRS__UPDATE_DONE, 120 * 1000);
}

// -----------------------------------------------------------------------------
//  esIMX500_Flash_ReloadNetworkWeights
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Flash_ReloadNetworkWeights(esDeviceHandle inDevice,
                                                 uint32 inFlashAddr) {
  return esiIMX500_Command(inDevice, NULL, 0, inFlashAddr, 0x01, 0x00, 0x00,
                           0x01, 0x02, DD_CRS__UPDATE_READY,
                           DD_CRS__UPDATE_DONE, 120 * 1000);
}

// -----------------------------------------------------------------------------
//  esIMX500_Flash_Erase
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_Flash_Erase(esDeviceHandle inDevice) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  uint8 reply_sts_cnt = 0x00;
  result = esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DD_REF_STS_REG,
                              &reply_sts_cnt);
  if (result != ES_SUCCESS) return result;

  esI2C_RegisterData table[] = {
      {DD_CMD_INT, 0x02},  // 0: DD_CMD_INT = 0x02: DD_FLASH_ERASE_CMD
      {0x00, ES_I2C_REG_DATA_TABLE_EOT}};

  result = esI2C_WriteRegisterTable(i2cHandle, IMX500_I2C_ADDR, table);
  HANDLE_ES_API_ERROR(result);

  // Check : DD_REF_STS_REG (0xD010) -> CMD_REPLY_STS_CNT changed
  reply_sts_cnt++;
  result = esI2C_WaitRegister(i2cHandle, IMX500_I2C_ADDR, DD_REF_STS_REG,
                              reply_sts_cnt, 120000, 0);
  HANDLE_ES_API_ERROR(result);

  // Check : DD_CMD_REPLY_STS (0xD014) -> Flash erase done (0x21)
  result = esI2C_WaitRegister(i2cHandle, IMX500_I2C_ADDR, DD_CMD_REPLY_STS,
                              DD_CRS__FLASH_ERASE_DONE, 120000, 0);
  HANDLE_ES_API_ERROR(result);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_GetDNNOutputSettings
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_GetDNNOutputSettings(
    esDeviceHandle inDevice, uint8 *outDNNResultEnable,
    uint8 *outDNNInputEnable, uint8 *outRawDataEnable, uint8 *outSPIMode,
    uint8 *outSPIFrameLen, uint8 *outSPIFrameToggle, uint32 *outSPIFrequency) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DNN_RESULT_SPI_OUT,
                              outDNNResultEnable);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DNN_INPUT_SPI_OUT,
                              outDNNInputEnable);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, HWA_RAW_DATA_THROUGH,
                              outRawDataEnable);
  HANDLE_ES_API_ERROR(result);

  result =
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DNN_SPI_MODE, outSPIMode);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DNN_SPI_FRAME_LEN,
                              outSPIFrameLen);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DNN_SPI_FRAME_TOGGLE,
                              outSPIFrameToggle);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                              DNN_SPI_SCLK_FREQUENCY, outSPIFrequency);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_SetDNNOutputSettings
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_SetDNNOutputSettings(
    esDeviceHandle inDevice, uint8 inDNNResultEnable, uint8 inDNNInputEnable,
    uint8 inRawDataEnable, uint8 inSPIMode, uint8 inSPIFrameLen,
    uint8 inSPIFrameToggle, uint32 inSPIFrequency) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  uint8 value;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  //  DNN_RESULT_SPI_OUT
  if (inDNNResultEnable == 0)
    value = 0x00;  // Disable
  else
    value = 0x01;  // Enable
  result = esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DNN_RESULT_SPI_OUT,
                               value);
  HANDLE_ES_API_ERROR(result);

  //  DNN_INPUT_SPI_OUT
  if (inDNNInputEnable == 0)
    value = 0x00;  // Disable
  else
    value = 0x01;  // Enable
  result =
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DNN_INPUT_SPI_OUT, value);
  HANDLE_ES_API_ERROR(result);

  //  DNN_RAW_DATA_THROUGH
  if (inRawDataEnable == 0)
    value = 0x00;  // Disable
  else
    value = 0x01;  // Enable
  result = esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, HWA_RAW_DATA_THROUGH,
                               value);
  HANDLE_ES_API_ERROR(result);

  //  DNN_SPI_MODE
  value = inSPIMode;  // (0...3: Mode0...3)
  if (value > 0x03) value = 0x03;
  result = esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DNN_SPI_MODE, value);
  HANDLE_ES_API_ERROR(result);

  //  DNN_SPI_FRAME_LEN
  value = inSPIFrameLen;  // (0:8bit, 1:16bit, 2:32bit)
  if (value > 0x02) value = 0x02;
  result =
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DNN_SPI_FRAME_LEN, value);
  HANDLE_ES_API_ERROR(result);

  //  DNN_SPI_FRAME_TOGGLE
  if (inSPIFrameToggle == 0)
    value = 0x00;  // Not implement
  else
    value = 0x01;  // Implement
  result = esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DNN_SPI_FRAME_TOGGLE,
                               value);
  HANDLE_ES_API_ERROR(result);

  //   DNN_SPI_SCLK_FREQUENCY
  return esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR,
                               DNN_SPI_SCLK_FREQUENCY, inSPIFrequency);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_GetDivTransferSettings
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_GetDivTransferSettings(esDeviceHandle inDevice,
                                                   uint32 *outTransMaxSize,
                                                   uint8 *outResumeSkipCount) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                DNN_SPI_MAX_TRANSFER_SIZE, outTransMaxSize);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                            DNN_SPI_RESUME_SKIP_COUNT, outResumeSkipCount);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_SetDivTransferSettings
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_SetDivTransferSettings(esDeviceHandle inDevice,
                                                   uint32 inTransMaxSize,
                                                   uint8 inResumeSkipCount) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  ES_API_ERROR result;
  esI2C_Handle i2cHandle;
  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR,
                                 DNN_SPI_MAX_TRANSFER_SIZE, inTransMaxSize);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                               DNN_SPI_RESUME_SKIP_COUNT, inResumeSkipCount);
  HANDLE_ES_API_ERROR(result);

  return hal_IMX500_SPI_M_SetDivTransferSettings(index, inTransMaxSize,
                                                 inResumeSkipCount);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_GetTransferSettings
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_GetTransferSettings(esDeviceHandle inDevice,
                                                uint8 *outIndication,
                                                uint8 *outMethod) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                              DNN_SPI_TRANSFER_INDICATION, outIndication);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DNN_SPI_TRANSFER_METHOD,
                            outMethod);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_SetTransferSettings
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_SetTransferSettings(esDeviceHandle inDevice,
                                                uint8 inIndication,
                                                uint8 inMethod) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  // Check parameters and change SPI Master (FPGA/MUX) setting
  ES_API_ERROR result;
  bool isMaster = false;
  if (inIndication != 0) isMaster = true;
  result = hal_DeviceSetSPIMode(index, isMaster);
  HANDLE_ES_API_ERROR(result);

  esI2C_Handle i2cHandle;
  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  esI2C_RegisterData table[] = {
      {DNN_SPI_TRANSFER_INDICATION, 0x00},  // 0: 0: Disable, 1:Enable
      {DNN_SPI_TRANSFER_METHOD, 0x00},      // 1: 0:Continuous, 1-255:n Times
      {0x00, ES_I2C_REG_DATA_TABLE_EOT}};

  // Set inFlashAddr to the table
  table[0].data = inIndication;
  table[1].data = inMethod;

  return esI2C_WriteRegisterTable(i2cHandle, IMX500_I2C_ADDR, table);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_SetResumeTransferSettings
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_SetResumeTransferSettings(esDeviceHandle inDevice,
                                                      uint8 inMethod) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  ES_API_ERROR result;
  esI2C_Handle i2cHandle;
  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DD_SPI_RESUME_TRANSFER,
                             inMethod);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_GetReceiveTimeout
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_GetReceiveTimeout(esDeviceHandle inDevice,
                                              int *outReadTimeout) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  // Calling hal_IMX500_SPI_M_GetReadTimeout instead of
  // esSPI_GetReadTimeout is a bit tricky (comming from ESP32's handle
  // open/close limitation)
  return hal_IMX500_SPI_M_GetReadTimeout(index, outReadTimeout);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_SetReceiveTimeout
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_SetReceiveTimeout(esDeviceHandle inDevice,
                                              int inReadTimeout) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  // Calling hal_IMX500_SPI_M_SetReadTimeout instead of
  // esSPI_SetReadTimeout is a bit tricky (comming from ESP32's handle
  // open/close limitation)
  return hal_IMX500_SPI_M_SetReadTimeout(index, inReadTimeout);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_SetCallback
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_SetCallback(esDeviceHandle inDevice,
                                        void (*inCallback)(void *, size_t,
                                                           void *),
                                        void *inCallbackUserData) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esSPI_Handle spiHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetSPI_Handle(index, &spiHandle, 1);
  HANDLE_ES_API_ERROR(result);

  return esSPI_SetCallback(spiHandle, inCallback, inCallbackUserData);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_SetAsyncCallback
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_SetAsyncCallback(esDeviceHandle inDevice,
                                             void (*inCallback)(void *)) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esSPI_Handle spiHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetSPI_Handle(index, &spiHandle, 1);
  HANDLE_ES_API_ERROR(result);

  return esSPI_SetAsyncCallback(spiHandle, inCallback);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_ReceiveDNNData
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_ReceiveDNNData(esDeviceHandle inDevice,
                                           size_t *ioDataSize, void *outData) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esSPI_Handle spiHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetSPI_Handle(index, &spiHandle, 1);
  HANDLE_ES_API_ERROR(result);

  return esSPI_Read(spiHandle, ioDataSize, outData);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_AsyncReceiveDNNData
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_AsyncReceiveDNNData(esDeviceHandle inDevice,
                                                void *inDataBuffer,
                                                size_t inDataSize,
                                                void *inCallbackUserData) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esSPI_Handle spiHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetSPI_Handle(index, &spiHandle, 1);
  HANDLE_ES_API_ERROR(result);

  return esSPI_AsyncRead(spiHandle, inDataBuffer, inDataSize,
                         inCallbackUserData);
}

// -----------------------------------------------------------------------------
//  esIMX500_SPI_M_AsyncWaitDNNData
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SPI_M_AsyncWaitDNNData(esDeviceHandle inDevice,
                                             size_t *outDataSize,
                                             int32 inTimeout) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esSPI_Handle spiHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetSPI_Handle(index, &spiHandle, 1);
  HANDLE_ES_API_ERROR(result);

  return esSPI_AsyncWait(spiHandle, outDataSize, inTimeout);
}

// -----------------------------------------------------------------------------
//  esIMX500_DNN_GetExecNetwork
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DNN_GetExecNetwork(esDeviceHandle inDevice,
                                         uint8 *outNetwork) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DNN_EXEC_NETWORK,
                            outNetwork);
}

// -----------------------------------------------------------------------------
//  esIMX500_DNN_SetExecNetwork
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DNN_SetExecNetwork(esDeviceHandle inDevice,
                                         uint8 inNetwork) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DNN_EXEC_NETWORK,
                             inNetwork);
}

// -----------------------------------------------------------------------------
//  esIMX500_DNN_GetInputImageFormat
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DNN_GetInputImageFormat(esDeviceHandle inDevice,
                                              uint8 inDNN, uint8 *outFormat) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  if (inDNN > 2) inDNN = 2;

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                            DNN0_INPUT_FORMAT + inDNN, outFormat);
}

// -----------------------------------------------------------------------------
//  esIMX500_DNN_SetInputImageFormat
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DNN_SetInputImageFormat(esDeviceHandle inDevice,
                                              uint8 inDNN, uint8 inFormat) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  if (inDNN > 2) inDNN = 2;

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                             DNN0_INPUT_FORMAT + inDNN, inFormat);
}

// -----------------------------------------------------------------------------
//  esIMX500_DNN_GetNotificationSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DNN_GetNotificationSetting(esDeviceHandle inDevice,
                                                 uint8 *outEnable,
                                                 uint8 *outResultCheck) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  result =
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DD_DET_DNN, outEnable);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DNN_RESULT_CHECK_FLAG,
                            outResultCheck);
}

// -----------------------------------------------------------------------------
//  esIMX500_DNN_SetNotificationSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DNN_SetNotificationSetting(esDeviceHandle inDevice,
                                                 uint8 inEnable,
                                                 uint8 inResultCheck) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  uint8 value;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  //  DD_DET_DNN
  if (inEnable == 0)
    value = 0x00;  // Disabled
  else
    value = 0x01;  // Enabled
  result = esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DD_DET_DNN, value);
  HANDLE_ES_API_ERROR(result);

  //  DD_RESULT_CHECK_FLAG
  if (inResultCheck == 0)
    value = 0x00;  // Without Check
  else
    value = 0x01;  // Check Enable Fla
  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DNN_RESULT_CHECK_FLAG,
                             value);
}

// -----------------------------------------------------------------------------
//  esIMX500_DNN_SetNotificationFunction
// -----------------------------------------------------------------------------
/**
 * \b esIMX500_DNN_SetNotificationFunction sets DNN notification callback
 * function
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inFunc          DNN　Notification callback function
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DNN_SetNotificationFunction(esDeviceHandle inDevice,
                                                  void (*inFunc)(uint32,
                                                                 uint8)) {
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_DNN_GetDigitalOverlapSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DNN_GetDigitalOverlapSetting(esDeviceHandle inDevice,
                                                   uint8 *outMode) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, ISP_DOL_FRAME_SEL,
                            outMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_DNN_SetDigitalOverlapSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DNN_SetDigitalOverlapSetting(esDeviceHandle inDevice,
                                                   uint8 inMode) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  if (inMode > 3) inMode = 3;

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ISP_DOL_FRAME_SEL,
                             inMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_DNN_GetOutputSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DNN_GetOutputSetting(
    esDeviceHandle inDevice, uint16 *out_ch7_x, uint16 *out_ch7_y,
    uint8 *out_ch7_vcid, uint8 *out_ch7_dt, uint8 *out_ch7_packing,
    uint16 *out_ch8_x, uint16 *out_ch8_y, uint8 *out_ch8_vcid,
    uint8 *out_ch8_dt, uint8 *out_ch8_packing) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         DD_CH07_X_OUT_SIZE, out_ch7_x));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         DD_CH07_Y_OUT_SIZE, out_ch7_y));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DD_CH07_VCID,
                                       out_ch7_vcid));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DD_CH07_DT, out_ch7_dt));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       DD_CH07_PACKING, out_ch7_packing));

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         DD_CH08_X_OUT_SIZE, out_ch8_x));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         DD_CH08_Y_OUT_SIZE, out_ch8_y));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DD_CH08_VCID,
                                       out_ch8_vcid));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DD_CH08_DT, out_ch8_dt));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       DD_CH08_PACKING, out_ch8_packing));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_DNN_SetOutputSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DNN_SetOutputSetting(
    esDeviceHandle inDevice, uint16 in_ch7_x, uint16 in_ch7_y,
    uint8 in_ch7_vcid, uint8 in_ch7_dt, uint8 in_ch7_packing, uint16 in_ch8_x,
    uint16 in_ch8_y, uint8 in_ch8_vcid, uint8 in_ch8_dt, uint8 in_ch8_packing) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DD_CH07_X_OUT_SIZE, in_ch7_x));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DD_CH07_Y_OUT_SIZE, in_ch7_y));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DD_CH07_VCID, in_ch7_vcid));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DD_CH07_DT, in_ch7_dt));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DD_CH07_PACKING, in_ch7_packing));

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DD_CH08_X_OUT_SIZE, in_ch8_x));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DD_CH08_Y_OUT_SIZE, in_ch8_y));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DD_CH08_VCID, in_ch8_vcid));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DD_CH08_DT, in_ch8_dt));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        DD_CH08_PACKING, in_ch8_packing));

#ifdef HAL_USE_LIBCAMERA
  ES_API_ERROR_EXIT(
      hal_IMX500_libcamera_SetEmbeddedLineHeight(in_ch7_y + in_ch8_y));
#endif

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_ISP_Init
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_ISP_Init(esDeviceHandle inDevice,
                               ES_IMX500_ISP_SETTING inSetting) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  if (inSetting == ES_IMX500_ISP_SETTING_DEFAULT)
    inSetting = ES_IMX500_ISP_SETTING_FULL_RES;

  // Check inSetting
  switch (inSetting) {
    case ES_IMX500_ISP_SETTING_FULL_RES:
    case ES_IMX500_ISP_SETTING_2_BINNING:
    case ES_IMX500_ISP_SETTING_SCALING:
    case ES_IMX500_ISP_SETTING_CROP:
    case ES_IMX500_ISP_SETTING_SCALING_CROP:
    case ES_IMX500_ISP_SETTING_FULL_RES_IMG_ONLY:
    case ES_IMX500_ISP_SETTING_2_BINNING_IMG_ONLY:
    case ES_IMX500_ISP_SETTING_SCALING_IMG_ONLY:
    case ES_IMX500_ISP_SETTING_CROP_IMG_ONLY:
    case ES_IMX500_ISP_SETTING_SCALING_CROP_IMG_ONLY:
      break;
    default:
      return ES_INVALID_PARAM_ERROR;
  }

  switch (inSetting) {
    case ES_IMX500_ISP_SETTING_FULL_RES:
    case ES_IMX500_ISP_SETTING_FULL_RES_IMG_ONLY:
      // Image crop and output settings
      ES_API_ERROR_EXIT(esIMX500_SetScaleSetting(
          inDevice, 0x02, 0x010));  // Horizontal & Vertical Scaling, 16
      ES_API_ERROR_EXIT(esIMX500_SetScaleExtSetting(
          inDevice, 0x01, 0x010));  // Horizontal Scaling, 16

      ES_API_ERROR_EXIT(esIMX500_SetOutputCropSetting(
          inDevice, 0xFC0, 0x0BE0));  // 4056->4032(refsys), 3040
      ES_API_ERROR_EXIT(
          esIMX500_SetDigitalCropSetting(inDevice, 0x000C, 0x0000, 0x0FC0,
                                         0x0BE0));  // 4056->4032(refsys), 3040
      //      ES_API_ERROR_EXIT(esIMX500_SetBinning(inDevice, 0x00, 0x01, 0x01,
      //      0x00, 0x00, 0x00, 0x00, 0x00, 0x00));
      ES_API_ERROR_EXIT(esIMX500_SetBinning(inDevice, 0x00, 0x01, 0x01, 0x00,
                                            0x00, 0x00, 0x00, 0x00, 0x00));
      ES_API_ERROR_EXIT(esIMX500_SetBinningSum(inDevice, 0x11, 0x01));
      ES_API_ERROR_EXIT(esIMX500_SetBinningWeighting(inDevice, false, false));
      ES_API_ERROR_EXIT(
          esIMX500_SetBinningParameters(inDevice, 0x00, 0x20, 0x00, 0x08));
      // H-Shading
      ES_API_ERROR_EXIT(esIMX500_H_Shading_Set_For_Other(inDevice));
      break;
    //
    case ES_IMX500_ISP_SETTING_2_BINNING:
    case ES_IMX500_ISP_SETTING_2_BINNING_IMG_ONLY:
      // Image crop and output settings
      ES_API_ERROR_EXIT(esIMX500_SetScaleSetting(
          inDevice, 0x02, 0x010));  // Horizontal & Vertical Scaling, 16
      ES_API_ERROR_EXIT(esIMX500_SetScaleExtSetting(
          inDevice, 0x01, 0x010));  // Horizontal Scaling, 16

      ES_API_ERROR_EXIT(esIMX500_SetOutputCropSetting(
          inDevice, 0x07E0, 0x5F0));  // 2028->2016(refsys), 1520
      ES_API_ERROR_EXIT(
          esIMX500_SetDigitalCropSetting(inDevice, 0x0006, 0x0000, 0x07E0,
                                         0x05F0));  // 2028->2016(refsys), 1520

      // Binning settings
      //      ES_API_ERROR_EXIT(esIMX500_SetBinning(inDevice, 0x01, 0x02, 0x02,
      //      0x00, 0x00, 0x00, 0x00, 0x00, 0x00));
      ES_API_ERROR_EXIT(esIMX500_SetBinning(inDevice, 0x01, 0x02, 0x02, 0x02,
                                            0x00, 0x00, 0x00, 0x00, 0x00));
      ES_API_ERROR_EXIT(esIMX500_SetBinningSum(inDevice, 0x11, 0x01));
      ES_API_ERROR_EXIT(esIMX500_SetBinningWeighting(inDevice, true, true));
      ES_API_ERROR_EXIT(
          esIMX500_SetBinningParameters(inDevice, 0x00, 0x20, 0x00, 0x08));
      // H-Shading
      ES_API_ERROR_EXIT(esIMX500_H_Shading_Set_For_Binning(inDevice));
      break;
    //
    case ES_IMX500_ISP_SETTING_SCALING:
    case ES_IMX500_ISP_SETTING_SCALING_IMG_ONLY:
      // Image crop and output settings
      ES_API_ERROR_EXIT(esIMX500_SetScaleSetting(
          inDevice, 0x02, 0x020));  // Horizontal & Vertical Scaling, 32
      ES_API_ERROR_EXIT(esIMX500_SetScaleExtSetting(
          inDevice, 0x01, 0x020));  // Horizontal Scaling, 32

      ES_API_ERROR_EXIT(esIMX500_SetOutputCropSetting(
          inDevice, 0x07E0, 0x5F0));  // 2028->2016(refsys), 1520
      ES_API_ERROR_EXIT(
          esIMX500_SetDigitalCropSetting(inDevice, 0x000C, 0x0000, 0x0FC0,
                                         0x0BE0));  // 4056->4032(refsys), 3040
      //      ES_API_ERROR_EXIT(esIMX500_SetBinning(inDevice, 0x00, 0x01, 0x01,
      //      0x00, 0x00, 0x00, 0x00, 0x00, 0x00));
      ES_API_ERROR_EXIT(esIMX500_SetBinning(inDevice, 0x00, 0x01, 0x01, 0x00,
                                            0x00, 0x00, 0x00, 0x00, 0x00));
      ES_API_ERROR_EXIT(esIMX500_SetBinningSum(inDevice, 0x11, 0x01));
      ES_API_ERROR_EXIT(esIMX500_SetBinningWeighting(inDevice, false, false));
      ES_API_ERROR_EXIT(
          esIMX500_SetBinningParameters(inDevice, 0x00, 0x20, 0x00, 0x08));
      // H-Shading
      ES_API_ERROR_EXIT(esIMX500_H_Shading_Set_For_Other(inDevice));
      break;
    //
    case ES_IMX500_ISP_SETTING_CROP:
    case ES_IMX500_ISP_SETTING_CROP_IMG_ONLY:
      // Image crop and output settings
      ES_API_ERROR_EXIT(esIMX500_SetScaleSetting(
          inDevice, 0x02, 0x010));  // Horizontal & Vertical Scaling, 16
      ES_API_ERROR_EXIT(esIMX500_SetScaleExtSetting(
          inDevice, 0x01, 0x010));  // Horizontal Scaling, 16

      ES_API_ERROR_EXIT(esIMX500_SetOutputCropSetting(
          inDevice, 0x07E0, 0x5F0));  // 2028->2016(refsys), 1520
      ES_API_ERROR_EXIT(
          esIMX500_SetDigitalCropSetting(inDevice, 0x3FC, (0x5F0 >> 1), 0x07E0,
                                         0x05F0));  // 2028->2016(refsys), 1520
      //      ES_API_ERROR_EXIT(esIMX500_SetBinning(inDevice, 0x00, 0x01, 0x01,
      //      0x00, 0x00, 0x00, 0x00, 0x00, 0x00));
      ES_API_ERROR_EXIT(esIMX500_SetBinning(inDevice, 0x00, 0x01, 0x01, 0x00,
                                            0x00, 0x00, 0x00, 0x00, 0x00));
      ES_API_ERROR_EXIT(esIMX500_SetBinningSum(inDevice, 0x11, 0x01));
      ES_API_ERROR_EXIT(esIMX500_SetBinningWeighting(inDevice, false, false));
      ES_API_ERROR_EXIT(
          esIMX500_SetBinningParameters(inDevice, 0x00, 0x20, 0x00, 0x08));
      // H-Shading
      ES_API_ERROR_EXIT(esIMX500_H_Shading_Set_For_Other(inDevice));
      break;
    //
    case ES_IMX500_ISP_SETTING_SCALING_CROP:
    case ES_IMX500_ISP_SETTING_SCALING_CROP_IMG_ONLY:
      // Image crop and output settings
      ES_API_ERROR_EXIT(esIMX500_SetScaleSetting(
          inDevice, 0x02, 0x015));  // Horizontal & Vertical Scaling, 21
      ES_API_ERROR_EXIT(esIMX500_SetScaleExtSetting(
          inDevice, 0x01, 0x015));  // Horizontal Scaling, 21

      ES_API_ERROR_EXIT(esIMX500_SetOutputCropSetting(
          inDevice, 0x07E0, 0x5F0));  // 2028->2016(refsys), 1520
      ES_API_ERROR_EXIT(esIMX500_SetDigitalCropSetting(
          inDevice, 0x2C1, 0x20B, 0x0A56,
          0x07CB));  // 0x2C1 = (0xFD8-0xA56) >> 1, 0x20B = ((0xBE0 - 0x7CB) >>
                     // 1
      //      ES_API_ERROR_EXIT(esIMX500_SetBinning(inDevice, 0x00, 0x01, 0x01,
      //      0x00, 0x00, 0x00, 0x00, 0x00, 0x00));
      ES_API_ERROR_EXIT(esIMX500_SetBinning(inDevice, 0x00, 0x01, 0x01, 0x00,
                                            0x00, 0x00, 0x00, 0x00, 0x00));
      ES_API_ERROR_EXIT(esIMX500_SetBinningSum(inDevice, 0x11, 0x01));
      ES_API_ERROR_EXIT(esIMX500_SetBinningWeighting(inDevice, false, false));
      ES_API_ERROR_EXIT(
          esIMX500_SetBinningParameters(inDevice, 0x00, 0x20, 0x00, 0x08));
      // H-Shading
      ES_API_ERROR_EXIT(esIMX500_H_Shading_Set_For_Other(inDevice));
      break;
    default:
      break;
  }

  // MIPI and other Settings
  //  return hal_IMX500_ISP_Init(index, inSetting);
  ES_API_ERROR_EXIT(hal_IMX500_ISP_Init(index, inSetting));
  gSetting = inSetting;
  switch (inSetting) {
    case ES_IMX500_ISP_SETTING_FULL_RES:
    case ES_IMX500_ISP_SETTING_FULL_RES_IMG_ONLY:
      gFPS = 999;
      break;
    case ES_IMX500_ISP_SETTING_2_BINNING:
    case ES_IMX500_ISP_SETTING_2_BINNING_IMG_ONLY:
      gFPS = 2997;
      break;
    case ES_IMX500_ISP_SETTING_SCALING:
    case ES_IMX500_ISP_SETTING_SCALING_IMG_ONLY:
    case ES_IMX500_ISP_SETTING_CROP:
    case ES_IMX500_ISP_SETTING_CROP_IMG_ONLY:
    case ES_IMX500_ISP_SETTING_SCALING_CROP:
    case ES_IMX500_ISP_SETTING_SCALING_CROP_IMG_ONLY:
      gFPS = 1998;
      break;
    default:
      break;
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_ISP_ImageAdjustment_Init
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_ISP_ImageAdjustment_Init(esDeviceHandle inDevice) {
  // 5.3.1 ISP Clamp Control
  ES_API_ERROR_EXIT(esIMX500_OPB_Set(inDevice, 256, 256, 256, 256));

  // 5.3.2 Shading Correction
  ES_API_ERROR_EXIT(esIMX500_LSC_SetEnable(inDevice, true));
  ES_API_ERROR_EXIT(
      esIMX500_LSC_SetEnabledCh(inDevice, true, true, true, true));
  ES_API_ERROR_EXIT(esIMX500_LSC_SetKnotPointData(
      inDevice, gLscKnotR, gLscKnotGR, gLscKnotGB, gLscKnotB));

  // 5.3.3 Exposure Control
  ES_API_ERROR_EXIT(esIMX500_AE_SetEnable(inDevice, true));
  ES_API_ERROR_EXIT(esIMX500_AE_SetMode(inDevice, 0x00));
  ES_API_ERROR_EXIT(esIMX500_AE_SetTargetBrightness(inDevice, 0x1888));

  // 5.3.4.2.2 Pre-white Balance Adjustment
  ES_API_ERROR_EXIT(esIMX500_AWB_Set5800KFactors(inDevice, 0x0DF2, 0x105C));
  ES_API_ERROR_EXIT(esIMX500_AWB_Set3200KGains(inDevice, 0x0188, 0x289));

  // 5.3.4 White Balance Control
  ES_API_ERROR_EXIT(esIMX500_WBG_Set(inDevice, 0x032A, 0x0100, 0x0100, 0x01CC));

  // 5.3.6.1 Color Correction Matrix
  ES_API_ERROR_EXIT(esIMX500_CCM_SetEnable(inDevice, true));
  ES_API_ERROR_EXIT(esIMX500_CCM_SetMatrix(inDevice, gDefaultLMTX));

  // 5.3.6.2 Gamma Correction
  ES_API_ERROR_EXIT(
      esIMX500_GMC_SetKnotPoints(inDevice, gDefaultGammaCorrection));
  ES_API_ERROR_EXIT(esIMX500_GMC_SetEnable(inDevice, true));

  // 5.3.6.4 Y-Gamma Correction
  ES_API_ERROR_EXIT(esIMX500_YGM_SetKnotPoints(inDevice, gDefaultYGamma));
  ES_API_ERROR_EXIT(esIMX500_YGM_SetMode(inDevice, true));

  // 5.3.6.3 Saturation Adjustment (ES2 setting)
  ES_API_ERROR_EXIT(
      esIMX500_HUE_SetSaturationAdjustments(inDevice, gHueGainCoef));

  // 5.3.7.1 DWP Scaling
  ES_API_ERROR_EXIT(esIMX500_DWP_SetScaling(inDevice, 0x0000, 0x0000, 0x0FD8,
                                            0x0BE0));  // 4056, 3040

  // 5.3.8.1 Normalization
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      ES_API_ERROR_EXIT(esIMX500_LEV_SetNormalizationParameters(
          inDevice, i, j,               // DNN, ch
          0x0180, 0, 0x007F, 0x0180));  // Value, shift, max, min

  // DNN Settings
  ES_API_ERROR_EXIT(esIMX500_DNN_SetInputImageFormat(inDevice, 0, 0));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_OPB_Get
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_OPB_Get(esDeviceHandle inDevice, uint16 *outR,
                              uint16 *outGR, uint16 *outGB, uint16 *outB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_OPB_VAL_R, outR));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_OPB_VAL_GR, outGR));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_OPB_VAL_GB, outGB));
  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_OPB_VAL_B, outB);
}

// -----------------------------------------------------------------------------
//  esIMX500_OPB_Set
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_OPB_Set(esDeviceHandle inDevice, uint16 inR, uint16 inGR,
                              uint16 inGB, uint16 inB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_OPB_VAL_R, inR));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_OPB_VAL_GR, inGR));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_OPB_VAL_GB, inGB));
  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_OPB_VAL_B, inB);
}

// -----------------------------------------------------------------------------
//  esIMX500_LSC_GetEnable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LSC_GetEnable(esDeviceHandle inDevice, bool *outEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       ISP_LSC_CRCT_ENABLE, &value));

  if (value == 0)
    *outEnable = false;
  else
    *outEnable = true;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_LSC_SetEnable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LSC_SetEnable(esDeviceHandle inDevice, bool inEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inEnable == false)
    value = 0x00;  // OFF
  else
    value = 0x01;  // ON
  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ISP_LSC_CRCT_ENABLE,
                             value);
}

// -----------------------------------------------------------------------------
//  esIMX500_LSC_GetEnabledCh
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LSC_GetEnabledCh(esDeviceHandle inDevice, bool *outR,
                                       bool *outGR, bool *outGB, bool *outB) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       ISP_LSC_EN_EACH_COLOR, &value));

  if ((value & 0x01) == 0)
    *outR = false;
  else
    *outR = true;
  if ((value & 0x02) == 0)
    *outGR = false;
  else
    *outGR = true;
  if ((value & 0x04) == 0)
    *outGB = false;
  else
    *outGB = true;
  if ((value & 0x08) == 0)
    *outB = false;
  else
    *outB = true;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_LSC_SetEnabledCh
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LSC_SetEnabledCh(esDeviceHandle inDevice, bool inR,
                                       bool inGR, bool inGB, bool inB) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  value = 0;
  if (inR == true) value += 0x01;
  if (inGR == true) value += 0x02;
  if (inGB == true) value += 0x04;
  if (inB == true) value += 0x08;

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ISP_LSC_EN_EACH_COLOR,
                             value);
}

// -----------------------------------------------------------------------------
//  esIMX500_LSC_GetKnotPointData
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LSC_GetKnotPointData(esDeviceHandle inDevice,
                                           uint16 *outR, uint16 *outGR,
                                           uint16 *outGB, uint16 *outB) {
  uint32 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  for (int i = 0; i < ES_IMX500_ISP_LSCKNOT_NUM; i++) {
    ES_API_ERROR_EXIT(esI2C_ReadRegister32(
        i2cHandle, IMX500_I2C_ADDR, ISP_PRE_LSCKNOT_GR00 + i * 4, &value));
    outGR[i] = value & 0x3FF;          // [9:0]
    outR[i]  = (value >> 16) & 0x3FF;  // [25:16]

    ES_API_ERROR_EXIT(esI2C_ReadRegister32(
        i2cHandle, IMX500_I2C_ADDR, ISP_PRE_LSCKNOT_B00 + i * 4, &value));
    outB[i]  = value & 0x3FF;          // [9:0]
    outGB[i] = (value >> 16) & 0x3FF;  // [25:16]
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_LSC_SetKnotPointData
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LSC_SetKnotPointData(esDeviceHandle inDevice,
                                           const uint16 *inR,
                                           const uint16 *inGR,
                                           const uint16 *inGB,
                                           const uint16 *inB) {
  uint32 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  for (int i = 0; i < ES_IMX500_ISP_LSCKNOT_NUM; i++) {
    value = inGR[i] & 0x3FFF;            // [9:0]
    value += ((inR[i] & 0x3FFF) << 16);  // [25:16]
    ES_API_ERROR_EXIT(esI2C_WriteRegister32(
        i2cHandle, IMX500_I2C_ADDR, ISP_PRE_LSCKNOT_GR00 + i * 4, value));

    value = inB[i] & 0x3FFF;              // [9:0]
    value += ((inGB[i] & 0x3FFF) << 16);  // [25:16]
    ES_API_ERROR_EXIT(esI2C_WriteRegister32(
        i2cHandle, IMX500_I2C_ADDR, ISP_PRE_LSCKNOT_B00 + i * 4, value));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_LSC_ReflectKnotPointData
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LSC_ReflectKnotPointData(esDeviceHandle inDevice) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       ISP_LSC_KNOTSRAM_RAMSEL_TOGGLE, &value));
  if (value == 0) {
    value = 1;
  } else {
    value = 0;
  }

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                             ISP_LSC_KNOTSRAM_RAMSEL_TOGGLE, value);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetMode(esDeviceHandle inDevice, uint8 *outMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, AEMODE_SN1, outMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetMode(esDeviceHandle inDevice, uint8 inMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, AEMODE_SN1, inMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetUserValues
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetUserValues(esDeviceHandle inDevice, uint8 inIndex,
                                       uint16 *outUserR, uint16 *outUserB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);
  uint16 addrR, addrB;

  switch (inIndex) {
    case 0:
      addrR = USER0_R;
      addrB = USER0_B;
      break;
    case 1:
      addrR = USER1_R;
      addrB = USER1_B;
      break;
    case 2:
      addrR = USER2_R;
      addrB = USER2_B;
      break;
    case 3:
      addrR = USER3_R;
      addrB = USER3_B;
      break;
    default:
      return ES_INVALID_PARAM_ERROR;
  }

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, addrR, outUserR));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, addrB, outUserB));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetUserValues
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetUserValues(esDeviceHandle inDevice, uint8 inIndex,
                                       uint16 inUserR, uint16 inUserB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);
  uint16 addrR, addrB;

  switch (inIndex) {
    case 0:
      addrR = USER0_R;
      addrB = USER0_B;
      break;
    case 1:
      addrR = USER1_R;
      addrB = USER1_B;
      break;
    case 2:
      addrR = USER2_R;
      addrB = USER2_B;
      break;
    case 3:
      addrR = USER3_R;
      addrB = USER3_B;
      break;
    default:
      return ES_INVALID_PARAM_ERROR;
  }

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, addrR, inUserR));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, addrB, inUserB));
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetEnable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetEnable(esDeviceHandle inDevice, bool *outEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, ISP_MANUAL_MODE, &value));

  if (value == 0)  // manual mode : (0:OFF, 1:ON)
    *outEnable = true;
  else
    *outEnable = false;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetEnable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetEnable(esDeviceHandle inDevice, bool inEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inEnable == false)
    value = 0x01;  // Manual mode on
  else
    value = 0x00;  // Manual mode off
  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ISP_MANUAL_MODE,
                             value);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetLineLimit
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetLineLimit(esDeviceHandle inDevice, bool *outEnable,
                                      uint16 *outLineMax) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       AELINE_LIMIT_F_TYPE1, &value));

  if (value == 0)
    *outEnable = false;
  else
    *outEnable = true;

  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                              AELINE_MAXSHT_LIMIT_TYPE1, outLineMax);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetLineLimit
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetLineLimit(esDeviceHandle inDevice, bool inEnable,
                                      uint16 inLineMax) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inEnable == false)
    value = 0x00;
  else
    value = 0x01;

  ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                        AELINE_LIMIT_F_TYPE1, value));
  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                               AELINE_MAXSHT_LIMIT_TYPE1, inLineMax);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetMinimumLine
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetMinimumLine(esDeviceHandle inDevice,
                                        uint8 *outValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, SHTMINLINE, outValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetMinimumLine
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetMinimumLine(esDeviceHandle inDevice,
                                        uint8 inValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, SHTMINLINE, inValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetISOLimit
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetISOLimit(esDeviceHandle inDevice,
                                     uint8 *outISOMAX) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, ISOMAX, outISOMAX);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetISOLimit
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetISOLimit(esDeviceHandle inDevice, uint8 inISOMAX) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inISOMAX > 31) inISOMAX = 31;

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ISOMAX, inISOMAX);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetAGCInitial
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetAGCInitial(esDeviceHandle inDevice,
                                       uint8 *outInitial) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, IDAGC, outInitial);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetAGCInitial
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetAGCInitial(esDeviceHandle inDevice,
                                       uint8 inInitial) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, IDAGC, inInitial);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetAGCMin
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetAGCMin(esDeviceHandle inDevice, uint8 *outMin) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, AGCMINGAIN, outMin);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetAGCMin
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetAGCMin(esDeviceHandle inDevice, uint8 inMin) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, AGCMINGAIN, inMin);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetAGCGain1Type1
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetAGCGain1Type1(esDeviceHandle inDevice,
                                          uint8 *outGain1Type1) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, AGCGAIN1_TYPE1,
                            outGain1Type1);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetAGCGain1Type1
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetAGCGain1Type1(esDeviceHandle inDevice,
                                          uint8 inGain1Type1) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, AGCGAIN1_TYPE1,
                             inGain1Type1);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetSetting(esDeviceHandle inDevice, uint32 *outShutter,
                                    uint16 *outAnalogGain,
                                    uint16 *outDigitalGain, uint8 *outPGAGain) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                         ISP_APOUT_SHUTTER, outShutter));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ISP_APOUT_AGAIN, outAnalogGain));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ISP_APOUT_DGAIN, outDigitalGain));
  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, ISP_APOUT_PGA,
                            outPGAGain);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetFLCMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetFLCMode(esDeviceHandle inDevice,
                                    uint8 *outFLCMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, FLCMODE_MONI,
                            outFLCMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetFLCMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetFLCMode(esDeviceHandle inDevice, uint8 inFLCMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, FLCMODE_MONI,
                             inFLCMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetUserShutterSettting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetUserShutterSettting(esDeviceHandle inDevice,
                                                uint16 *outValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, AEUSERSHT0, outValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetUserShutterSettting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetUserShutterSettting(esDeviceHandle inDevice,
                                                uint16 inValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, AEUSERSHT0, inValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetUserAGCSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetUserAGCSetting(esDeviceHandle inDevice,
                                           uint8 *outValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, AEUSERAGC0, outValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetUserAGCSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetUserAGCSetting(esDeviceHandle inDevice,
                                           uint8 inValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, AEUSERAGC0, inValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetTargetBrightness
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetTargetBrightness(esDeviceHandle inDevice,
                                             uint16 *outValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, EVREF_TYPE1,
                              outValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetTargetBrightness
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetTargetBrightness(esDeviceHandle inDevice,
                                             uint16 inValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, EVREF_TYPE1,
                               inValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetEVCorrection
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetEVCorrection(esDeviceHandle inDevice,
                                         int8 *outValue, uint8 *outPGains,
                                         uint8 *outMGains) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, EVSEL, (uint8 *)outValue));

  for (int i = 0; i < ES_IMX500_ISP_EV_GAIN_NUM; i++) {
    if (outPGains != NULL)
      ES_API_ERROR_EXIT(esI2C_ReadRegister(
          i2cHandle, IMX500_I2C_ADDR, EVSEL_GAIN_P1_3 + i, &(outPGains[i])));
    if (outMGains != NULL)
      ES_API_ERROR_EXIT(esI2C_ReadRegister(
          i2cHandle, IMX500_I2C_ADDR, EVSEL_GAIN_M1_3 + i, &(outMGains[i])));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetEVCorrection
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetEVCorrection(esDeviceHandle inDevice, int8 inValue,
                                         const uint8 *inPGains,
                                         const uint8 *inMGains) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  int8_t value = inValue;
  if (value > 6) inValue = 6;
  if (value < -6) inValue = -6;
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, EVSEL,
                          inValue));  // int8 to uint8 cast is happening here

  for (int i = 0; i < ES_IMX500_ISP_EV_GAIN_NUM; i++) {
    if (inPGains != NULL)
      ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                            EVSEL_GAIN_P1_3 + i, inPGains[i]));
    if (inMGains != NULL)
      ES_API_ERROR_EXIT(esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR,
                                            EVSEL_GAIN_M1_3 + i, inMGains[i]));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_GetConvergenceSpeed
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_GetConvergenceSpeed(esDeviceHandle inDevice,
                                             uint8 *outValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, AESPEED_MONI, outValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_AE_SetConvergenceSpeed
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AE_SetConvergenceSpeed(esDeviceHandle inDevice,
                                             uint8 inValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, AESPEED_MONI, inValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_GetIntegTime
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetIntegTime(esDeviceHandle inDevice, uint16 *outLines) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, COARSE_INTEG_TIME,
                              outLines);
}

// -----------------------------------------------------------------------------
//  esIMX500_SetIntegTime
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetIntegTime(esDeviceHandle inDevice, uint16 inLines) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, COARSE_INTEG_TIME,
                               inLines);
}

// -----------------------------------------------------------------------------
//  esIMX500_GetAnalogGain
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetAnalogGain(esDeviceHandle inDevice, uint16 *outGain,
                                    int16 *outC0, int16 *outC1) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ANA_GAIN_GLOBAL, outGain));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ANA_GAIN_C0, (uint16 *)outC0));
  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, ANA_GAIN_C1,
                              (uint16 *)outC1);
}

// -----------------------------------------------------------------------------
//  esIMX500_SetAnalogGain
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetAnalogGain(esDeviceHandle inDevice, uint16 inGain) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inGain > 978) inGain = 978;

  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, ANA_GAIN_GLOBAL,
                               inGain);
}

// -----------------------------------------------------------------------------
//  esIMX500_GetDigitalGain
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetDigitalGain(esDeviceHandle inDevice, uint16 *outGain) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, DIG_GAIN_GR, outGain);
}

// -----------------------------------------------------------------------------
//  esIMX500_SetDigitalGain
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetDigitalGain(esDeviceHandle inDevice, uint16 inGain) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inGain < 0x100) inGain = 0x100;
  if (inGain > 0xFFF) inGain = 0xFFF;
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, DIG_GAIN_GR, inGain));

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DPGA_USE_GLOBAL_GAIN,
                             0x01);  // Only this setting is allowed
}

// -----------------------------------------------------------------------------
//  esIMX500_PGA_GetGain
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_PGA_GetGain(esDeviceHandle inDevice, uint8 *outGain) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, ISP_PGA_GAIN, outGain);
}

// -----------------------------------------------------------------------------
//  esIMX500_PGA_SetGain
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_PGA_SetGain(esDeviceHandle inDevice, uint8 inGain) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inGain < 0x20) inGain = 0x20;

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ISP_PGA_GAIN, inGain);
}

// -----------------------------------------------------------------------------
//  esIMX500_WBG_Get
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_WBG_Get(esDeviceHandle inDevice, uint16 *outR,
                              uint16 *outGR, uint16 *outGB, uint16 *outB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_WBG_GAIN_R, outR));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_WBG_GAIN_GR, outGR));
  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_WBG_GAIN_GB, outGB));
  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_WBG_GAIN_B, outB);
}

// -----------------------------------------------------------------------------
//  esIMX500_WBG_Set
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_WBG_Set(esDeviceHandle inDevice, uint16 inR, uint16 inGR,
                              uint16 inGB, uint16 inB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_WBG_GAIN_R, inR));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_WBG_GAIN_GR, inGR));
  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_WBG_GAIN_GB, inGB));
  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_WBG_GAIN_B, inB);
}

// -----------------------------------------------------------------------------
//  esIMX500_WBG_GetGainThroughMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_WBG_GetGainThroughMode(esDeviceHandle inDevice,
                                             uint8 *outMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, WBGAIN_THMODE, outMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_WBG_SetGainThroughMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_WBG_SetGainThroughMode(esDeviceHandle inDevice,
                                             uint8 inMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, WBGAIN_THMODE, inMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_AWB_GetMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AWB_GetMode(esDeviceHandle inDevice, uint8 *outMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, AWBMODE_SN1, outMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_AWB_SetMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AWB_SetMode(esDeviceHandle inDevice, uint8 inMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, AWBMODE_SN1, inMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_AWB_GetGainStep
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AWB_GetGainStep(esDeviceHandle inDevice,
                                      uint8 *outValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, ATW_GAINS_IN_MONI,
                            outValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_AWB_SetGainStep
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AWB_SetGainStep(esDeviceHandle inDevice, uint8 inValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ATW_GAINS_IN_MONI,
                             inValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_AWB_GetPreAdjModes
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AWB_GetPreAdjModes(esDeviceHandle inDevice,
                                         uint8 *outMode, uint8 *outSubMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, ADJMODE, outMode));
  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, ADJSUBMODE, outSubMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_AWB_SetPreAdjModes
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AWB_SetPreAdjModes(esDeviceHandle inDevice, uint8 inMode,
                                         uint8 inSubMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ADJMODE, inMode));
  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ADJSUBMODE, inSubMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_AWB_Get5800KFactors
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AWB_Get5800KFactors(esDeviceHandle inDevice,
                                          uint16 *outFactorR,
                                          uint16 *outFactorB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, NORMR, outFactorR));
  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, NORMB, outFactorB);
}

// -----------------------------------------------------------------------------
//  esIMX500_AWB_Set5800KFactors
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AWB_Set5800KFactors(esDeviceHandle inDevice,
                                          uint16 inFactorR, uint16 inFactorB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, NORMR, inFactorR));
  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, NORMB, inFactorB);
}

// -----------------------------------------------------------------------------
//  esIMX500_AWB_Get3200KGains
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AWB_Get3200KGains(esDeviceHandle inDevice,
                                        uint16 *outGainR, uint16 *outGainB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, AWBPRER, outGainR));
  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, AWBPREB, outGainB);
}

// -----------------------------------------------------------------------------
//  esIMX500_AWB_Set3200KGains
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AWB_Set3200KGains(esDeviceHandle inDevice, uint16 inGainR,
                                        uint16 inGainB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, AWBPRER, inGainR));
  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, AWBPREB, inGainB);
}

// -----------------------------------------------------------------------------
//  esIMX500_AWB_Get
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AWB_Get(esDeviceHandle inDevice, uint16 *outR,
                              uint16 *outGR, uint16 *outGB, uint16 *outB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ISP_APOUT_WBGIN_R, outR));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ISP_APOUT_WBGIN_GR, outGR));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ISP_APOUT_WBGIN_GB, outGB));
  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_APOUT_WBGIN_B,
                              outB);
}

// -----------------------------------------------------------------------------
//  esIMX500_AWB_Set
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_AWB_Set(esDeviceHandle inDevice, uint16 inR, uint16 inGR,
                              uint16 inGB, uint16 inB) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          ISP_APOUT_WBGIN_R, inR));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          ISP_APOUT_WBGIN_GR, inGR));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          ISP_APOUT_WBGIN_GB, inGB));
  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, ISP_APOUT_WBGIN_B,
                               inB);
}

// -----------------------------------------------------------------------------
//  esIMX500_CCM_GetEnable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_CCM_GetEnable(esDeviceHandle inDevice, bool *outEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, ISP_LMTX_MODE, &value));

  if (value == 0)
    *outEnable = false;
  else
    *outEnable = true;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_CCM_SetEnable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_CCM_SetEnable(esDeviceHandle inDevice, bool inEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inEnable == false)
    value = 0x00;  // OFF
  else
    value = 0x01;  // ON
  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ISP_LMTX_MODE, value);
}

// -----------------------------------------------------------------------------
//  esIMX500_CCM_GetMatrix
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_CCM_GetMatrix(esDeviceHandle inDevice,
                                    uint16 *outMatrix) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  for (int i = 0; i < ES_IMX500_ISP_LMTX_VAL_NUM; i++) {
    ES_API_ERROR_EXIT(esI2C_ReadRegister16(
        i2cHandle, IMX500_I2C_ADDR, ISP_LMTX_RG_VAL + i * 2, &(outMatrix[i])));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_CCM_SetMatrix
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_CCM_SetMatrix(esDeviceHandle inDevice,
                                    const uint16 *inMatrix) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  for (int i = 0; i < ES_IMX500_ISP_LMTX_VAL_NUM; i++) {
    ES_API_ERROR_EXIT(esI2C_WriteRegister16(
        i2cHandle, IMX500_I2C_ADDR, ISP_LMTX_RG_VAL + i * 2, inMatrix[i]));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GMC_GetEnable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GMC_GetEnable(esDeviceHandle inDevice, bool *outEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, ISP_GAMMA_MODE, &value));

  if (value == 0)
    *outEnable = false;
  else
    *outEnable = true;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GMC_SetEnable
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GMC_SetEnable(esDeviceHandle inDevice, bool inEnable) {
  uint8 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inEnable == false)
    value = 0x00;  // OFF
  else
    value = 0x01;  // ON
  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ISP_GAMMA_MODE, value);
}

// -----------------------------------------------------------------------------
//  esIMX500_GMC_GetKnotPoints
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GMC_GetKnotPoints(esDeviceHandle inDevice,
                                        uint32 *outKnotPoints) {
  int32 max;
  int32 cnt;
  uint16 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  max   = (uint32)(ES_IMX500_ISP_GMC_UINT32_NUM / 3);
  cnt   = 0;
  value = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < (max - 1); j++) {
      ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                             G_KNOT_R000 + cnt * 4,
                                             &(outKnotPoints[cnt])));
      cnt++;
    }
    ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                           G_KNOT_R000 + cnt * 4, &value));
    outKnotPoints[cnt] = (uint32)value;
    cnt++;
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_GMC_SetKnotPoints
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GMC_SetKnotPoints(esDeviceHandle inDevice,
                                        const uint32 *inKnotPoints) {
  int32 max;
  int32 cnt;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  max = (uint32)(ES_IMX500_ISP_GMC_UINT32_NUM / 3);
  cnt = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < (max - 1); j++) {
      ES_API_ERROR_EXIT(esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR,
                                              G_KNOT_R000 + cnt * 4,
                                              inKnotPoints[cnt]));
      cnt++;
    }
    ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                            G_KNOT_R000 + cnt * 4,
                                            (uint16)inKnotPoints[cnt]));
    cnt++;
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_HUE_GetSaturationAdjustments
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_HUE_GetSaturationAdjustments(esDeviceHandle inDevice,
                                                   uint32 *outAdjustments) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  for (int i = 0; i < ES_IMX500_ISP_HUE_UINT32_NUM; i++) {
    ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                           HUEGAIN_COEF0_RYGAIN1 + i * 4,
                                           &(outAdjustments[i])));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_HUE_SetSaturationAdjustments
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_HUE_SetSaturationAdjustments(
    esDeviceHandle inDevice, const uint32 *inAdjustments) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  for (int i = 0; i < ES_IMX500_ISP_HUE_UINT32_NUM; i++) {
    ES_API_ERROR_EXIT(esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR,
                                            HUEGAIN_COEF0_RYGAIN1 + i * 4,
                                            inAdjustments[i]));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_YGM_GetMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_YGM_GetMode(esDeviceHandle inDevice, uint8 *outMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, ISP_YGAMMA_MODE,
                            outMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_GMC_GetKnotPoints
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_YGM_SetMode(esDeviceHandle inDevice, uint8 inMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ISP_YGAMMA_MODE,
                             inMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_YGM_GetKnotPoints
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_YGM_GetKnotPoints(esDeviceHandle inDevice,
                                        uint32 *outKnotPoints) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  for (int i = 0; i < ES_IMX500_ISP_YGAMMA_UINT32_NUM; i++) {
    ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                           ISP_YGAMMA_KNOT_Y0 + i * 4,
                                           &(outKnotPoints[i])));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_YGM_SetKnotPoints
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_YGM_SetKnotPoints(esDeviceHandle inDevice,
                                        const uint32 *inKnotPoints) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  for (int i = 0; i < ES_IMX500_ISP_YGAMMA_UINT32_NUM; i++) {
    ES_API_ERROR_EXIT(esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR,
                                            ISP_YGAMMA_KNOT_Y0 + i * 4,
                                            inKnotPoints[i]));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_DWP_GetScaling
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DWP_GetScaling(esDeviceHandle inDevice,
                                     uint16 *outHOffset, uint16 *outVOffset,
                                     uint16 *outHSize, uint16 *outVSize) {
  uint32 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                         DWP_AP_VC_HOFFSET, &value));
  *outHOffset = value & 0xFFF;
  *outVOffset = (value >> 16) & 0xFFF;
  ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                         DWP_AP_VC_HSIZE, &value));
  *outHSize = value & 0xFFF;
  *outVSize = (value >> 16) & 0xFFF;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_DWP_SetScaling
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DWP_SetScaling(esDeviceHandle inDevice, uint16 inHOffset,
                                     uint16 inVOffset, uint16 inHSize,
                                     uint16 inVSize) {
  uint32 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inHOffset > 4056) inHOffset = 4056;
  if (inVOffset > 3040) inVOffset = 3040;
  if (inHSize > 4056) inHSize = 4056;
  if (inVSize > 3040) inVSize = 3040;

  value = (((uint32)inHOffset) & 0xFFF) + ((((uint32)inVOffset) & 0xFFF) << 16);
  ES_API_ERROR_EXIT(esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR,
                                          DWP_AP_VC_HOFFSET, value));
  value = (inHSize & 0xFFF) + ((inVSize & 0xFFF) << 16);
  return esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR, DWP_AP_VC_HSIZE,
                               value);
}

// -----------------------------------------------------------------------------
//  esIMX500_DWP_GetPPFLevel
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DWP_GetPPFLevel(esDeviceHandle inDevice, uint8 *outHLevel,
                                      uint8 *outVLevel) {
  uint32 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                         DWP_AP_PPF_HLEVEL, &value));
  *outHLevel = value & 0xFF;
  *outVLevel = (value >> 16) & 0xFF;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_DWP_SetPPFLevel
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DWP_SetPPFLevel(esDeviceHandle inDevice, uint8 inHLevel,
                                      uint8 inVLevel) {
  uint32 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  value = (uint32)inHLevel + (((uint32)inVLevel) << 16);
  return esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR, DWP_AP_PPF_HLEVEL,
                               value);
}

// -----------------------------------------------------------------------------
//  esIMX500_DWP_GetMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DWP_GetMode(esDeviceHandle inDevice, uint8 *outMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DWP_AP_CPOINT_MODE,
                            outMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_DWP_SetMode
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DWP_SetMode(esDeviceHandle inDevice, uint8 inMode) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DWP_AP_CPOINT_MODE,
                             inMode);
}

// -----------------------------------------------------------------------------
//  esIMX500_DWP_GetOptValue
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DWP_GetOptValue(esDeviceHandle inDevice,
                                      uint8 *outOptValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DWP_OPT_VALUE,
                            outOptValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_DWP_SetOptValue
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DWP_SetOptValue(esDeviceHandle inDevice,
                                      uint8 inOptValue) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DWP_OPT_VALUE,
                             inOptValue);
}

// -----------------------------------------------------------------------------
//  esIMX500_DWP_UpdateControlPoints
// -----------------------------------------------------------------------------
/**
 * \b esIMX500_DWP_UpdateControlPoints updates control points of the DWP
 *
 * @param[in]     inDevice        Handle of the device
 * @param[in]     inData          Dewarp control points data
 * @param[in]     inDataSize      Size of the data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esIMX500_DWP_UpdateControlPoints(esDeviceHandle inDevice,
                                              void *inData, size_t inDataSize) {
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_GetNormalizationParameters
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LEV_GetNormalizationParameters(
    esDeviceHandle inDevice, uint8 inDNN, uint8 inCH, uint16 *outValue,
    uint8 *outShift, uint16 *outClipMax, uint16 *outClipMin) {
  uint16 offset;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  offset = 24 * inDNN + 8 * inCH;

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(
      i2cHandle, IMX500_I2C_ADDR, DNN0_INPUT_NORM_CH0 + offset, outValue));
  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       DNN0_INPUT_NORM_SHIFT_CH0 + offset,
                                       outShift));
  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         DNN0_INPUT_NORM_CLIP_MAX_CH0 + offset,
                                         outClipMax));
  return esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                              DNN0_INPUT_NORM_CLIP_MIN_CH0 + offset,
                              outClipMin);
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_SetNormalizationParameters
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LEV_SetNormalizationParameters(
    esDeviceHandle inDevice, uint8 inDNN, uint8 inCH, uint16 inValue,
    uint8 inShift, uint16 inClipMax, uint16 inClipMin) {
  uint16 offset;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  offset = 24 * inDNN + 8 * inCH;

  ES_API_ERROR_EXIT(esI2C_WriteRegister16(
      i2cHandle, IMX500_I2C_ADDR, DNN0_INPUT_NORM_CH0 + offset, inValue));
  ES_API_ERROR_EXIT(esI2C_WriteRegister(
      i2cHandle, IMX500_I2C_ADDR, DNN0_INPUT_NORM_SHIFT_CH0 + offset, inShift));
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DNN0_INPUT_NORM_CLIP_MAX_CH0 + offset,
                                          inClipMax));
  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                               DNN0_INPUT_NORM_CLIP_MIN_CH0 + offset,
                               inClipMin);
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_GetYCConversionFactors
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LEV_GetYCConversionFactors(esDeviceHandle inDevice,
                                                 uint32 *outFactors) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  for (int i = 0; i < ES_IMX500_ISP_PL_YCMTX_UINT32_NUM; i++) {
    ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                           LEV_PL_YCMTRX0_K01 + i * 4,
                                           &(outFactors[i])));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_SetYCConversionFactors
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LEV_SetYCConversionFactors(esDeviceHandle inDevice,
                                                 const uint32 *inFactors) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  for (int i = 0; i < ES_IMX500_ISP_PL_YCMTX_UINT32_NUM; i++) {
    ES_API_ERROR_EXIT(esI2C_WriteRegister32(
        i2cHandle, IMX500_I2C_ADDR, LEV_PL_YCMTRX0_K01 + i * 4, inFactors[i]));
  }

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_GetYCConversionYClipValues
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LEV_GetYCConversionYClipValues(esDeviceHandle inDevice,
                                                     int16 *outYClipMin,
                                                     int16 *outYClipMax) {
  uint32 value;
  int16 min, max;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                         LEV_PL_YCMTRX_Y_CLIP, &value));

  min = value & 0x1FF;
  max = (value >> 16) & 0x1FF;

  if ((min & 0x100) != 0) min |= 0xFE00;
  if ((max & 0x100) != 0) max |= 0xFE00;

  *outYClipMin = min;
  *outYClipMax = max;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_SetYCConversionYClipValues
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LEV_SetYCConversionYClipValues(esDeviceHandle inDevice,
                                                     int16 inYClipMin,
                                                     int16 inYClipMax) {
  uint32 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inYClipMin > 255) inYClipMin = 255;
  if (inYClipMin < -256) inYClipMin = -256;
  //
  if (inYClipMax > 255) inYClipMax = 255;
  if (inYClipMax < -256) inYClipMax = -256;

  value = ((inYClipMax & 0x1FF) << 16) | (inYClipMin & 0x1FF);
  return esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR, LEV_PL_YCMTRX_Y_CLIP,
                               value);
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_GetYAdditionValue
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LEV_GetYAdditionValue(esDeviceHandle inDevice,
                                            int16 *outValue) {
  uint16 value;
  int16 v;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         LEV_PL_NORM_YP_YADD, &value));

  v = value & 0x1FF;
  if ((v & 0x100) != 0) v |= 0xFE00;

  *outValue = v;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_SetYAdditionValue
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LEV_SetYAdditionValue(esDeviceHandle inDevice,
                                            int16 inValue) {
  uint16 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inValue > 255) inValue = 255;
  if (inValue < -256) inValue = -256;

  value = inValue & 0x1FF;
  return esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, LEV_PL_NORM_YP_YADD,
                               value);
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_GetYClipValues
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LEV_GetYClipValues(esDeviceHandle inDevice,
                                         int16 *outYClipMin,
                                         int16 *outYClipMax) {
  uint32 value;
  int16 min, max;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                         LEV_PL_NORM_YP_CLIP, &value));

  min = value & 0x1FF;
  max = (value >> 16) & 0x1FF;

  if ((min & 0x100) != 0) min |= 0xFE00;
  if ((max & 0x100) != 0) max |= 0xFE00;

  *outYClipMin = min;
  *outYClipMax = max;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_SetYClipValues
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LEV_SetYClipValues(esDeviceHandle inDevice,
                                         int16 inYClipMin, int16 inYClipMax) {
  uint32 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  if (inYClipMin > 255) inYClipMin = 255;
  if (inYClipMin < -256) inYClipMin = -256;
  //
  if (inYClipMax > 255) inYClipMax = 255;
  if (inYClipMax < -256) inYClipMax = -256;

  value = ((inYClipMax & 0x1FF) << 16) | (inYClipMin & 0x1FF);
  return esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR, LEV_PL_NORM_YP_CLIP,
                               value);
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_GetYUVClipValues
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LEV_GetYUVClipValues(
    esDeviceHandle inDevice, uint8 inDNN, int16 *outYMClipMin,
    int16 *outYMClipMax, int16 *outCBClipMin, int16 *outCBClipMax,
    int16 *outCRClipMin, int16 *outCRClipMax) {
  uint16 offset;
  uint32 value;
  int16 min, max;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  offset = 12 * inDNN;

  ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                         DNN0_NORM_YM_CLIP + offset, &value));
  min = value & 0x1FF;
  max = (value >> 16) & 0x1FF;
  if ((min & 0x100) != 0) min |= 0xFE00;
  if ((max & 0x100) != 0) max |= 0xFE00;
  *outYMClipMin = min;
  *outYMClipMax = max;

  ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                         DNN0_NORM_CB_CLIP + offset, &value));
  min = value & 0x1FF;
  max = (value >> 16) & 0x1FF;
  if ((min & 0x100) != 0) min |= 0xFE00;
  if ((max & 0x100) != 0) max |= 0xFE00;
  *outCBClipMin = min;
  *outCBClipMax = max;

  ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR,
                                         DNN0_NORM_CR_CLIP + offset, &value));
  min = value & 0x1FF;
  max = (value >> 16) & 0x1FF;
  if ((min & 0x100) != 0) min |= 0xFE00;
  if ((max & 0x100) != 0) max |= 0xFE00;
  *outCRClipMin = min;
  *outCRClipMax = max;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_SetYUVClipValues
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_LEV_SetYUVClipValues(esDeviceHandle inDevice, uint8 inDNN,
                                           int16 inYMClipMin, int16 inYMClipMax,
                                           int16 inCBClipMin, int16 inCBClipMax,
                                           int16 inCRClipMin,
                                           int16 inCRClipMax) {
  uint16 offset;
  uint32 value;
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  offset = 12 * inDNN;

  if (inYMClipMin > 255) inYMClipMin = 255;
  if (inYMClipMin < -256) inYMClipMin = -256;
  //
  if (inYMClipMax > 255) inYMClipMax = 255;
  if (inYMClipMax < -256) inYMClipMax = -256;
  //
  value = ((inYMClipMax & 0x1FF) << 16) | (inYMClipMin & 0x1FF);
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DNN0_NORM_YM_CLIP + offset, value));

  if (inCBClipMin > 255) inCBClipMin = 255;
  if (inCBClipMin < -256) inCBClipMin = -256;
  //
  if (inCBClipMax > 255) inCBClipMax = 255;
  if (inCBClipMax < -256) inCBClipMax = -256;
  //
  value = ((inCBClipMax & 0x1FF) << 16) | (inCBClipMin & 0x1FF);
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DNN0_NORM_CB_CLIP + offset, value));

  if (inCRClipMin > 255) inCRClipMin = 255;
  if (inCRClipMin < -256) inCRClipMin = -256;
  //
  if (inCRClipMax > 255) inCRClipMax = 255;
  if (inCRClipMax < -256) inCRClipMax = -256;
  //
  value = ((inCRClipMax & 0x1FF) << 16) | (inCRClipMin & 0x1FF);
  ES_API_ERROR_EXIT(esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR,
                                          DNN0_NORM_CR_CLIP + offset, value));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_ROT_GetRotation
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_ROT_GetRotation(esDeviceHandle inDevice,
                                      uint8 *outAngle) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, ROT_ROTATION_ANGLE,
                            outAngle);
}

// -----------------------------------------------------------------------------
//  esIMX500_ROT_SetRotation
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_ROT_SetRotation(esDeviceHandle inDevice, uint8 inAngle) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, ROT_ROTATION_ANGLE,
                             inAngle);
}

// -----------------------------------------------------------------------------
//  esIMX500_GPH_GetParamHold
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GPH_GetParamHold(esDeviceHandle inDevice,
                                       uint8 *outHold) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, GRP_PARAM_HOLD,
                            outHold);
}

// -----------------------------------------------------------------------------
//  esIMX500_GPH_SetParamHold
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GPH_SetParamHold(esDeviceHandle inDevice, uint8 inHold) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, GRP_PARAM_HOLD,
                             inHold);
}

// -----------------------------------------------------------------------------
//  esIMX500_GPH_FW_GetSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GPH_FW_GetSetting(esDeviceHandle inDevice,
                                        uint8 *outSetting) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DD_SEL_GPH, outSetting);
}

// -----------------------------------------------------------------------------
//  esIMX500_GPH_FW_SetSetting
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GPH_FW_SetSetting(esDeviceHandle inDevice,
                                        uint8 inSetting) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DD_SEL_GPH, inSetting);
}

// -----------------------------------------------------------------------------
//  esIMX500_GPH_FW_GetParamHold
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GPH_FW_GetParamHold(esDeviceHandle inDevice,
                                          uint8 *outHold) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DD_GRP_PARAM_HOLD_PDH,
                            outHold);
}

// -----------------------------------------------------------------------------
//  esIMX500_GPH_FW_SetParamHold
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GPH_FW_SetParamHold(esDeviceHandle inDevice,
                                          uint8 inHold) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  return esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, DD_GRP_PARAM_HOLD_PDH,
                             inHold);
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_GetYCMTRXValues
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_GetYCMTRXValues(esDeviceHandle inDevice,
                                      ES_IMX500_YCMTRX inType,
                                      uint32 *outValue) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  uint16 addr;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  switch (inType) {
    case ES_IMX500_DNN0_YCMTRX0:
      addr = DNN_DNN0_YCMTRX0;
      break;
    case ES_IMX500_DNN0_YCMTRX1:
      addr = DNN_DNN0_YCMTRX1;
      break;
    case ES_IMX500_DNN0_YCMTRX2:
      addr = DNN_DNN0_YCMTRX2;
      break;
    case ES_IMX500_DNN0_YCMTRX3:
      addr = DNN_DNN0_YCMTRX3;
      break;
    case ES_IMX500_DNN0_YCMTRX4:
      addr = DNN_DNN0_YCMTRX4;
      break;
    case ES_IMX500_DNN0_YCMTRX5:
      addr = DNN_DNN0_YCMTRX5;
      break;
    case ES_IMX500_DNN0_YCMTRX_Y_CLIP:
      addr = DNN_DNN0_YCMTRX_Y_CLIP;
      break;
    case ES_IMX500_DNN0_YCMTRX_CB_CLIP:
      addr = DNN_DNN0_YCMTRX_CB_CLIP;
      break;
    case ES_IMX500_DNN0_YCMTRX_CR_CLIP:
      addr = DNN_DNN0_YCMTRX_CR_CLIP;
      break;
    case ES_IMX500_DNN0_NORM_YM_CLIP:
      addr = DNN_DNN0_NORM_YM_CLIP;
      break;
    case ES_IMX500_DNN0_NORM_CB_CLIP:
      addr = DNN_DNN0_NORM_CB_CLIP;
      break;
    case ES_IMX500_DNN0_NORM_CR_CLIP:
      addr = DNN_DNN0_NORM_CR_CLIP;
      break;
    default:
      return ES_INVALID_PARAM_ERROR;
      break;
  }

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR, addr, outValue));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_LEV_SetYCMTRXValues
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_SetYCMTRXValues(esDeviceHandle inDevice,
                                      ES_IMX500_YCMTRX inType, uint32 inValue) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;
  uint16 addr;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  switch (inType) {
    case ES_IMX500_DNN0_YCMTRX0:
      addr = DNN_DNN0_YCMTRX0;
      break;
    case ES_IMX500_DNN0_YCMTRX1:
      addr = DNN_DNN0_YCMTRX1;
      break;
    case ES_IMX500_DNN0_YCMTRX2:
      addr = DNN_DNN0_YCMTRX2;
      break;
    case ES_IMX500_DNN0_YCMTRX3:
      addr = DNN_DNN0_YCMTRX3;
      break;
    case ES_IMX500_DNN0_YCMTRX4:
      addr = DNN_DNN0_YCMTRX4;
      break;
    case ES_IMX500_DNN0_YCMTRX5:
      addr = DNN_DNN0_YCMTRX5;
      break;
    case ES_IMX500_DNN0_YCMTRX_Y_CLIP:
      addr = DNN_DNN0_YCMTRX_Y_CLIP;
      break;
    case ES_IMX500_DNN0_YCMTRX_CB_CLIP:
      addr = DNN_DNN0_YCMTRX_CB_CLIP;
      break;
    case ES_IMX500_DNN0_YCMTRX_CR_CLIP:
      addr = DNN_DNN0_YCMTRX_CR_CLIP;
      break;
    case ES_IMX500_DNN0_NORM_YM_CLIP:
      addr = DNN_DNN0_NORM_YM_CLIP;
      break;
    case ES_IMX500_DNN0_NORM_CB_CLIP:
      addr = DNN_DNN0_NORM_CB_CLIP;
      break;
    case ES_IMX500_DNN0_NORM_CR_CLIP:
      addr = DNN_DNN0_NORM_CR_CLIP;
      break;
    default:
      return ES_INVALID_PARAM_ERROR;
      break;
  }

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR, addr, inValue));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_DBG_AWB_AE_Print
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DBG_AWB_AE_Print(esDeviceHandle inDevice) {
  uint32 value32;
  uint16 value16;
  uint8 value8;
  char dbg_str[512];
  int dbg_str_pos;

  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);
  if (g_callbackFuncDebugI2C == NULL) {
    return ES_DEVICE_ERROR;
  }

  dbg_str_pos = snprintf(dbg_str, sizeof(dbg_str), "[I2C read register]");

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, 0x0005,
                                       &value8));  // Frame Count
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%02X,", 0x0005, value8);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, COARSE_INTEG_TIME,
                           &value16));  // CMNREG_02_coarse_integ_time
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%04X,", COARSE_INTEG_TIME, value16);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, ANA_GAIN_GLOBAL,
                           &value16));  // CMNREG_02_ana_gain_global
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%04X,", ANA_GAIN_GLOBAL, value16);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ANA_GAIN_C0,
                                         &value16));  // CMNREG_00_ana_gain_c0
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%04X,", ANA_GAIN_C0, value16);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ANA_GAIN_C1,
                                         &value16));  // CMNREG_00_ana_gain_c1
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%04X,", ANA_GAIN_C1, value16);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         DIG_GAIN_GR,
                                         &value16));  // CMNREG_02_dig_gain_gr
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%04X,", DIG_GAIN_GR, value16);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, DPGA_USE_GLOBAL_GAIN,
                         &value8));  // MSRREG_0F_dpga_use_global_gain
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%02X,", DPGA_USE_GLOBAL_GAIN, value8);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR,
                                       ISP_APOUT_PGA,
                                       &value8));  // ISP_APOUT_PGA_GAIN
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%02X,", ISP_APOUT_PGA, value8);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ISP_APOUT_WBGIN_R,
                                         &value16));  // ISP_APOUT_WBGAIN_R
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%04X,", ISP_APOUT_WBGIN_R, value16);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ISP_APOUT_WBGIN_GR,
                                         &value16));  // ISP_APOUT_WBGAIN_GR
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%04X,", ISP_APOUT_WBGIN_GR, value16);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ISP_APOUT_WBGIN_GB,
                                         &value16));  // ISP_APOUT_WBGAIN_GB
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%04X,", ISP_APOUT_WBGIN_GB, value16);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR,
                                         ISP_APOUT_WBGIN_B,
                                         &value16));  // ISP_APOUT_WBGAIN_B
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%04X,", ISP_APOUT_WBGIN_B, value16);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, 0xE880,
                                       &value8));  // AESTS
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%02X,", 0xE880, value8);

  ES_API_ERROR_EXIT(esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, 0xE8A2,
                                         &value16));  // INTMEAN
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%04X,", 0xE8A2, value16);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, 0xE89E,
                                       &value8));  // CYCLE
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%02X,", 0xE89E, value8);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, 0xE89F,
                                       &value8));  // FLCLESS
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%02X,", 0xE89F, value8);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, 0xE8A0,
                                       &value8));  // FLC_50Hz
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%02X,", 0xE8A0, value8);

  ES_API_ERROR_EXIT(esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, 0xE8A4,
                                       &value8));  // AWBSTS
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%02X,", 0xE8A4, value8);

  ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR, 0xEAF0,
                                         &value32));  // R_OPD
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%08X,", 0xEAF0, value32);

  ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR, 0xEAF4,
                                         &value32));  // G_OPD
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%08X,", 0xEAF4, value32);

  ES_API_ERROR_EXIT(esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR, 0xEAF8,
                                         &value32));  // B_OPD
  dbg_str_pos += snprintf(dbg_str + dbg_str_pos, sizeof(dbg_str) - dbg_str_pos,
                          "0x%04X=0x%08X", 0xEAF8, value32);

  g_callbackFuncDebugI2C(dbg_str);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_DBG_SetNotificationFunctionDLog
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DBG_SetNotificationFunctionDLog(void (*inFunc)(void *)) {
  g_callbackFuncDebugI2C = inFunc;

  return hal_IMX500_DBG_SetNotificationFunctionDLog(inFunc);
}

// -----------------------------------------------------------------------------
//  esIMX500_DBG_SetPrintI2C
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_DBG_SetPrintI2C(bool isDbg) {
  esI2C_DBG_SetPrintI2C(isDbg);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_ReadReg_8bit
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_ReadReg_8bit(esDeviceHandle inDevice, uint16 inRegAddr,
                                   uint8 *outValue8) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister(i2cHandle, IMX500_I2C_ADDR, inRegAddr, outValue8));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_ReadReg_16bit
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_ReadReg_16bit(esDeviceHandle inDevice, uint16 inRegAddr,
                                    uint16 *outValue16) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister16(i2cHandle, IMX500_I2C_ADDR, inRegAddr, outValue16));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_ReadReg_32bit
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_ReadReg_32bit(esDeviceHandle inDevice, uint16 inRegAddr,
                                    uint32 *outValue32) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_ReadRegister32(i2cHandle, IMX500_I2C_ADDR, inRegAddr, outValue32));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_WriteReg_8bit
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_WriteReg_8bit(esDeviceHandle inDevice, uint16 inRegAddr,
                                    uint8 outValue8) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, inRegAddr, outValue8));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_WriteReg_16bit
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_WriteReg_16bit(esDeviceHandle inDevice, uint16 inRegAddr,
                                     uint16 outValue16) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister16(i2cHandle, IMX500_I2C_ADDR, inRegAddr, outValue16));

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  esIMX500_WriteReg_32bit
// -----------------------------------------------------------------------------
ES_API_ERROR esIMX500_WriteReg_32bit(esDeviceHandle inDevice, uint16 inRegAddr,
                                     uint32 outValue32) {
  esI2C_Handle i2cHandle;
  HAL_IMX500_GET_I2C_HANDLE(inDevice, &i2cHandle);

  ES_API_ERROR_EXIT(
      esI2C_WriteRegister32(i2cHandle, IMX500_I2C_ADDR, inRegAddr, outValue32));

  return ES_SUCCESS;
}
