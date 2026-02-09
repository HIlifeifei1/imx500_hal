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
#include "hal_device.h"

#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <thread>

#include "../../device/imx500.h"
#include "device/es_imx500.h"
#include "es_i2c.h"
#include "es_spi.h"
#include "hal_esdk.h"
#include "hal_globals.h"
#include "hal_module.h"
#include "log.h"
#ifdef HAL_USE_LIBCAMERA
#include "libcamera_helper.h"
#endif

// Macros ----------------------------------------------------------------------
#define HAL_DEVICE_HANDLE_KEY0   ((HAL_DEVICE_HANDLE_KEY << 4) + 0)
#define HAL_DEVICE_HANDLE_KEY1   ((HAL_DEVICE_HANDLE_KEY << 4) + 1)
#define HAL_TYPE2A_FPGA_I2C_ADDR 0x40

// Typedefs --------------------------------------------------------------------
typedef struct {
  uint32 openCount;
  bool is_powered;
  esModuleHandle moduleHandle;
  esI2C_Handle i2cHandle;
  esSPI_Handle spiHandle;
  int commandData;
  uint32 inck_freq;
  bool imageOnlyMode;
  int (*callbackFunc)(void *);
  void *callbackUserData;
  bool threadLoop;
  std::thread *thread;
} esDeviceHandleState;

// Global Variables ------------------------------------------------------------
const uint32 gDeviceHandles[HAL_DEVICE_HANDLE_NUM] = {HAL_DEVICE_HANDLE_KEY0};
esDeviceHandleState gDeviceStates[HAL_DEVICE_HANDLE_NUM] = {
    {0, false, NULL, NULL, NULL, 0, 0}};
const char *gDeviceName = "imx500";

// Local functions -------------------------------------------------------------
#ifdef ESDK_RASPI
ES_API_ERROR hal_raspi_cm4_gpio_Open();
ES_API_ERROR hal_raspi_cm4_gpio_SetValue(int inPWEN, int inXCLR);
ES_API_ERROR hal_raspi_cm4_gpio_Close();
//
ES_API_ERROR hal_IMX500_raspi_i2c_WDT_SetNotificationFunction(
    int inIndex, int (*inFunc)(void *), void *inUserData);
void hal_IMX500_raspi_i2c_wdt_thread(int inIndex);
//
ES_API_ERROR hal_IMX500_raspi_gpio_WDT_SetNotificationFunction(
    int inIndex, int (*inFunc)(void *), void *inUserData);
void hal_IMX500_raspi_gpio_wdt_thread(int inIndex);
ES_API_ERROR hal_IMX500_raspi_gpio_WDT_Close();
#endif

// Functions -------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  hal_DeviceOpen
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceOpen(esModuleHandle inModule, int inDeviceIndex,
                            int *outIndex) {
  HAL_DEVICE_CHECK_INDEX_RANGE(inDeviceIndex);
  ES_API_ERROR result;

  if (gDeviceStates[inDeviceIndex].openCount != 0) {
    gDeviceStates[inDeviceIndex].openCount++;
    *outIndex = inDeviceIndex;
    return ES_RESULT_HANDLE_ALREADY_OPENED;
  }
  gDeviceStates[inDeviceIndex].openCount = 1;

  esI2C_Handle i2cHandle;
  result = esI2C_Open(&i2cHandle, inModule, 0);
  if (result != ES_SUCCESS && result != ES_RESULT_HANDLE_ALREADY_OPENED)
    return result;

#if defined(ESDK_RASPI) && (!defined(HAL_USE_LIBCAMERA))
  if (gSDKParams.platform_type == ES_RASPI_LUCID_CM4) {
    result = hal_raspi_cm4_gpio_Open();
    if (result != ES_SUCCESS) return result;
  }
#endif

  gDeviceStates[inDeviceIndex].is_powered       = false;
  gDeviceStates[inDeviceIndex].moduleHandle     = inModule;
  gDeviceStates[inDeviceIndex].i2cHandle        = i2cHandle;
  gDeviceStates[inDeviceIndex].spiHandle        = NULL;
  gDeviceStates[inDeviceIndex].commandData      = -1;
  gDeviceStates[inDeviceIndex].inck_freq        = 27000000;  // 27MHz is default
  gDeviceStates[inDeviceIndex].imageOnlyMode    = false;
  gDeviceStates[inDeviceIndex].callbackFunc     = NULL;
  gDeviceStates[inDeviceIndex].callbackUserData = NULL;
  gDeviceStates[inDeviceIndex].threadLoop       = false;
  gDeviceStates[inDeviceIndex].thread           = NULL;
  *outIndex                                     = inDeviceIndex;

  esDeviceHandle deviceHandle;
  HAL_DEVICE_GET_HANDLE((&deviceHandle), *outIndex);
  return hal_ModuleAddDeviceHandle(inModule, deviceHandle);
}

