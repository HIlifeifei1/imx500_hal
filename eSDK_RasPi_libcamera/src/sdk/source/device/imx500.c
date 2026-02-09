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
#include "imx500.h"

#include <stdio.h>

#include "device/es_imx500.h"
#include "es_i2c.h"
#include "es_spi.h"
#include "hal_device.h"

// Macros ----------------------------------------------------------------------
#define IMX500_SPI_MAX_TRANSFER_UNIT (1024 * 1024)

// Functions -------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  esiIMX500_Command
// -----------------------------------------------------------------------------
ES_API_ERROR esiIMX500_Command(esDeviceHandle inDevice, const void *inImage,
                               size_t inImageSize, uint32 inFlashAddr,
                               uint8 inCMD, uint8 inTransCMD, uint8 inUpdateCMD,
                               uint8 inLoadMode, uint8 inImageType,
                               uint8 inPreWsitStatus, uint8 inPostWsitStatus,
                               uint32 inWaitTimeout) {
  int index;
  HAL_DEVICE_CHECK_IMX500_HANDLE(inDevice, &index);

  esI2C_Handle i2cHandle;
  ES_API_ERROR result;

  result = hal_DeviceGetI2C_Handle(index, &i2cHandle, 0);
  HANDLE_ES_API_ERROR(result);

  uint8 reply_sts_cnt = 0x00;
  size_t divNum       = 0;

  result = esiIMX500_CommandBegin(i2cHandle, inImageSize, inFlashAddr, inCMD,
                                  inTransCMD, inUpdateCMD, inLoadMode,
                                  inImageType, &reply_sts_cnt, &divNum);
  HANDLE_ES_API_ERROR(result);

  if (inImageSize != 0) {
    const uint8 *bufPtr = (const uint8 *)inImage;
    esSPI_Handle spiHandle;

    result = esiIMX500_CoomandSPI_Start(index, i2cHandle, &reply_sts_cnt,
                                        inPreWsitStatus);
    HANDLE_ES_API_ERROR(result);

    result = hal_DeviceGetSPI_Handle(index, &spiHandle, 0);
    HANDLE_ES_API_ERROR(result);

    for (int i = 0; i < (divNum + 1); i++) {
      result = esiIMX500_CoomandSPI_Wait(i2cHandle, inWaitTimeout);
      HANDLE_ES_API_ERROR(result);

      size_t transSize;
      if (inImageSize > IMX500_SPI_MAX_TRANSFER_UNIT) {
        transSize = IMX500_SPI_MAX_TRANSFER_UNIT;
        inImageSize -= IMX500_SPI_MAX_TRANSFER_UNIT;
      } else {
        transSize = inImageSize;
      }
      result = esSPI_Write(spiHandle, &transSize, bufPtr);
      HANDLE_ES_API_ERROR(result);
      bufPtr += IMX500_SPI_MAX_TRANSFER_UNIT;
    }
  }

  return esiIMX500_CommandEnd(i2cHandle, reply_sts_cnt, inPostWsitStatus,
                              inWaitTimeout);
}