// -----------------------------------------------------------------------------
//  hal_DeviceClose
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceClose(int inIndex) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  if (gDeviceStates[inIndex].openCount == 0) return ES_INVALID_PARAM_ERROR;

  if (gDeviceStates[inIndex].openCount != 1) {
    gDeviceStates[inIndex].openCount--;
    return ES_SUCCESS;
  }

  // Terminate the WDT thread first
  gDeviceStates[inIndex].threadLoop = false;
  if (gDeviceStates[inIndex].thread != NULL) {
    gDeviceStates[inIndex].thread->join();
    delete gDeviceStates[inIndex].thread;
    gDeviceStates[inIndex].thread = NULL;
#ifdef ESDK_RASPI
    if (gSDKParams.platform_type != ES_RASPI_LUCID_TYPE2A)
      hal_IMX500_raspi_gpio_WDT_Close();
#endif
  }
  gDeviceStates[inIndex].callbackFunc     = NULL;
  gDeviceStates[inIndex].callbackUserData = NULL;

  hal_DeviceSetPowerState(inIndex, ES_POWER_OFF);
  esI2C_Close(gDeviceStates[inIndex].i2cHandle);
  if (gDeviceStates[inIndex].spiHandle != NULL)
    esSPI_Close(gDeviceStates[inIndex].spiHandle);

#if defined(ESDK_RASPI) && (!defined(HAL_USE_LIBCAMERA))
  if (gSDKParams.platform_type == ES_RASPI_LUCID_CM4)
    hal_raspi_cm4_gpio_Close();
#endif

  esModuleHandle moduleHandle = gDeviceStates[inIndex].moduleHandle;
  esDeviceHandle deviceHandle;
  HAL_DEVICE_GET_HANDLE((&deviceHandle), inIndex);

  gDeviceStates[inIndex].openCount     = 0;
  gDeviceStates[inIndex].is_powered    = false;
  gDeviceStates[inIndex].moduleHandle  = NULL;
  gDeviceStates[inIndex].i2cHandle     = NULL;
  gDeviceStates[inIndex].spiHandle     = NULL;
  gDeviceStates[inIndex].imageOnlyMode = false;
  gDeviceStates[inIndex].commandData   = -1;
  gDeviceStates[inIndex].inck_freq     = 0;

  return hal_ModuleRemoveDeviceHandle(moduleHandle, deviceHandle);
}

// -----------------------------------------------------------------------------
//  hal_DeviceGetID
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceGetID(esModuleHandle inModule, int inDeviceIndex,
                             uint32 *outID) {
  HAL_DEVICE_CHECK_INDEX_RANGE(inDeviceIndex);

  *outID = 0;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceGetType
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceGetType(esModuleHandle inModule, int inDeviceIndex,
                               ES_DEVICE_TYPE *outType) {
  HAL_DEVICE_CHECK_INDEX_RANGE(inDeviceIndex);

  *outType = ES_DEVICE_TYPE_IMAGE_SENSOR;

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceGetName
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceGetName(esModuleHandle inModule, int inDeviceIndex,
                               size_t *ioBufSize, char *outBuf) {
  HAL_DEVICE_CHECK_INDEX_RANGE(inDeviceIndex);

  size_t len = strlen(gDeviceName) + 1;
  if (outBuf == NULL) {
    *ioBufSize = len;
    return ES_SUCCESS;
  }
  if (*ioBufSize < len) return ES_INVALID_PARAM_ERROR;

  memcpy(outBuf, gDeviceName, len);

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceIsOpened
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceIsOpened(int inIndex) {
  HAL_DEVICE_CHECK_INDEX_RANGE(inIndex);

  if (gDeviceStates[inIndex].openCount == 0) return ES_INVALID_PARAM_ERROR;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceGetModuleHandle
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceGetModuleHandle(int inIndex, esModuleHandle *outModule) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  *outModule = gDeviceStates[inIndex].moduleHandle;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceGetI2C_Handle
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceGetI2C_Handle(int inIndex, esI2C_Handle *outI2C,
                                     int inI2C_Index) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  if (inI2C_Index != 0) return ES_INVALID_PARAM_ERROR;

  *outI2C = gDeviceStates[inIndex].i2cHandle;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceGetSPI_Handle
// -----------------------------------------------------------------------------

ES_API_ERROR hal_DeviceGetSPI_Handle(int inIndex, esSPI_Handle *outSPI,
                                     int inSPI_Index) {
  if (gDeviceStates[inIndex].spiHandle == NULL) {
    esSPI_Handle spiHandle;
    ES_API_ERROR result;
    result = esSPI_Open(&spiHandle, gDeviceStates[inIndex].moduleHandle, 0);
    if (result != ES_SUCCESS) return result;
    gDeviceStates[inIndex].spiHandle = spiHandle;
  }

  *outSPI = gDeviceStates[inIndex].spiHandle;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceGetCommandData
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceGetCommandData(int inIndex, int *outCommandData) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  *outCommandData = gDeviceStates[inIndex].commandData;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceSetCommandData
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceSetCommandData(int inIndex, int inCommandData) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  gDeviceStates[inIndex].commandData = inCommandData;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceGetPowerState
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceGetPowerState(int inIndex, ES_POWER_STATE *outState) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  if (gDeviceStates[inIndex].is_powered == true)
    *outState = ES_POWER_ON;
  else
    *outState = ES_POWER_OFF;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceSetPowerState
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceSetPowerState(int inIndex, ES_POWER_STATE inState) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex)
  if (inState != ES_POWER_OFF && inState != ES_POWER_ON)
    return ES_INVALID_PARAM_ERROR;

  esI2C_Handle i2cHandle = gDeviceStates[inIndex].i2cHandle;

  if (gSDKParams.platform_type == ES_RASPI_LUCID_TYPE2A ||
      gSDKParams.platform_type == ES_RASPI_LUCID_TYPE2A_GPIO) {
    if (inState == ES_POWER_ON) {
      // TODO : Cleanup this section
      esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0005,
                          0x00);  // LED off
      esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0004,
                          0x00);  // Power off
      esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0005,
                          0x01);  // LED RED
      esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0004,
                          0x01);  // Power on
      esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0004,
                          0x03);  // Power on + Clock out + XCLR
      esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0004,
                          0x07);  // Power on + Clock out
      if (gSDKParams.platform_type == ES_RASPI_LUCID_TYPE2A)
        esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0005,
                            0x12);  // LED Green and UART1 out
      else
        esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0005,
                            0x1C);  // LED Blue, SPI-S redirect and UART1 out
      gDeviceStates[inIndex].is_powered = true;
    }

    if (inState == ES_POWER_OFF) {
      esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0004,
                          0x00);  // Power off
      esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0005,
                          0x00);  // LED off
      gDeviceStates[inIndex].is_powered = false;
    }

    return ES_SUCCESS;
  }

#ifdef HAL_USE_LIBCAMERA
  if (gSDKParams.platform_type == ES_RASPI_LUCID_CM4) {
    if (inState == ES_POWER_ON) {
      gHAL_libcameraHelper.set_power(
          false);  // To make it sure that we start from the power off state
      if (gHAL_libcameraHelper.set_power(true) == false)
        return ES_INTERNAL_ERROR;
    }
    if (inState == ES_POWER_OFF)
      if (gHAL_libcameraHelper.set_power(false) == false)
        return ES_INTERNAL_ERROR;

    return ES_SUCCESS;
  }
#endif

#if defined(ESDK_RASPI) && (!defined(HAL_USE_LIBCAMERA))
  if (gSDKParams.platform_type == ES_RASPI_LUCID_CM4) {
    ES_API_ERROR result;

    if (inState == ES_POWER_ON) {
      result = hal_raspi_cm4_gpio_SetValue(0, 0);
      if (result != ES_SUCCESS) return result;
      result = hal_raspi_cm4_gpio_SetValue(1, 0);
      if (result != ES_SUCCESS) return result;
      result = hal_raspi_cm4_gpio_SetValue(1, 1);
      if (result != ES_SUCCESS) return result;
    }
    if (inState == ES_POWER_OFF) return hal_raspi_cm4_gpio_SetValue(0, 0);

    return ES_SUCCESS;
  }
#endif

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceSetSPIMode
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceSetSPIMode(int inIndex, bool isMaster) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex)

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_DeviceReset
// -----------------------------------------------------------------------------
ES_API_ERROR hal_DeviceReset(int inIndex) { return ES_SUCCESS; }