// -----------------------------------------------------------------------------
//  esiIMX500_CommandBegin
// -----------------------------------------------------------------------------
ES_API_ERROR esiIMX500_CommandBegin(esI2C_Handle inI2C_Handle,
                                    size_t inImageSize, uint32 inFlashAddr,
                                    uint8 inCMD, uint8 inTransCMD,
                                    uint8 inUpdateCMD, uint8 inLoadMode,
                                    uint8 inImageType, uint8 *outReply_sts_cnt,
                                    size_t *outImageDivNum) {
  ES_API_ERROR result;

  *outReply_sts_cnt = 0x00;
  result = esI2C_ReadRegister(inI2C_Handle, IMX500_I2C_ADDR, DD_REF_STS_REG,
                              outReply_sts_cnt);
  if (result != ES_SUCCESS) return result;

  esI2C_RegisterData table[] = {
      {DD_LOAD_MODE, 0x00},   //  0: DD_LOAD_MODE            : 0 = from AP
      {DD_IMAGE_TYPE, 0x00},  //  1: DD_IMAGE_TYPE           : 0 = Loader FW
      {DD_DOWNLOAD_DIV_NUM, 0x00},  //  2: DD_DOWNLOAD_DIV_NUM     : 0 = No Div

      {DD_DOWNLOAD_FILE_SIZE + 0,
       0x00},  //  3: DD_DOWNLOAD_FILE_SIZE   : [31:24]
      {DD_DOWNLOAD_FILE_SIZE + 1,
       0x00},  //  4: DD_DOWNLOAD_FILE_SIZE   : [23:16]
      {DD_DOWNLOAD_FILE_SIZE + 2,
       0x00},  //  5: DD_DOWNLOAD_FILE_SIZE   : [15: 8]
      {DD_DOWNLOAD_FILE_SIZE + 3,
       0x00},  //  6: DD_DOWNLOAD_FILE_SIZE   : [ 7: 0]

      {DD_FLASH_ADDR + 0, 0x00},  //  7: DD_FLASH_ADDR           : [31:24]
      {DD_FLASH_ADDR + 1, 0x00},  //  8: DD_FLASH_ADDR           : [23:16]
      {DD_FLASH_ADDR + 2, 0x00},  //  9: DD_FLASH_ADDR           : [15: 8]
      {DD_FLASH_ADDR + 3, 0x00},  // 10: DD_FLASH_ADDR           : [ 7: 0]

      {DD_ST_TRANS_CMD,
       0x00},  // 11: DD_ST_TRANS_CMD         : 0 = SW Standby [Loader FW]
      {DD_UPDATE_CMD, 0x00},  // 12: DD_UPDATE_CMD           :
      {DD_CMD_INT, 0x00},  // 13: DD_CMD_INT              : 0 = DD_ST_TRANS_CMD
      {0x00, ES_I2C_REG_DATA_TABLE_EOT}};

  // Set parameters to the table
  *outImageDivNum = 0;
  if (inImageSize != 0) {
    if ((inImageSize % IMX500_SPI_MAX_TRANSFER_UNIT) == 0)
      *outImageDivNum = inImageSize / IMX500_SPI_MAX_TRANSFER_UNIT - 1;
    else
      *outImageDivNum = inImageSize / IMX500_SPI_MAX_TRANSFER_UNIT;
    if (*outImageDivNum > 255) return ES_INVALID_PARAM_ERROR;
  }

  table[0].data = inLoadMode;
  table[1].data = inImageType;
  table[2].data = *outImageDivNum;

  table[11].data = inTransCMD;
  table[12].data = inUpdateCMD;
  table[13].data = inCMD;

  table[3].data = ((inImageSize >> 24) & 0xFF);
  table[4].data = ((inImageSize >> 16) & 0xFF);
  table[5].data = ((inImageSize >> 8) & 0xFF);
  table[6].data = ((inImageSize >> 0) & 0xFF);

  table[7].data  = ((inFlashAddr >> 24) & 0xFF);
  table[8].data  = ((inFlashAddr >> 16) & 0xFF);
  table[9].data  = ((inFlashAddr >> 8) & 0xFF);
  table[10].data = ((inFlashAddr >> 0) & 0xFF);

  return esI2C_WriteRegisterTable(inI2C_Handle, IMX500_I2C_ADDR, table);
}

// -----------------------------------------------------------------------------
//  esiIMX500_CoomandSPI_Start
// -----------------------------------------------------------------------------
ES_API_ERROR esiIMX500_CoomandSPI_Start(int inIndex, esI2C_Handle inI2C_Handle,
                                        uint8 *ioReply_sts_cnt,
                                        uint8 inWsitStatus) {
  ES_API_ERROR result;

  // Check : DD_REF_STS_REG (0xD010) -> CMD_REPLY_STS_CNT changed
  (*ioReply_sts_cnt)++;
  result = esI2C_WaitRegister(inI2C_Handle, IMX500_I2C_ADDR, DD_REF_STS_REG,
                              *ioReply_sts_cnt, 5000, 0);
  HANDLE_ES_API_ERROR(result);

  // Check : DD_CMD_REPLY_STS (0xD014) -> inWsitStatus
  result = esI2C_WaitRegister(inI2C_Handle, IMX500_I2C_ADDR, DD_CMD_REPLY_STS,
                              inWsitStatus, 5000, 0);
  HANDLE_ES_API_ERROR(result);

  return hal_DeviceSetSPIMode(inIndex, false);
}