// -----------------------------------------------------------------------------
//  hal_IMX500_Init
// -----------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_Init(int inIndex, uint32 inINCK) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  if (inINCK == 0) inINCK = gDeviceStates[inIndex].inck_freq;

  // I2C Access to initialize IMX500
  esI2C_RegisterData table[] = {{IVT_PREPLLCK_DIV, 0x00},  // 0:
                                {IVT_PLL_MPY, 0x00},       // 1:
                                {IVT_PLL_MPY_LOW, 0x00},   // 2:
                                {IOP_PREPLLCK_DIV, 0x00},  // 3:
                                {IOP_PLL_MPY, 0x00},       // 4:
                                {IOP_PLL_MPY_LOW, 0x00},   // 5:
                                {EXCK_FREQ, 0x00},         // 6:
                                {EXCK_FREQ_LOW, 0x00},     // 7:
                                {0x00, ES_I2C_REG_DATA_TABLE_EOT}};

  switch (inINCK) {
    case 12000000:
      table[0].data = 1;     // IVT_PREPLLCK_DIV
      table[1].data = 0x00;  // IVT_PLL_MPY
      table[2].data = 175;   // IVT_PLL_MPY_LOW
      table[3].data = 1;     // IOP_PREPLLCK_DIV
      table[4].data = 0x00;  // IOP_PLL_MPY
      table[5].data = 175;   // IOP_PLL_MPY_LOW
      table[6].data = 12;    // EXCK_FREQ      (Integer)
      table[7].data = 0;     // EXCK_FREQ_LOW  (Decimal)
      break;
    case 13500000:
      table[0].data = 1;     // IVT_PREPLLCK_DIV
      table[1].data = 0x00;  // IVT_PLL_MPY
      table[2].data = 155;   // IVT_PLL_MPY_LOW
      table[3].data = 1;     // IOP_PREPLLCK_DIV
      table[4].data = 0x00;  // IOP_PLL_MPY
      table[5].data = 155;   // IOP_PLL_MPY_LOW
      table[6].data = 13;    // EXCK_FREQ      (Integer)
      table[7].data = 5;     // EXCK_FREQ_LOW  (Decimal) // TODO : need to ask
      break;
    case 18000000:
      table[0].data = 1;     // IVT_PREPLLCK_DIV
      table[1].data = 0x00;  // IVT_PLL_MPY
      table[2].data = 116;   // IVT_PLL_MPY_LOW
      table[3].data = 1;     // IOP_PREPLLCK_DIV
      table[4].data = 0x00;  // IOP_PLL_MPY
      table[5].data = 116;   // IOP_PLL_MPY_LOW
      table[6].data = 18;    // EXCK_FREQ      (Integer)
      table[7].data = 0;     // EXCK_FREQ_LOW  (Decimal)
      break;
    case 24000000:
      table[0].data = 2;     // IVT_PREPLLCK_DIV
      table[1].data = 0x00;  // IVT_PLL_MPY
      table[2].data = 175;   // IVT_PLL_MPY_LOW
      table[3].data = 2;     // IOP_PREPLLCK_DIV
      table[4].data = 0x00;  // IOP_PLL_MPY
      table[5].data = 175;   // IOP_PLL_MPY_LOW
      table[6].data = 24;    // EXCK_FREQ      (Integer)
      table[7].data = 0;     // EXCK_FREQ_LOW  (Decimal)
      break;
    case 27000000:
      // MIPI 1GHz
      table[0].data = 2;     // IVT_PREPLLCK_DIV
      table[1].data = 0x00;  // IVT_PLL_MPY
      table[2].data = 155;   // IVT_PLL_MPY_LOW
      table[3].data = 2;     // IOP_PREPLLCK_DIV
      table[4].data = 0x00;  // IOP_PLL_MPY
      table[5].data = 0x4A;  // IOP_PLL_MPY_LOW
      table[6].data = 27;    // EXCK_FREQ      (Integer)
      table[7].data = 0;     // EXCK_FREQ_LOW  (Decimal)
      break;
    default:
      return ES_INVALID_PARAM_ERROR;
  }
  gDeviceStates[inIndex].inck_freq = inINCK;

  esDeviceHandle deviceHandle;
  HAL_DEVICE_GET_HANDLE((&deviceHandle), inIndex);

  esI2C_Handle i2cHandle = gDeviceStates[inIndex].i2cHandle;
  ES_API_ERROR result;

  result = esDeviceSetPowerState(deviceHandle, ES_POWER_ON);
  HANDLE_ES_API_ERROR(result);
  hal_esdk_wait(500);

  result = esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, SW_RESET, 0x01);
  HANDLE_ES_API_ERROR(result);
  hal_esdk_wait(500);

  // NOTE: We need to set this register here before setting the PLL registers
  bool value;
  if (gDeviceStates[inIndex].imageOnlyMode == false)
    value = 0x00;  // OFF
  else
    value = 0x01;  // ON
  result =
      esI2C_WriteRegister(i2cHandle, IMX500_I2C_ADDR, IMAGING_ONLY_MODE, value);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_WriteRegisterTable(i2cHandle, IMX500_I2C_ADDR, table);
  HANDLE_ES_API_ERROR(result);
  hal_esdk_wait(500);

  result = esIMX500_SetFlashType(deviceHandle, 2);
  HANDLE_ES_API_ERROR(result);

  result = esI2C_WriteRegisterTable(i2cHandle, IMX500_I2C_ADDR,
                                    gIMX500_sensor_init_table);
  return result;
}

// -----------------------------------------------------------------------------
//  hal_IMX500_ISP_Init
// -----------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_ISP_Init(int inIndex, ES_IMX500_ISP_SETTING inSetting) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  esDeviceHandle deviceHandle;
  HAL_DEVICE_GET_HANDLE((&deviceHandle), inIndex);

  // Resoultion (FPS) related settings
  uint8 outEnable;
  uint16 outMaxRunTime;

  // Decode inSetting
  ES_FRAMERATE_TYPE framerateType;
  ES_API_ERROR_EXIT(
      esIMX500_GetPowerSaveSettings(deviceHandle, &outEnable, &outMaxRunTime));
  switch (inSetting) {
    case ES_IMX500_ISP_SETTING_DEFAULT:
    case ES_IMX500_ISP_SETTING_FULL_RES:
    case ES_IMX500_ISP_SETTING_FULL_RES_IMG_ONLY:
      // MIPI 1GHz(10fps)
      framerateType = ES_FRAMERATE_TYPE_FULL_999;
      break;
    case ES_IMX500_ISP_SETTING_2_BINNING:
    case ES_IMX500_ISP_SETTING_2_BINNING_IMG_ONLY:
      // MIPI 1GHz(30fps)
      framerateType = ES_FRAMERATE_TYPE_BINNING_2997;
      break;
    case ES_IMX500_ISP_SETTING_SCALING:
    case ES_IMX500_ISP_SETTING_SCALING_IMG_ONLY:
      framerateType = ES_FRAMERATE_TYPE_SCALE_1998;
      break;
    case ES_IMX500_ISP_SETTING_CROP:
    case ES_IMX500_ISP_SETTING_CROP_IMG_ONLY:
      // MIPI 1GHz(20fps)
      framerateType = ES_FRAMERATE_TYPE_CROP_1998;
      break;
    case ES_IMX500_ISP_SETTING_SCALING_CROP:
    case ES_IMX500_ISP_SETTING_SCALING_CROP_IMG_ONLY:
      framerateType = ES_FRAMERATE_TYPE_SCALE_CROP_1998;
      break;
    default:
      return ES_INVALID_PARAM_ERROR;
  }
  ES_API_ERROR_EXIT(esIMX500_SetLineLengthPCK(
      deviceHandle, gFramerateSettings[framerateType].lineLengthPck));
  ES_API_ERROR_EXIT(esIMX500_SetLineLengthINCK(
      deviceHandle, gFramerateSettings[framerateType].lineLengthInck));
  ES_API_ERROR_EXIT(esIMX500_SetFrameLengthLines(
      deviceHandle, gFramerateSettings[framerateType].frmLineLen,
      gFramerateSettings[framerateType].fllLshift));
  ES_API_ERROR_EXIT(esIMX500_SetPowerSaveSettings(
      deviceHandle, outEnable,
      gFramerateSettings[framerateType].dnnMaxRunTime));

  // MIPI related settings(1GHz)
  ES_API_ERROR_EXIT(esIMX500_MIPI_SetOutputDataRate(deviceHandle, 0x07CE0000));
  ES_API_ERROR_EXIT(esIMX500_MIPI_SetLaneNumber(deviceHandle, 2));

#ifdef HAL_USE_LIBCAMERA
  ES_API_ERROR_EXIT(
      esIMX500_MIPI_SetSensorEmbeddedDataMode(deviceHandle, true));
#else
  ES_API_ERROR_EXIT(
      esIMX500_MIPI_SetSensorEmbeddedDataMode(deviceHandle, false));
#endif

  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_IMX500_GetImagingOnlyMode
// -----------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_GetImagingOnlyMode(int inIndex, bool *outEnable) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex)

  *outEnable = gDeviceStates[inIndex].imageOnlyMode;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_IMX500_SetImagingOnlyMode
// -----------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_SetImagingOnlyMode(int inIndex, bool inEnable) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  gDeviceStates[inIndex].imageOnlyMode = inEnable;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_IMX500_SetINCK
// -----------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_SetINCK(int inIndex, uint32 inINCK) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  if (inINCK < 12000000)  // Below 12MHz
    return ES_INVALID_PARAM_ERROR;
  if (inINCK > 27000000)  // Higher than 27MHz
    return ES_INVALID_PARAM_ERROR;

  gDeviceStates[inIndex].inck_freq = inINCK;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_IMX500_GetINCK
// -----------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_GetINCK(int inIndex, uint32 *outINCK) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  *outINCK = gDeviceStates[inIndex].inck_freq;
  return ES_SUCCESS;
}

// -----------------------------------------------------------------------------
//  hal_IMX500_WDT_SetNotificationFunction
// -----------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_WDT_SetNotificationFunction(int inIndex,
                                                    int (*inFunc)(void *),
                                                    void *inUserData) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

#ifdef ESDK_RASPI
  // Stop the existing thread
  if (gDeviceStates[inIndex].thread != NULL) {
    gDeviceStates[inIndex].threadLoop = false;
    gDeviceStates[inIndex].thread->join();
    delete gDeviceStates[inIndex].thread;
    gDeviceStates[inIndex].thread           = NULL;
    gDeviceStates[inIndex].callbackFunc     = NULL;
    gDeviceStates[inIndex].callbackUserData = NULL;
  }
  if (inFunc == NULL) return ES_SUCCESS;

  if (gSDKParams.platform_type == ES_RASPI_LUCID_TYPE2A)
    return hal_IMX500_raspi_i2c_WDT_SetNotificationFunction(inIndex, inFunc,
                                                            inUserData);

  return hal_IMX500_raspi_gpio_WDT_SetNotificationFunction(inIndex, inFunc,
                                                           inUserData);
#else
  return ES_NOT_SUPPORTED;
#endif
}

// -----------------------------------------------------------------------------
//  hal_IMX500_SPI_M_SetDivTransferSettings
// -----------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_SPI_M_SetDivTransferSettings(int inIndex,
                                                     uint32 inTransMaxSize,
                                                     uint8 inResumeSkipCount) {
  return ES_SUCCESS;
  // return ES_NOT_SUPPORTED;
}