// -----------------------------------------------------------------------------
//  esiIMX500_CoomandSPI_Wait
// -----------------------------------------------------------------------------
ES_API_ERROR esiIMX500_CoomandSPI_Wait(esI2C_Handle inI2C_Handle,
                                       uint32 inWaitTimeout) {
  return esI2C_WaitRegister(inI2C_Handle, IMX500_I2C_ADDR, DD_DOWNLOAD_STS,
                            DD_DS__DOWNLOAD_READY, inWaitTimeout, 0);
}

// -----------------------------------------------------------------------------
//  esiIMX500_CommandUpdateCancel
// -----------------------------------------------------------------------------
ES_API_ERROR esiIMX500_CommandUpdateCancel(esI2C_Handle inI2C_Handle,
                                           uint8 inReply_sts_cnt,
                                           uint32 inWaitTimeout) {
  ES_API_ERROR result;

  // Cancel : DD_UPDATE_CANCEL (0xD016) -> 0x01 (DD_UC__CANCEL)
  result = esI2C_WriteRegister(inI2C_Handle, IMX500_I2C_ADDR, DD_UPDATE_CANCEL,
                               DD_UC__CANCEL);
  HANDLE_ES_API_ERROR(result);

  // Check : DD_REF_STS_REG (0xD010) -> CMD_REPLY_STS_CNT changed
  inReply_sts_cnt++;
  result = esI2C_WaitRegister(inI2C_Handle, IMX500_I2C_ADDR, DD_REF_STS_REG,
                              inReply_sts_cnt, inWaitTimeout, 0);
  HANDLE_ES_API_ERROR(result);

  // Check : DD_CMD_REPLY_STS (0xD014) -> DD_CRS__UPDATE_CANCEL_DONE
  result = esI2C_WaitRegister(inI2C_Handle, IMX500_I2C_ADDR, DD_CMD_REPLY_STS,
                              DD_CRS__UPDATE_CANCEL_DONE, 5000, 0);
  HANDLE_ES_API_ERROR(result);

  // Cancel : DD_UPDATE_CANCEL (0xD016) -> 0x00 (DD_UC__NOT_CANCEL)
  return esI2C_WriteRegister(inI2C_Handle, IMX500_I2C_ADDR, DD_UPDATE_CANCEL,
                             DD_UC__NOT_CANCEL);
}

// -----------------------------------------------------------------------------
//  esiIMX500_CommandEnd
// -----------------------------------------------------------------------------
ES_API_ERROR esiIMX500_CommandEnd(esI2C_Handle inI2C_Handle,
                                  uint8 inReply_sts_cnt, uint8 inWsitStatus,
                                  uint32 inWaitTimeout) {
  ES_API_ERROR result;

  // Check : DD_REF_STS_REG (0xD010) -> CMD_REPLY_STS_CNT changed
  inReply_sts_cnt++;
  result = esI2C_WaitRegister(inI2C_Handle, IMX500_I2C_ADDR, DD_REF_STS_REG,
                              inReply_sts_cnt, inWaitTimeout, 0);
  HANDLE_ES_API_ERROR(result);

  // Check : DD_CMD_REPLY_STS (0xD014) -> State transition done (0x01)
  return esI2C_WaitRegister(inI2C_Handle, IMX500_I2C_ADDR, DD_CMD_REPLY_STS,
                            inWsitStatus, 5000, 0);
}