// -----------------------------------------------------------------------------
//  hal_IMX500_SPI_M_GetReadTimeout
// -----------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_SPI_M_GetReadTimeout(int inIndex, int *outReadTimeout) {
  return ES_NOT_SUPPORTED;
}

// -----------------------------------------------------------------------------
//  hal_IMX500_SPI_M_SetReadTimeout
// -----------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_SPI_M_SetReadTimeout(int inIndex, int inReadTimeout) {
  return ES_NOT_SUPPORTED;
}

#ifdef HAL_USE_LIBCAMERA
// ---------------------------------------------------------------------------
//  hal_IMX500_libcamera_SetEmbeddedLineHeight
// ---------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_libcamera_SetEmbeddedLineHeight(int32 inHeight) {
  if (gHAL_libcameraHelper.set_EMB_IMG_HEIGHT(inHeight) == false)
    return ES_INTERNAL_ERROR;
  return ES_SUCCESS;
}
#endif

#ifdef ESDK_RASPI
// ---------------------------------------------------------------------------
//  hal_IMX500_raspi_i2c_WDT_SetNotificationFunction
// ---------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_raspi_i2c_WDT_SetNotificationFunction(
    int inIndex, int (*inFunc)(void *), void *inUserData) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  gDeviceStates[inIndex].callbackFunc     = inFunc;
  gDeviceStates[inIndex].callbackUserData = inUserData;
  gDeviceStates[inIndex].threadLoop       = true;
  gDeviceStates[inIndex].thread =
      new std::thread(hal_IMX500_raspi_i2c_wdt_thread, inIndex);

  return ES_SUCCESS;
}

// ---------------------------------------------------------------------------
//  hal_IMX500_raspi_i2c_wdt_thread
// ---------------------------------------------------------------------------
void hal_IMX500_raspi_i2c_wdt_thread(int inIndex) {
  esI2C_Handle i2cHandle = gDeviceStates[inIndex].i2cHandle;
  ES_API_ERROR result;
  uint8 reg;
  unsigned int led_count = 0;

  // Polling wait
  while (gDeviceStates[inIndex].threadLoop) {
    // Read status register
    result =
        esI2C_ReadRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0006, &reg);
    if (result != ES_SUCCESS) {
      HAL_LOG_ERROR("esI2C_ReadRegister() failed");
      return;
    }
    //
    if ((reg & 0x08) != 0)
      if (gDeviceStates[inIndex].callbackFunc(
              gDeviceStates[inIndex].callbackUserData) != 0)
        break;
    //
    if (led_count % 2 == 0)
      esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0005,
                          0x12);  // LED Green and UART1 out
    else
      esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0005,
                          0x13);  // LED Red + Green and UART1 out
    led_count++;
    sleep(1);
  }

  esI2C_WriteRegister(i2cHandle, HAL_TYPE2A_FPGA_I2C_ADDR, 0x0005,
                      0x12);  // LED Green and UART1 out
}

// Macros for GPIO -----------------------------------------------------------
#define HAL_IMX500_GPIO_EXPORT   "/sys/class/gpio/export"
#define HAL_IMX500_GPIO_UNEXPORT "/sys/class/gpio/unexport"
//
#define HAL_CM4_PWEN_GPIO_PORT          "6"
#define HAL_CM4_PWEN_GPIO_PORT_SIZE     1
#define HAL_CM4_PWEN_GPIO_DIRECTION     "/sys/class/gpio/gpio6/direction"
#define HAL_CM4_PWEN_GPIO_PORT_DIR      "out"
#define HAL_CM4_PWEN_GPIO_PORT_DIR_SIZE 3
#define HAL_CM4_PWEN_GPIO_VALUE         "/sys/class/gpio/gpio26/value"
#define HAL_CM4_PWEN_GPIO_VALUE_SIZE    1
//
#define HAL_CM4_XCLR_GPIO_PORT          "12"
#define HAL_CM4_XCLR_GPIO_PORT_SIZE     2
#define HAL_CM4_XCLR_GPIO_DIRECTION     "/sys/class/gpio/gpio12/direction"
#define HAL_CM4_XCLR_GPIO_PORT_DIR      "out"
#define HAL_CM4_XCLR_GPIO_PORT_DIR_SIZE 3
#define HAL_CM4_XCLR_GPIO_VALUE         "/sys/class/gpio/gpio12/value"
#define HAL_CM4_XCLR_GPIO_VALUE_SIZE    1
//
#define HAL_IMX500_WDT_GPIO_PORT           "126"
#define HAL_IMX500_WDT_GPIO_PORT_SIZE      3
#define HAL_IMX500_WDT_GPIO_DIRECTION      "/sys/class/gpio/gpio126/direction"
#define HAL_IMX500_WDT_GPIO_PORT_DIR       "in"
#define HAL_IMX500_WDT_GPIO_PORT_DIR_SIZE  2
#define HAL_IMX500_WDT_GPIO_EDGE           "/sys/class/gpio/gpio126/edge"
#define HAL_IMX500_WDT_GPIO_PORT_EDGE      "rising"  // rising, falling, both
#define HAL_IMX500_WDT_GPIO_PORT_EDGE_SIZE 6
#define HAL_IMX500_WDT_GPIO_VALUE          "/sys/class/gpio/gpio126/value"