// -----------------------------------------------------------------------------
//  esiIMX500_GetIVTPXCK
// -----------------------------------------------------------------------------
ES_API_ERROR esiIMX500_GetIVTPXCK(int inIndex, esI2C_Handle inI2C_Handle,
                                  uint32 *outIVTPXCK) {
  ES_API_ERROR result;
  uint8 ivtPrepllckDiv;
  uint16 ivtPllMpy;
  uint8 ivtSyckDiv, ivtPxckDiv;

  result = esI2C_ReadRegister(inI2C_Handle, IMX500_I2C_ADDR, IVT_PREPLLCK_DIV,
                              &ivtPrepllckDiv);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister16(inI2C_Handle, IMX500_I2C_ADDR, IVT_PLL_MPY,
                                &ivtPllMpy);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister(inI2C_Handle, IMX500_I2C_ADDR, IVT_SYCK_DIV,
                              &ivtSyckDiv);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_ReadRegister(inI2C_Handle, IMX500_I2C_ADDR, IVT_PXCK_DIV,
                              &ivtPxckDiv);
  HANDLE_ES_API_ERROR(result);

  if (ivtPrepllckDiv == 0 || ivtPllMpy == 0 || ivtSyckDiv == 0 ||
      ivtPxckDiv == 0)
    return ES_INTERNAL_ERROR;

  uint32 v;
  result = hal_IMX500_GetINCK(inIndex, &v);
  HANDLE_ES_API_ERROR(result);

  v           = v / (uint32)ivtPrepllckDiv * (uint32)ivtPllMpy;
  v           = v / ((uint32)ivtSyckDiv * (uint32)ivtPxckDiv);
  *outIVTPXCK = v;

  return ES_SUCCESS;
}

// Globals ---------------------------------------------------------------------
const esI2C_RegisterData gIMX500_sensor_init_table[] = {
    // The following are undocumented, but necessary initializations
    {DPC2D_ZAF_MIX_CMP_EN_M06, 0x01},
    {PDAF_CTRL1_M0E + 0, 0x00},
    {PDAF_CTRL1_M0E + 1, 0x01},
    {PDAF_CTRL1_M0E + 2, 0x01},
    {PDAF_CTRL1_M0E + 3, 0x00},
    {PDAF_CTRL2_M0E + 0, 0x01},
    {PDAF_CTRL2_M0E + 1, 0x01},
    {PDAF_CTRL2_M0E + 2, 0x01},
    {PDAF_CTRL2_M0E + 3, 0x00},
    {CIT_MARGIN_CU00, 0x16},
    {RG_DPC2DS_TOGGLE_HBLK_NUM_DUB + 0, 0x00},
    {RG_DPC2DS_TOGGLE_HBLK_NUM_DUB + 1, 0x00},
    {RG_PSTSCL_HBLK_CLK_GATE_EN_DUB, 0x00},
    {CKN_DUMMY, 0x01},
    {LEV_PL_GAIN_VALUE, 0x20},  // <- For ES2 setting
    {0x00, ES_I2C_REG_DATA_TABLE_EOT}};

// Default color Correction Matrix Values (ES_IMX500_ISP_LMTX_VAL_NUM=6)
const uint16 gDefaultLMTX[ES_IMX500_ISP_LMTX_VAL_NUM] = {
    0x03B5, 0x0009, 0x03E0, 0x0018, 0x0003, 0x0399,
};

// Default Gamma Correction Values (ES_IMX500_ISP_GMC_UINT32_NUM=66)
const uint32 gDefaultGammaCorrection[ES_IMX500_ISP_GMC_UINT32_NUM] = {
    // G_KNOT_R000 (43 not points)
    0x00010000, 0x00030002, 0x00050004, 0x00070006, 0x000A0008, 0x000E000C,
    0x00180010, 0x0026001F, 0x0034002D, 0x0047003A, 0x005D0052, 0x007A0067,
    0x0098008A, 0x00AF00A4, 0x00C000B8, 0x00CD00C7, 0x00D700D3, 0x00E200DC,
    0x00EC00E8, 0x00F400F0, 0x00FB00F8,
    0x000000FE,  // Caution: the last one is a bit tricky

    // G_KNOT_G000 (43 not points)
    0x00010000, 0x00030002, 0x00050004, 0x00070006, 0x000A0008, 0x000E000C,
    0x00180010, 0x0026001F, 0x0034002D, 0x0047003A, 0x005D0052, 0x007A0067,
    0x0098008A, 0x00AF00A4, 0x00C000B8, 0x00CD00C7, 0x00D700D3, 0x00E200DC,
    0x00EC00E8, 0x00F400F0, 0x00FB00F8,
    0x000000FE,  // Caution: the last one is a bit tricky

    // G_KNOT_B000 (43 not points)
    0x00010000, 0x00030002, 0x00050004, 0x00070006, 0x000A0008, 0x000E000C,
    0x00180010, 0x0026001F, 0x0034002D, 0x0047003A, 0x005D0052, 0x007A0067,
    0x0098008A, 0x00AF00A4, 0x00C000B8, 0x00CD00C7, 0x00D700D3, 0x00E200DC,
    0x00EC00E8, 0x00F400F0, 0x00FB00F8,
    0x000000FE  // Caution: the last one is a bit tricky
};