// ---------------------------------------------------------------------------
//  hal_raspi_cm4_gpio_Open
// ---------------------------------------------------------------------------
ES_API_ERROR hal_raspi_cm4_gpio_Open() {
  int i, fd, result;

  // Unexport first to increase robustness just in case
  fd = open(HAL_IMX500_GPIO_UNEXPORT, O_WRONLY);
  if (fd > 0) {
    write(fd, HAL_CM4_PWEN_GPIO_PORT, HAL_CM4_PWEN_GPIO_PORT_SIZE);
    write(fd, HAL_CM4_XCLR_GPIO_PORT, HAL_CM4_XCLR_GPIO_PORT_SIZE);
    close(fd);
  }

  // Enable gpio26/25
  fd = open(HAL_IMX500_GPIO_EXPORT, O_WRONLY);
  if (fd < 0) return ES_OS_ERROR;
  result = write(fd, HAL_CM4_PWEN_GPIO_PORT, HAL_CM4_PWEN_GPIO_PORT_SIZE);
  if (result != HAL_CM4_PWEN_GPIO_PORT_SIZE)
    result = 0;
  else
    result = write(fd, HAL_CM4_XCLR_GPIO_PORT, HAL_CM4_XCLR_GPIO_PORT_SIZE);
  close(fd);
  if (result != HAL_CM4_XCLR_GPIO_PORT_SIZE) return ES_OS_ERROR;

  // Set gpio26/25 as output
  // We need to retry the following several times if fails
  // It looks that creating the node or applying the permission
  // takes time.... (not good behavior...)
  for (i = 0; i < 5; i++) {
    fd = open(HAL_CM4_PWEN_GPIO_DIRECTION, O_WRONLY);
    if (fd > 0) break;
    sleep(1);
  }
  if (i == 5) return ES_OS_ERROR;
  result =
      write(fd, HAL_CM4_PWEN_GPIO_PORT_DIR, HAL_CM4_PWEN_GPIO_PORT_DIR_SIZE);
  close(fd);
  if (result != HAL_CM4_PWEN_GPIO_PORT_DIR_SIZE) return ES_OS_ERROR;

  for (i = 0; i < 5; i++) {
    fd = open(HAL_CM4_XCLR_GPIO_DIRECTION, O_WRONLY);
    if (fd > 0) break;
    sleep(1);
  }
  if (i == 5) return ES_OS_ERROR;
  result =
      write(fd, HAL_CM4_XCLR_GPIO_PORT_DIR, HAL_CM4_XCLR_GPIO_PORT_DIR_SIZE);
  close(fd);
  if (result != HAL_CM4_XCLR_GPIO_PORT_DIR_SIZE) return ES_OS_ERROR;

  return ES_SUCCESS;
}

// ---------------------------------------------------------------------------
//  hal_raspi_cm4_gpio_SetValue
// ---------------------------------------------------------------------------
ES_API_ERROR hal_raspi_cm4_gpio_SetValue(int inPWEN, int inXCLR) {
  int fd, result;

  fd = open(HAL_CM4_PWEN_GPIO_VALUE, O_WRONLY);
  if (fd < 0) return ES_OS_ERROR;
  if (inPWEN == 0)
    result = write(fd, "0", HAL_CM4_PWEN_GPIO_VALUE_SIZE);
  else
    result = write(fd, "1", HAL_CM4_PWEN_GPIO_VALUE_SIZE);
  close(fd);
  if (result != HAL_CM4_PWEN_GPIO_VALUE_SIZE) return ES_OS_ERROR;

  fd = open(HAL_CM4_XCLR_GPIO_VALUE, O_WRONLY);
  if (fd < 0) return ES_OS_ERROR;
  if (inXCLR == 0)
    result = write(fd, "0", HAL_CM4_XCLR_GPIO_VALUE_SIZE);
  else
    result = write(fd, "1", HAL_CM4_XCLR_GPIO_VALUE_SIZE);
  close(fd);
  if (result != HAL_CM4_XCLR_GPIO_VALUE_SIZE) return ES_OS_ERROR;

  return ES_SUCCESS;
}

// ---------------------------------------------------------------------------
//  hal_raspi_cm4_gpio_Close
// ---------------------------------------------------------------------------
ES_API_ERROR hal_raspi_cm4_gpio_Close() {
  int fd, result;

  // Unexport
  fd = open(HAL_IMX500_GPIO_UNEXPORT, O_WRONLY);
  if (fd > 0) {
    write(fd, HAL_CM4_PWEN_GPIO_PORT, HAL_CM4_PWEN_GPIO_PORT_SIZE);
    write(fd, HAL_CM4_XCLR_GPIO_PORT, HAL_CM4_XCLR_GPIO_PORT_SIZE);
    close(fd);
  }

  return ES_SUCCESS;
}

// ---------------------------------------------------------------------------
//  hal_IMX500_raspi_gpio_WDT_SetNotificationFunction
// ---------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_raspi_gpio_WDT_SetNotificationFunction(
    int inIndex, int (*inFunc)(void *), void *inUserData) {
  HAL_DEVICE_CHECK_IS_OPEND(inIndex);

  int i, fd, result;

  // Unexport first to increase robustness just in case
  fd = open(HAL_IMX500_GPIO_UNEXPORT, O_WRONLY);
  if (fd > 0) {
    write(fd, HAL_IMX500_WDT_GPIO_PORT, HAL_IMX500_WDT_GPIO_PORT_SIZE);
    close(fd);
  }

  // Enable gpio17
  fd = open(HAL_IMX500_GPIO_EXPORT, O_WRONLY);
  if (fd < 0) return ES_OS_ERROR;
  result = write(fd, HAL_IMX500_WDT_GPIO_PORT, HAL_IMX500_WDT_GPIO_PORT_SIZE);
  close(fd);
  if (result != HAL_IMX500_WDT_GPIO_PORT_SIZE) return ES_OS_ERROR;

  // Set gpio17 as input
  // We need to retry the following several times if fails
  // It looks that creating the node or applying the permission
  // takes time.... (not good behavior...)
  for (i = 0; i < 5; i++) {
    fd = open(HAL_IMX500_WDT_GPIO_DIRECTION, O_WRONLY);
    if (fd > 0) break;
    sleep(1);
  }
  if (i == 5) return ES_OS_ERROR;
  result = write(fd, HAL_IMX500_WDT_GPIO_PORT_DIR,
                 HAL_IMX500_WDT_GPIO_PORT_DIR_SIZE);
  close(fd);
  if (result != HAL_IMX500_WDT_GPIO_PORT_DIR_SIZE) return ES_OS_ERROR;

  // Set gpio17 Edge detection
  fd     = open(HAL_IMX500_WDT_GPIO_EDGE, O_WRONLY);
  result = write(fd, HAL_IMX500_WDT_GPIO_PORT_EDGE,
                 HAL_IMX500_WDT_GPIO_PORT_EDGE_SIZE);
  close(fd);
  if (result != HAL_IMX500_WDT_GPIO_PORT_EDGE_SIZE) return ES_OS_ERROR;

  gDeviceStates[inIndex].callbackFunc     = inFunc;
  gDeviceStates[inIndex].callbackUserData = inUserData;
  gDeviceStates[inIndex].threadLoop       = true;
  gDeviceStates[inIndex].thread =
      new std::thread(hal_IMX500_raspi_gpio_wdt_thread, inIndex);

  return ES_SUCCESS;
}

// ---------------------------------------------------------------------------
//  hal_IMX500_raspi_gpio_wdt_thread
// ---------------------------------------------------------------------------
void hal_IMX500_raspi_gpio_wdt_thread(int inIndex) {
  int i, fd, result;
  struct pollfd pfd;
  char c;

  // Preparer for watching the WDT line
  fd     = open(HAL_IMX500_WDT_GPIO_VALUE, O_RDONLY);
  result = read(fd, &c, 1);  // sanity check
  if (result != 1) {
    HAL_LOG_ERROR("read() failed");
    close(fd);
    return;
  }

  // Wait for interrupt
  pfd.fd     = fd;
  pfd.events = POLLPRI;
  while (gDeviceStates[inIndex].threadLoop) {
    lseek(fd, 0, SEEK_SET);
    result = poll(&pfd, 1, 1000);
    read(fd, &c, 1);
    if (result != 0) {
      if (gDeviceStates[inIndex].callbackFunc(
              gDeviceStates[inIndex].callbackUserData) != 0)
        break;
    }
  }
  close(fd);
  gDeviceStates[inIndex].threadLoop = false;

  fd = open(HAL_IMX500_GPIO_UNEXPORT, O_WRONLY);
  if (fd > 0) {
    write(fd, HAL_IMX500_WDT_GPIO_PORT, HAL_IMX500_WDT_GPIO_PORT_SIZE);
    close(fd);
  }
}

// ---------------------------------------------------------------------------
//  hal_IMX500_raspi_gpio_WDT_Close
// ---------------------------------------------------------------------------
ES_API_ERROR hal_IMX500_raspi_gpio_WDT_Close() {
  int fd, result;

  // Unexport
  fd = open(HAL_IMX500_GPIO_UNEXPORT, O_WRONLY);
  if (fd > 0) {
    write(fd, HAL_IMX500_WDT_GPIO_PORT, HAL_IMX500_WDT_GPIO_PORT_SIZE);
    close(fd);
  }

  return ES_SUCCESS;
}
#endif