// Default Y-Gamma Correction (ES_IMX500_ISP_YGAMMA_UINT32_NUM = 5)
const uint32 gDefaultYGamma[ES_IMX500_ISP_YGAMMA_UINT32_NUM] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

// Saturation Adjustment (ES_IMX500_ISP_HUE_UINT32_NUM = 6)
const uint32 gHueGainCoef[ES_IMX500_ISP_HUE_UINT32_NUM] = {
    0x52525252, 0x00000000, 0x00000000, 0x44444444, 0x00000000, 0x00000000};

// Shading Correction Knot Point Data (ES_IMX500_ISP_LSCKNOT_NUM = 192)
// LENS : AC12435MM
const uint16 gLscKnotR[ES_IMX500_ISP_LSCKNOT_NUM] = {
    0x02FA, 0x021F, 0x01B4, 0x017C, 0x015C, 0x014D, 0x0147, 0x0144, 0x0145,
    0x0148, 0x0150, 0x0162, 0x0187, 0x01C7, 0x0241, 0x0340, 0x0246, 0x01BD,
    0x0178, 0x0154, 0x0144, 0x013A, 0x0134, 0x0131, 0x0131, 0x0135, 0x013D,
    0x0148, 0x015C, 0x0185, 0x01D4, 0x0273, 0x01E7, 0x0188, 0x0157, 0x0143,
    0x0135, 0x012A, 0x0123, 0x011F, 0x0120, 0x0124, 0x012C, 0x0138, 0x0147,
    0x0160, 0x0199, 0x0208, 0x01B3, 0x0169, 0x0148, 0x0137, 0x0128, 0x011D,
    0x0115, 0x0111, 0x0112, 0x0116, 0x011F, 0x012C, 0x013C, 0x014E, 0x0176,
    0x01CC, 0x0196, 0x0159, 0x0140, 0x012F, 0x0120, 0x0113, 0x010B, 0x0107,
    0x0108, 0x010C, 0x0115, 0x0123, 0x0133, 0x0146, 0x0164, 0x01AB, 0x0188,
    0x0152, 0x013C, 0x012A, 0x011A, 0x010E, 0x0105, 0x0101, 0x0101, 0x0107,
    0x0110, 0x011E, 0x012E, 0x0140, 0x015A, 0x019A, 0x0185, 0x0150, 0x013B,
    0x0129, 0x0119, 0x010D, 0x0104, 0x0100, 0x0101, 0x0107, 0x010F, 0x011C,
    0x012D, 0x013F, 0x0159, 0x0198, 0x018D, 0x0153, 0x013C, 0x012B, 0x011C,
    0x0110, 0x0107, 0x0104, 0x0104, 0x0109, 0x0112, 0x011F, 0x012F, 0x0141,
    0x015C, 0x01A0, 0x01A4, 0x0160, 0x0143, 0x0132, 0x0123, 0x0118, 0x010F,
    0x010C, 0x010C, 0x0111, 0x0119, 0x0126, 0x0135, 0x0147, 0x016A, 0x01B9,
    0x01CD, 0x0177, 0x014E, 0x013C, 0x012E, 0x0123, 0x011C, 0x0118, 0x0118,
    0x011D, 0x0125, 0x0131, 0x013F, 0x0154, 0x0185, 0x01E7, 0x0217, 0x01A1,
    0x0165, 0x0149, 0x013C, 0x0132, 0x012B, 0x0127, 0x0128, 0x012B, 0x0133,
    0x013E, 0x014D, 0x016F, 0x01B2, 0x023A, 0x029D, 0x01EB, 0x0193, 0x0164,
    0x014D, 0x0143, 0x013C, 0x013A, 0x013A, 0x013D, 0x0144, 0x0151, 0x016C,
    0x01A1, 0x0204, 0x02D2,
};

const uint16 gLscKnotGR[ES_IMX500_ISP_LSCKNOT_NUM] = {
    0x02A5, 0x01EC, 0x0192, 0x0164, 0x014B, 0x0140, 0x013B, 0x0139, 0x013A,
    0x013C, 0x0142, 0x014F, 0x016E, 0x01A3, 0x020C, 0x02EB, 0x020D, 0x019A,
    0x0161, 0x0144, 0x0139, 0x0131, 0x012C, 0x012A, 0x012A, 0x012D, 0x0133,
    0x013B, 0x014A, 0x016C, 0x01AF, 0x0238, 0x01BC, 0x016E, 0x0147, 0x0137,
    0x012D, 0x0124, 0x011E, 0x011B, 0x011B, 0x011F, 0x0126, 0x012F, 0x013B,
    0x014E, 0x017C, 0x01DB, 0x0190, 0x0155, 0x013B, 0x012E, 0x0122, 0x0119,
    0x0112, 0x010F, 0x0110, 0x0114, 0x011B, 0x0125, 0x0132, 0x0140, 0x0160,
    0x01A8, 0x0179, 0x0148, 0x0136, 0x0128, 0x011B, 0x0111, 0x010A, 0x0106,
    0x0107, 0x010B, 0x0113, 0x011E, 0x012B, 0x013A, 0x0151, 0x018C, 0x016E,
    0x0143, 0x0132, 0x0124, 0x0117, 0x010C, 0x0105, 0x0101, 0x0102, 0x0106,
    0x010E, 0x011A, 0x0127, 0x0136, 0x014A, 0x017F, 0x016B, 0x0141, 0x0131,
    0x0123, 0x0116, 0x010B, 0x0103, 0x0100, 0x0101, 0x0106, 0x010E, 0x0119,
    0x0126, 0x0135, 0x0148, 0x017D, 0x0172, 0x0144, 0x0132, 0x0125, 0x0118,
    0x010E, 0x0106, 0x0103, 0x0104, 0x0108, 0x0110, 0x011B, 0x0128, 0x0136,
    0x014B, 0x0184, 0x0184, 0x014D, 0x0137, 0x012A, 0x011E, 0x0114, 0x010D,
    0x010A, 0x010B, 0x010F, 0x0117, 0x0121, 0x012D, 0x013A, 0x0156, 0x0198,
    0x01A5, 0x015F, 0x013F, 0x0132, 0x0127, 0x011E, 0x0117, 0x0114, 0x0115,
    0x0119, 0x0120, 0x0129, 0x0135, 0x0144, 0x016C, 0x01BF, 0x01E2, 0x0181,
    0x0151, 0x013B, 0x0132, 0x012A, 0x0124, 0x0122, 0x0122, 0x0125, 0x012B,
    0x0134, 0x013F, 0x015A, 0x0192, 0x0206, 0x0253, 0x01BF, 0x0176, 0x0151,
    0x013F, 0x0138, 0x0133, 0x0131, 0x0131, 0x0134, 0x0139, 0x0143, 0x0158,
    0x0184, 0x01D8, 0x0289,
};

const uint16 gLscKnotGB[ES_IMX500_ISP_LSCKNOT_NUM] = {
    0x02A4, 0x01EA, 0x0190, 0x0161, 0x0148, 0x013D, 0x0138, 0x0136, 0x0136,
    0x0139, 0x013E, 0x014B, 0x016A, 0x019E, 0x0206, 0x02E3, 0x020C, 0x0199,
    0x0160, 0x0143, 0x0137, 0x012F, 0x012A, 0x0127, 0x0127, 0x012B, 0x0131,
    0x0139, 0x0147, 0x0169, 0x01AB, 0x0233, 0x01BD, 0x016D, 0x0146, 0x0136,
    0x012B, 0x0123, 0x011C, 0x0119, 0x0119, 0x011D, 0x0124, 0x012D, 0x0139,
    0x014C, 0x017A, 0x01D8, 0x0192, 0x0155, 0x013B, 0x012E, 0x0122, 0x0118,
    0x0111, 0x010E, 0x010E, 0x0112, 0x011A, 0x0124, 0x0130, 0x013E, 0x015E,
    0x01A6, 0x017B, 0x0149, 0x0136, 0x0128, 0x011B, 0x0110, 0x0109, 0x0106,
    0x0106, 0x010A, 0x0112, 0x011D, 0x012A, 0x0139, 0x0151, 0x018C, 0x0170,
    0x0144, 0x0133, 0x0124, 0x0117, 0x010C, 0x0104, 0x0101, 0x0101, 0x0106,
    0x010E, 0x011A, 0x0127, 0x0136, 0x014A, 0x017F, 0x016E, 0x0143, 0x0132,
    0x0124, 0x0116, 0x010B, 0x0104, 0x0100, 0x0101, 0x0106, 0x010D, 0x0119,
    0x0126, 0x0135, 0x0149, 0x017D, 0x0175, 0x0146, 0x0134, 0x0126, 0x0119,
    0x010E, 0x0107, 0x0104, 0x0104, 0x0108, 0x0110, 0x011B, 0x0128, 0x0136,
    0x014C, 0x0185, 0x0187, 0x014F, 0x0139, 0x012B, 0x011F, 0x0115, 0x010E,
    0x010B, 0x010B, 0x010F, 0x0117, 0x0121, 0x012D, 0x013B, 0x0157, 0x0199,
    0x01A9, 0x0162, 0x0141, 0x0133, 0x0128, 0x011F, 0x0118, 0x0115, 0x0116,
    0x0119, 0x0120, 0x012A, 0x0135, 0x0145, 0x016D, 0x01C1, 0x01E7, 0x0184,
    0x0153, 0x013D, 0x0133, 0x012B, 0x0125, 0x0122, 0x0123, 0x0126, 0x012C,
    0x0135, 0x0140, 0x015B, 0x0193, 0x0207, 0x0258, 0x01C2, 0x0179, 0x0153,
    0x0141, 0x0139, 0x0134, 0x0132, 0x0132, 0x0134, 0x013A, 0x0143, 0x0159,
    0x0185, 0x01DA, 0x028B,
};

const uint16 gLscKnotB[ES_IMX500_ISP_LSCKNOT_NUM] = {
    0x027F, 0x01D3, 0x0181, 0x0157, 0x0140, 0x0137, 0x0133, 0x0131, 0x0132,
    0x0134, 0x0139, 0x0144, 0x015F, 0x0190, 0x01F2, 0x02C2, 0x01F6, 0x018A,
    0x0157, 0x013D, 0x0133, 0x012C, 0x0127, 0x0125, 0x0126, 0x0128, 0x012E,
    0x0135, 0x0143, 0x0161, 0x019E, 0x021E, 0x01AD, 0x0163, 0x0140, 0x0132,
    0x0129, 0x0120, 0x011B, 0x0118, 0x0118, 0x011C, 0x0122, 0x012B, 0x0135,
    0x0146, 0x0170, 0x01C8, 0x0185, 0x014D, 0x0137, 0x012B, 0x0120, 0x0116,
    0x0110, 0x010D, 0x010E, 0x0112, 0x0119, 0x0122, 0x012E, 0x013B, 0x0157,
    0x019A, 0x0170, 0x0143, 0x0132, 0x0125, 0x0119, 0x010F, 0x0108, 0x0105,
    0x0106, 0x010A, 0x0111, 0x011C, 0x0129, 0x0136, 0x014B, 0x0181, 0x0166,
    0x013E, 0x012F, 0x0122, 0x0115, 0x010B, 0x0104, 0x0101, 0x0101, 0x0106,
    0x010D, 0x0119, 0x0125, 0x0133, 0x0144, 0x0175, 0x0164, 0x013D, 0x012F,
    0x0121, 0x0115, 0x010A, 0x0103, 0x0100, 0x0101, 0x0106, 0x010D, 0x0118,
    0x0125, 0x0132, 0x0144, 0x0174, 0x016B, 0x0140, 0x0130, 0x0123, 0x0117,
    0x010D, 0x0106, 0x0103, 0x0104, 0x0108, 0x010F, 0x011A, 0x0127, 0x0134,
    0x0147, 0x017A, 0x017D, 0x0148, 0x0135, 0x0129, 0x011D, 0x0114, 0x010D,
    0x010A, 0x010B, 0x010E, 0x0116, 0x0120, 0x012B, 0x0138, 0x0150, 0x018D,
    0x019C, 0x015A, 0x013C, 0x0130, 0x0126, 0x011D, 0x0117, 0x0114, 0x0114,
    0x0118, 0x011F, 0x0128, 0x0133, 0x0140, 0x0165, 0x01B2, 0x01D6, 0x0179,
    0x014D, 0x0139, 0x0130, 0x0129, 0x0123, 0x0121, 0x0121, 0x0124, 0x012A,
    0x0132, 0x013C, 0x0154, 0x0188, 0x01F5, 0x0241, 0x01B4, 0x0170, 0x014D,
    0x013D, 0x0136, 0x0131, 0x012F, 0x0130, 0x0132, 0x0137, 0x013F, 0x0153,
    0x017B, 0x01CA, 0x0271,
};

const esFramerateSetting gFramerateSettings[ES_FRAMERATE_TYPE_MAX] = {
    /*lineLengthPck	lineLengthInck	frmLineLen	fllLshift	dnnMaxRunTime
       integTime	*/
    {17900, 578, 4680, 0, 67, 4658},     // ES_FRAMERATE_TYPE_FULL_999
    {17900, 578, 46812, 0, 968, 46790},  // ES_FRAMERATE_TYPE_FULL_99
    {9400, 304, 4456, 0, 17, 4434},      // ES_FRAMERATE_TYPE_CROP_1998
    {9397, 304, 5944, 0, 33, 5922},      // ES_FRAMERATE_TYPE_CROP_1498
    {9403, 304, 7128, 0, 47, 7106},      // ES_FRAMERATE_TYPE_CROP_1248
    {9400, 304, 8912, 0, 67, 8890},      // ES_FRAMERATE_TYPE_CROP_999
    {9400, 304, 44574, 1, 968, 44552},   // ES_FRAMERATE_TYPE_CROP_99
    {9400, 304, 4456, 0, 17, 4434},      // ES_FRAMERATE_TYPE_SCALE_1998
    {9397, 304, 5944, 0, 33, 5922},      // ES_FRAMERATE_TYPE_SCALE_1498
    {9403, 304, 7128, 0, 47, 7106},      // ES_FRAMERATE_TYPE_SCALE_1248
    {9400, 304, 8912, 0, 67, 8890},      // ES_FRAMERATE_TYPE_SCALE_999
    {9400, 304, 44574, 1, 968, 44552},   // ES_FRAMERATE_TYPE_SCALE_99
    {9398, 304, 2972, 0, 0, 2950},       // ES_FRAMERATE_TYPE_BINNING_2997
    {9403, 304, 3564, 0, 7, 3542},       // ES_FRAMERATE_TYPE_BINNING_2497
    {9400, 304, 4456, 0, 17, 4434},      // ES_FRAMERATE_TYPE_BINNING_1998
    {9397, 304, 5944, 0, 33, 5922},      // ES_FRAMERATE_TYPE_BINNING_1498
    {9403, 304, 7128, 0, 47, 7106},      // ES_FRAMERATE_TYPE_BINNING_1248
    {9400, 304, 8912, 0, 67, 8890},      // ES_FRAMERATE_TYPE_BINNING_999
    {9400, 304, 44574, 1, 968, 44552},   // ES_FRAMERATE_TYPE_BINNING_99
    {9400, 304, 4456, 0, 17, 4434},      // ES_FRAMERATE_TYPE_SCALE_CROP_1998
    {9397, 304, 5944, 0, 33, 5922},      // ES_FRAMERATE_TYPE_SCALE_CROP_1498
    {9403, 304, 7128, 0, 47, 7106},      // ES_FRAMERATE_TYPE_SCALE_CROP_1248
    {9400, 304, 8912, 0, 67, 8890},      // ES_FRAMERATE_TYPE_SCALE_CROP_999
    {9400, 304, 44574, 1, 968, 44552}    // ES_FRAMERATE_TYPE_SCALE_CROP_99
};
