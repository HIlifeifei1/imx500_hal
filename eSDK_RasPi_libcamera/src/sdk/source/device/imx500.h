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

#ifndef DEVICE_IMX500_H_
#define DEVICE_IMX500_H_

#include "device/es_imx500.h"
#include "es_i2c.h"

// Macros ----------------------------------------------------------------------
// Local IMX500 related defines
#define IMX500_I2C_ADDR 0x1A
#define FPGA_I2C_ADDR   0x40

#define IVT_PXCK_DIV     0x0301
#define IVT_SYCK_DIV     0x0303
#define IVT_PREPLLCK_DIV 0x0305
#define IVT_PLL_MPY      0x0306
#define IVT_PLL_MPY_LOW  0x0307
#define IOP_PREPLLCK_DIV 0x030D
#define IOP_PLL_MPY      0x030E
#define IOP_PLL_MPY_LOW  0x030F
#define EXCK_FREQ        0x0136
#define EXCK_FREQ_LOW    0x0137

#define OTP_COMMAND 0x0A00
#define OTP_STATUS  0x0A01
#define OTP_PAGE    0x0A02
#define OTP_DATA0   0x0A04

#define FRM_LENGTH_LINES 0x0340
#define LINE_LENGTH_PCK  0x0342
#define LINE_LENGTH_INCK 0x3F56
#define FLL_LSHIFT       0x3210

#define XVS_IO_CTRL    0x3040
#define EXTOUT_EN      0x4B81
#define EXTOUT_XVS_POL 0x4B83
#define EXTOUT_XVS_WID 0x4B82

#define DD_DEVICE_ID_00 0xD040

#define IMAGING_ONLY_MODE 0xA700

#define TEMP_SEN_CTL     0x0138
#define TEMP_SEN_OUT     0x013A
#define TSIF_MEASR_WIDTH 0x6d48
#define TSIF_MEASR_STRT  0x6d4a
#define TEMPERATURE_AVE  0x4412

#define SHD_CORR_EN          0x0B00  // LSC en in S block/PRE block
#define LSC_CALC_MODE        0x3804
#define LSC_MANUAL_TABLE_SEL 0x3805
#define KNOT_FORMAT_R        0x9750
#define KNOT_FORMAT_GR       0x9751
#define KNOT_FORMAT_GB       0x9752
#define KNOT_FORMAT_B        0x9753
// LSC knot points in S block/PRE block
#define PRE_LSC_TABLE1_R00  0xAB00
#define PRE_LSC_TABLE1_GR00 0xAB60
#define PRE_LSC_TABLE1_GB00 0xABC0
#define PRE_LSC_TABLE1_B00  0xAC20
//
#define PRE_LSC_TABLE2_R00  0xAC80
#define PRE_LSC_TABLE2_GR00 0xACE0
#define PRE_LSC_TABLE2_GB00 0xAD40
#define PRE_LSC_TABLE2_B00  0xADA0
//
#define PRE_LSC_TABLE3_R00  0xAE00
#define PRE_LSC_TABLE3_GR00 0xAE60
#define PRE_LSC_TABLE3_GB00 0xAEC0
#define PRE_LSC_TABLE3_B00  0xAF20

#define LSC_TH_COLOR_BLEND_1 0x9742
#define LSC_TH_COLOR_BLEND_2 0x9744
#define LSC_TH_COLOR_BLEND_3 0x9746
#define LSC_TH_COLOR_BLEND_4 0x9748
#define WBG_R_GR             0xBAA6
#define LSC_OUTDOOR_TH_IN    0x974C
#define LSC_OUTDOOR_TH_OUT   0x974E

#define IMG_ORIENTATION 0x0101

#define MODE_SEL \
  0x0100  // [4:0] Mode Select 0:SW Standby 1:Streaming 2-31:Inhibited
#define SW_RESET         0x0103
#define FAST_STANDBY_CTL 0x0106
#define DD_STRM_MODE_SEL \
  0xD100  // [7:0] Set streaming mode. 0:DNN disabled 4:DNN enabled Other values
          // are Invalid

#define POWER_SAVE_ENABLE \
  0x3F50  // [0] 0: Normal Streaming mode. 1: PowerSave Mode.
#define DD_DNN_MAX_RUN_TIME \
  0xD038  // [15:0] DNN Max Execution time when PowerSave Mode (Unit :ms) :
          // Default 33ms

// MIPI Related
#define CSI_DT_FMT_H  0x0112  // 1byte // SCSW-4034
#define CSI_DT_FMT_L  0x0113  // 1byte // SCSW-4034
#define CSI_LANE_MODE 0x0114  // [0] 1:2-lane, 3:4-lane
#define MIPI_OUTPUT \
  0x3050  // [0] MIPI Output control 0:MIPI Output disabled. 1:MIPI Output
          // enabled.
#define MIPI_DATA_VIDEO_OUT_SEL \
  0x3051  // [0] Controls output of video pixel data when MIPI output is enabled
          // 0:MIPI output frame includes no pixel data. 1:MIPI output frame
          // includes pixels data.
#define MIPI_DATA_METADATA_OUT_SEL \
  0x3052  // [0] Controls output of meta data when MIPI output is enabled 0:MIPI
          // output frame includes no meta data. 1:MIPI output frame includes
          // meta data.
#define REQ_LINK_BIT_RATE_MBP 0x0820

#define DD_CMD_INT \
  0x3080  // [7:0] Command Type 0:DD_ST_TRANS_CMD 1:DD_UPDATE_CMD
          // 2:DD_FLASH_ERASE_CMD 3-255:Reserved Writing to this register causes
          // interrupt to IMX500.
#define DD_ST_TRANS_CMD \
  0xD000  // [7:0] State transition command type 0: SW Standby (program empty)
          // -> SW Standby (program empty) [Loader FW load] (no state change) 1:
          // SW Standby (program empty) -> SW Standby (w/oNetwork) [MainFW
          // Load]2: SW Standby (w/o Network) -> SW Standby (w/Network): Loads
          // Network Weight data. 3: SW Standby (w/ Network) -> SW Standby
          // (w/oNetwork): Loses Network Weight data. 4-255: Reserved
#define DD_UPDATE_CMD \
  0xD001  // [7:0] Update command type 0: update Network Weights in DSP SRAM(L2)
          // 1: update download file on flash memory 2-255: Reserved
#define DD_LOAD_MODE \
  0xD002  // [7:0] Transfer source when loading download file into RAM 0: from
          // AP 1: from flash memory 2-255: Reserved
#define DD_IMAGE_TYPE \
  0xD003  // [7:0] Image type to transfer to RAM or flash memory 0: Loader FW 1:
          // Main FW 2: Network Weights 3-255: Reserved
#define DD_DOWNLOAD_DIV_NUM \
  0xD004  // [7:0] number of divisions of download image file 0: No division 1:
          // 2 division 2: 3 division :255: 256 division
#define DD_FLASH_TYPE 0xD005  // [7:0] flash type 0: x1-SPI 1: x4-SPI 2: x8-SPI
#define DD_DOWNLOAD_FILE_SIZE \
  0xD008  // (4 Byte ) [31:0] total size of download file Set download file size
          // including download header and footer. When dividing large files
          // like Network weights, set the total size of all divided files.
#define DD_FLASH_ADDR \
  0xD00C  // (4 Byte ) [31:0] address offset of Flash where the image save
          // source or save destination - When “DD_LOAD_MODE” setting is 1, set
          // the save source address offset.  - When “DD_UPDATE_CMD” setting is
          // 1, set the  save destination address offset.
#define DD_REF_STS_REG \
  0xD010  // (4 Byte ) [31:0] Register to be referred at status notification
          // Each sub-register is a wrap-around counter. IMX500 increments the
          // counter of the corresponding sub-register after updating the
          // statusregister. After receiving an interrupt by the IRQ, the AP
          // refers to all the sub-registers and refers to the corresponding
          // status register in the sub-register being counted up.
#define DD_CMD_REPLY_STS \
  0xD014  // [7:0] command reply status [Normal state] 0x00: State transition
          // ready 0x01: State transition done 0x10: Update ready 0x11: Update
          // done 0x12: Update cancel done 0x21: Flash erase done[Abnormal
          // state] 0xFF: Status Error 0xFE: MAC Authentication Error 0xFD:
          // Timeout Error, 0xFC: Parameter Error 0xFB: Internal Error 0xFA:
          // Packet format Error
#define DD_CRS__STATE_TRANSITION_READY   0x00
#define DD_CRS__STATE_TRANSITION_DONE    0x01
#define DD_CRS__UPDATE_READY             0x10
#define DD_CRS__UPDATE_DONE              0x11
#define DD_CRS__UPDATE_CANCEL_DONE       0x12
#define DD_CRS__FLASH_ERASE_DONE         0x21
#define DD_CRS__STATUS_ERROR             0xFF
#define DD_CRS__MAC_AUTHENTICATION_ERROR 0xFE
#define DD_CRS__MAC_TIMEOUT_ERROR        0xFD
#define DD_CRS__PARAMETER_ERROR          0xFC
#define DD_CRS__INTERNAL_ERROR           0xFB
#define DD_CRS__PACKET_FORMAT_ERROR      0xFA
#define DD_DOWNLOAD_STS \
  0xD015  // [0] download status 0: Download ready (Download file transfer
          // possible) 1: Downloading (Download file transfer impossible)
#define DD_DS__DOWNLOAD_READY 0x00
#define DD_DS__DOWNLOADING    0x01
#define DD_UPDATE_CANCEL \
  0xD016  // [0] update cancel 0: not cancel 1: cancel To cancel the update, set
          // this register to 1. IMX500 polls this register every time the
          // transfer of the download file is completed, terminates the update
          // process if 1 is set, and sets 0x12 in DD_CMD_REPLY_STS. This
          // register is valid only when updating the division download file.
          // (That is, it is valid only for the Network Weights.).
#define DD_UC__NOT_CANCEL 0x00
#define DD_UC__CANCEL     0x01
#define DD_ERR_STS        0xD020  // [7:0] Notify error status. 0: No error 1: Error
#define DD_SYS_STATE \
  0xD02A  // [1:0] State read register (read only) 0: SW Standby (w/o Network)
          // 1: Streaming (w/o Network) 2: SW Standby (w/ Network) 3: Streaming
          // (w/ Network)

#define DNN_SPI_TRANSFER_INDICATION \
  0xD753  // [0] SPI_M transfer indication  0 :Disable 1 :Enable
#define DNN_SPI_TRANSFER_METHOD \
  0xD754  // [7:0] SPI_M transfer method(Only one-time transfer value can be
          // changed in streaming state) 0 : continuous transfer 1 - 255 :
          // one-time transfer(Transfer once after the value changes)
#define DNN_RESULT_SPI_OUT \
  0xD755  // [0] Transfer DNN result via SPI (Can be changed in standby state) 0
          // :Disable 1 :Enable"
#define DNN_INPUT_SPI_OUT \
  0xD756  // [0] Transfer DNN input via SPI (Can be changed in standby state) 0
          // :Disable 1 :Enable
#define DNN_SPI_MODE \
  0xD757  // [1:0] SPI mode for DNN (Can be changed in standby state) 0: MODE0
          // 1: MODE1 2: MODE2 3: MODE3
#define DNN_SPI_FRAME_LEN \
  0xD758  // [1:0] SPI frame length for DNN (Can be changed in standby state) 0:
          // 8bit 1: 16bit 2: 32bit
#define DNN_SPI_FRAME_TOGGLE \
  0xD759  // [0] Frame toggle setting for DNN (Can be changed in standby state)
          // 0: Not implement 1: Implement
#define DNN_SPI_SCLK_FREQUENCY \
  0xD75C  // [31:0] SPI SCLK frequency for DNN (Can be changed in standby state)
          // Set Hz value
#define HWA_RAW_DATA_THROUGH \
  0xD761  // [0] Select the through output of RAW data. 0: RAW date not
          // through(Normal data output) 1: RAW date through
#define DNN_EXEC_NETWORK \
  0xD701  // [7:0] Specify index of DNN Inference Network to be executed. 0:
          // DNN0 1: DNN1 2: DNN2
#define DNN0_INPUT_FORMAT \
  0xD750  // [7:0] Specify DNN input format  0:RGB  1:Y  2:YUV444  3:YUV420
          // 4:BGR
#define DD_DET_DNN \
  0xD024  // [7:0] Controls notification of DNN detection by IRQ. 0: Disabled 1:
          // Enabled
#define DNN_RESULT_CHECK_FLAG \
  0xD700  // [7:0] Select whether or not check IRQ enable flags in Output
          // Tensors when asserting IRQ signal. 0: Without Check 1: Check Enable
          // Flag.
#define ISP_DOL_FRAME_SEL \
  0xD825  // [1:0] DOL selection frame [0] Normal Mode [1] DOL 1st frame [2] DOL
          // 2nd frame [3] DOL 3rd frame

// SPI Master Setting Registers
#define DNN_SPI_MAX_TRANSFER_SIZE \
  0xD764  // SPI division transfer size. Specify with a byte size that is a
          // multiple of 32 bytes.
#define DNN_SPI_RESUME_SKIP_COUNT \
  0xD768  // Number of skip V timings for restarting SPI division transfer. Not
          // division transfer if 0 is specified.
#define DD_SPI_RESUME_TRANSFER \
  0xD03F  // [7:0] SPI_M resume transfer method(Only resume transfer value can
          // be changed in streaming state) 0 : continuous transfer for
          // sub-frame 1 - 255 : resume transfer for sub-frame(Transfer after
          // the value changes)

#define DNN_DNN0_YCMTRX0        0xD76C
#define DNN_DNN0_YCMTRX1        0xD770
#define DNN_DNN0_YCMTRX2        0xD774
#define DNN_DNN0_YCMTRX3        0xD778
#define DNN_DNN0_YCMTRX4        0xD77C
#define DNN_DNN0_YCMTRX5        0xD780
#define DNN_DNN0_YCMTRX_Y_CLIP  0xD784
#define DNN_DNN0_YCMTRX_CB_CLIP 0xD788
#define DNN_DNN0_YCMTRX_CR_CLIP 0xD78C
#define DNN_DNN0_NORM_YM_CLIP   0xD7D8
#define DNN_DNN0_NORM_CB_CLIP   0xD7DC
#define DNN_DNN0_NORM_CR_CLIP   0xD7E0

#define DD_LOADER_VERSION \
  0xD050  // [31:0] Loader version [23:16]: major vesion (0～99) [15:08]: minor
          // vesion (0～99) [07:00]: revision (0～99)"
#define DD_SCPU_FW_VERSION \
  0xD054  // [31:0] SCPU FW version [23:16]: major vesion (0～99) [15:08]: minor
          // vesion (0～99) [07:00]: revision (0～99)"
#define DD_DCPU_FW_VERSION \
  0xD058  // [31:0] DCPU FW version [23:16]: major vesion (0～99) [15:08]: minor
          // vesion (0～99) [07:00]: revision (0～99)"
#define DD_CRAM_PARAM_VERSION \
  0xD05C  // [31:0] CRAM initial parameter version  [23:16]: major vesion
          // (0～99)  [15:08]: minor vesion (0～99)[07:00]: revision (0～99)"
#define DD_DWP_CP_VERSION \
  0xD060  // [31:0] Dewarp control point version [23:16]: vendor ID (0～99)
          // [15:08]: Lens ID (0～99) [07:00]: Lens version (0～99)"
#define DD_NETWORK_ID \
  0xD064  // [31:0] Network ID ※Currently loaded Network identifier hash
#define DD_CONVERTER_VERSION \
  0xD068  // [31:0] Converter version ※Currently loaded [23:16]: major vesion
          // (0～99) [15:08]: minor vesion (0～99) [07:00]: revision (0～99)"

//
#define DD_MODEL_VERSION \
  0xD06C  // [15:0] Model version ※Currently loaded [15:08]: major vesion
          // (0～99) [07:00]: minor vesion (0～99)
#define DD_MAIN_FW_VERSION \
  0xD07C  // [31:0] MAIN FW version [23:16]: major vesion (0～99) [15:08]: minor
          // vesion (0～99) [07:00]: revision (0～99)

//
#define DD_AP_PARAMS_REVISION \
  0xD06E  // [ 7:0] AP Params revision ※Currently loaded [07:00]: revision
          // (0～99)
#define DD_DNN_PARAMS_REVISION \
  0xD06F  // [ 7:0] DNN Params revision ※Currently loaded [07:00]: revision
          // (0～99)
#define DD_CFG_BLOB1_REVISION \
  0xD070  // [ 7:0] CFG Blob1 revision ※Currently loaded [07:00]: revision
          // (0～99)
#define DD_CFG_BLOB2_REVISION \
  0xD071  // [ 7:0] CFG Blob2 revision ※Currently loaded [07:00]: revision
          // (0～99)
#define DD_SDSP_A_REVISION \
  0xD072  // [ 7:0] SDSP-A revision ※Currently loaded [07:00]: revision (0～99)
#define DD_SDSP_C_REVISION \
  0xD073  // [ 7:0] SDSP-C revision ※Currently loaded [07:00]: revision (0～99)
#define DD_NETWORK_WEIGHTS_REVISION \
  0xD074  // [ 7:0] Network Weights revision ※Currently loaded [07:00]: revision
          // (0～99)

// DNN Output Setting Registers
#define DD_CH07_X_OUT_SIZE \
  0x3056  // [12:0] Output pixel count for CH7: Input Tensor (16-2560 even val.)
#define DD_CH08_X_OUT_SIZE \
  0x3058  // [12:0] Output pixel count for CH8: Output Tensor (16-2560 even
          // val.)
#define DD_CH07_Y_OUT_SIZE \
  0x305E  // [15:0] Output line count for CH7: Input Tensor (16-2046)
#define DD_CH08_Y_OUT_SIZE \
  0x3060  // [15:0] Output line count for CH8: Output Tensor (16-2046)
#define DD_CH07_VCID \
  0x3065  // [ 4:0] Virtual channel ID for CH7: Input Tensor(0-3)
#define DD_CH08_VCID \
  0x3066  // [ 4:0] Virtual channel ID for CH8: Output Tensor (0-3)
#define DD_CH07_DT 0x3069  // [ 5:0] Data Type for CH7: Input Tensor (0x30-0x37)
#define DD_CH08_DT \
  0x306A  // [ 5:0] Data Type for CH8: output Tensor (0x30-0x37)
#define DD_CH07_PACKING \
  0x306D  // [ 5:0] Pixel to byte Packing for CH7: Input Tensor 2: 8 bits /
          // pixel 3: 10 bits / pixel
#define DD_CH08_PACKING \
  0x306E  // [ 5:0] Pixel to byte Packing for CH8: Output Tensor 2: 8 bits /
          // pixel 3: 10 bits / pixel

// Binning Mode Setting Registers
#define BINNING_MODE        0x0900
#define BINNING_TYPE_H      0x0901
#define BINNING_WEIGHTING   0x0902
#define SUB_WEIGHTING       0x3250
#define BINNING_PRIORITY_V  0x3F40
#define BINNING_PRIORITY_H  0x3F41
#define BINNING_TYPE_EXT_EN 0x3F42
#define BINNING_TYPE_H_EXT  0x3F43

#define HSUBBIN_EVN_VECTOR_2 0xB34E
#define HSUBBIN_ODD_VECTOR_2 0xB351
#define VGRAV_EVN_VECTOR_2   0xB35C
#define VGRAV_ODD_VECTOR_2   0xB35E

#define AD_8BIT_MODE 0x3F0F
#define DD_KEY_GENERAION \
  0xD03A  // [15:0]  Generation number of encryption method

// Clamp Value Setting Registers
#define ISP_OPB_VAL_R  0xD80C  // [11:0]  Pixel Fixation Clamp Value R (0-4095)
#define ISP_OPB_VAL_GR 0xD80E  // [11:0]  Pixel Fixation Clamp Value GR (0-4095)
#define ISP_OPB_VAL_GB 0xD810  // [11:0]  Pixel Fixation Clamp Value GB (0-4095)
#define ISP_OPB_VAL_B  0xD812  // [11:0]  Pixel Fixation Clamp Value B (0-4095)

// Shading Correction Control Registers
#define ISP_LSC_CRCT_ENABLE \
  0xD822  // [0] Shading correction On/Off (0: OFF, 1: ON)
#define ISP_LSC_EN_EACH_COLOR \
  0xD823  // [3:0] Shading correction each color On/Off
#define ISP_LSC_KNOTSRAM_RAMSEL_TOGGLE \
  0xD824  // [0] Knot Point Data reflection control. Invert the value (0-> 1 or
          // 1-> 0) to reflect the Knot Point Data toward the HW register.

// Shading Correction Knot Point Data Registers
#define ISP_PRE_LSCKNOT_GR00 0xE000  // LSC Knot GR00 (U2.8 for all Knot values)
#define ISP_PRE_LSCKNOT_B00  0xE300  // LSC Knot B00

// Manual/Auto Mode Setting Register
#define ISP_MANUAL_MODE \
  0xD800  // AE/AWB Manual Mode  0: Off (Auto Mode), 1: On (Manual Mode)

// Exposure Control Registers (Manual Mode)
#define COARSE_INTEG_TIME 0x0202  // [15:0] Coarse integration time Unit : lines
#define ANA_GAIN_GLOBAL \
  0x0204  // [9:0] Analog gain control code for ALL color. Range : 0 to 448.
          // Gain[times] = ANA_GAIN_C0 / (ANA_GAIN_C1 - ANA_GAIN_GLOBAL)
#define ANA_GAIN_C0 \
  0x008E  // [15:0] The c0 constant for analog gain code. Format : 16-bit signed
          // integer (read only)
#define ANA_GAIN_C1 \
  0x0092  // [15:0] The c1 constant for analog gain code. Format : 16-bit signed
          // integer (read only)
#define DIG_GAIN_GR \
  0x020E  // [15:0] Digital gain control code for ALL color. Range : 0x0100 to
          // 0x0FFF (0-23.9dB)
#define DPGA_USE_GLOBAL_GAIN \
  0x3FF9  // [0] Digital gain mode selector ( ‘1’ should be set) 0:by color
          // 1:all colors (DIG_GAIN_GR is used for all colors)
#define ISP_PGA_GAIN \
  0xD802  // [7:0] PGA Gain value (U3.5) Range : 0x20 to 0xFF (0-18.0dB)

//  AE Mode Control Registers
#define AEMODE_SN1 \
  0xD23D  // [2:0] AE mode 0: Auto 1: HOLD 2: Manual AE 3: User0 4: USER1 5:
          // USER2 6: USER3 (*) 7 or more settings are valid only for lower 3bit
          // (*) Manualae is a mode that allows you to specify any point on the
          // AE diagram instead of setting the shutter and sensitivity
          // individually.
#define USER0_R 0xDE20  // [15:0] USER #0 Fixed coordinates R/G
#define USER0_B 0xDE22  // [15:0] USER #0 Fixed coordinates B/G
#define USER1_R 0xDE2C  // [15:0] USER #1 Fixed coordinates R/G
#define USER1_B 0xDE2E  // [15:0] USER #1 Fixed coordinates B/G
#define USER2_R 0xDE38  // [15:0] USER #2 Fixed coordinates R/G
#define USER2_B 0xDE3A  // [15:0] USER #2 Fixed coordinates B/G
#define USER3_R 0xDE44  // [15:0] USER #3 Fixed coordinates R/G
#define USER3_B 0xDE46  // [15:0] USER #3 Fixed coordinates B/G

// Shutter Time Range (Auto Mode)
#define AELINE_LIMIT_F_TYPE1 \
  0xD2B2  // [0] Maximum shutter limiter on/off  0:limiter OFF  1:limiter ON
#define AELINE_MAXSHT_LIMIT_TYPE1 \
  0xD2B4  // [15:0] Maximum shutter limiter value (unit : 0.1 ms)
#define SHTMINLINE \
  0xE600  // [7:0] Minimum shutter line. Specify the minimum shutter line in
          // number of lines When 0, use short Exposure mode to control the
          // shutter. If more than one, treat as the minimum line shutter value
          // as usual

// Gain Value Range (Auto Mode)
#define ISOMAX \
  0xD2D6  // [4:0] Maximum ISO sensitivity 0: No limit  1 to 31: Limit
          // ISO25-ISO25600 (similar to ISOTYPE)
#define IDAGC          0xDB34  // [7:0] Digital AGC Initial value
#define AGCGAIN1_TYPE1 0xD26E  // [7:0] AGC Control region 1

// AE Settings (Auto Mode)
#define ISP_APOUT_SHUTTER \
  0xE804                        // [31:0]  Sutter Time (Uint : usec) (read only)
#define ISP_APOUT_AGAIN 0xE808  // [9:0]  Analog Gain (Unit : Gain) (read only)
#define ISP_APOUT_DGAIN 0xE80A  // [11:0] Digital Gain (Unit : Gain) (read only)
#define ISP_APOUT_PGA   0xE80C  // [11:0] Digital AGC (Unit : Gain) (read only)
#define FLCMODE_MONI \
  0xD2D7  // [2:0] Flicker-less mode (Monitoring mode) 0: AUTO Automatically
          // detects flicker and enters flicker correction behavior., 1:50Hz
          // Flicker-less (startup) It rises in 50Hz flicker correction state
          // when PowerOn., 2:60Hz Flicker-less (startup) It rises in 60Hz
          // flicker correction state when PowerOn., 3:50Hz Flicker-less
          // (forced) The flicker compensation of 50Hz is always done., 4:60Hz
          // Flicker-less (forced) The flicker compensation of 60Hz is always
          // done., 5:50Hz Flicker-less (fixed) It transitions to 50Hz flicker
          // correction state during flicker-less mode transition., 6:60Hz
          // Flicker-less (fixed) It transitions to the 60Hz flicker correction
          // state during the flicker-less mode transiti
#define AEUSERSHT0 \
  0xD98C  // [15:0] Preset shutter settings for preset mode 0. Setting
          // value/10000 (s) will be exposure time
#define AEUSERAGC0 \
  0xD994  // [7:0] Preset AGC settings for preset mode 0. Specifies the AGC gain
          // increment from Agcmingain in 0.3 dB increments. (Agcmingain +
          // Setting value) * 0.3 is the AGC output gain (dB)
#define AGCMINGAIN \
  0xE601  // [7:0] Minimum AGC Gain Specify minimum AGC gain as a unit of 0.3 dB

// Convergence Luminance (Auto Mode)
#define EVREF_TYPE1 \
  0xD260  // [15:0] Convergence luminance setting. The adjustment value of the
          // convergence luminance.  The AE will take a convergence action so
          // that the evaluation value and the set value are 1:1.

//  EV Correction (Auto Mode)
#define EVSEL \
  0xD227  // [7:0] EV compensation mode. The setting value can be set from -6
          // to 6.  The setting values reflect the following register values.
          // Plus: from EVSEL_GAIN_P1_3 to EVSEL_GAIN_P6_3
#define EVSEL_GAIN_P1_3 \
  0xD9EE  // [7:0] EV correction amount (P1_3) 1Step 0.3 dB
#define EVSEL_GAIN_M1_3 \
  0xD9F4  // [7:0] EV correction amount (M1_3) 1Step 0.3 dB
#define AESPEED_MONI \
  0xD2D8  // [7:0] AE Convergence speed setting. Increasing the value slows the
          // convergence speed of the AE. The fastest value is 10 (d), and 10 or
          // less will be the same operation as 10

// White Balance Gain Registers (Manual Mode)
#define ISP_WBG_GAIN_R  0xD804  // [11:0]  WBG Gain for R (U4.8)
#define ISP_WBG_GAIN_GR 0xD806  // [11:0]  WBG Gain for Gr (U4.8)
#define ISP_WBG_GAIN_GB 0xD808  // [11:0]  WBG Gain for Gb (U4.8)
#define ISP_WBG_GAIN_B  0xD80A  // [11:0]  WBG Gain for B (U4.8)
#define WBGAIN_THMODE \
  0xDB45  // [7:0]   Gain-through mode for white balance (0: Normal processing,
          // 1: Gain Through. Gain = 1.0, If a value greater than 1 is set,
          // treat it as 1)

// White Balance Control Registers (Auto Mode)
#define AWBMODE_SN1 \
  0xD23C  // [3:0]   AWB mode  0: ATW Mode  2: Hold Mode Other values are
          // prohibited.
#define ATW_GAINS_IN_MONI \
  0xDB67  // [7:0] Aim near-area gain step (for indoor and ATW mode) 1: Obtain
          // gain from calculated AIM 2 to FFh: The higher the value, the
          // smaller the change from the previous gain. If 0 is set, treat as 1"

// Pre-white Balance (Auto Mode)
#define ADJMODE \
  0xD034  // [7:0]  Adjustment mode 0: Adjustment off mode 1: Pre-white balance
          // adjustment mode Other than the above: adjustment off Mode
#define ADJSUBMODE \
  0xD035  // [7:0]  Adjustment sub-mode During the pre-white balance adjustment
          // mode (ADJMODE = 1), the following conditions are shown: 0: Stop 1:
          // 3,200 k Gain calculation instruction 2: 3,200 k Gain calculation
          // end 3: 5,800 k Gain calculation instruction 4: 5,800 k Gain
          // calculation end 5 - 0xFE: Not applicable 0xFF: OPD Error
#define NORMR \
  0xD02C  // [15:0]  5,800 k Normalization factor R (U4.12) Adjust using the
          // Pre-WB feature in the adjustment mode. 1.0 = 0 x 1,000. If 0 is
          // set, treat as 1
#define NORMB \
  0xD02E  // [15:0]  5,800 k Normalization factor B (U4.12) Adjust using the
          // Pre-WB feature in the adjustment mode. 1.0 = 0 x 1,000. If 0 is
          // set, treat as 1
#define AWBPRER \
  0xD030  // [11:0]  3,200 k R gain (U4.8) Adjust using the Pre-WB feature in
          // the adjustment mode. 1.0 = 0 x 100. If 0 is set, treat as 1 If more
          // than 0xFFF is set, it treats it as 0xFFF
#define AWBPREB \
  0xD032  // [11:0]  3,200 k B gain (U4.8) Adjust using the Pre-WB feature in
          // the adjustment mode. 1.0 = 0 x 100. If 0 is set, treat as 1 If more
          // than 0xFFF is set, it treats it as 0xFFF

// White Balance Gain
#define ISP_APOUT_WBGIN_R  0xE810  // [15:0]  White Balance Gain R
#define ISP_APOUT_WBGIN_GR 0xE812  // [15:0]  White Balance Gain Gr
#define ISP_APOUT_WBGIN_GB 0xE814  // [15:0]  White Balance Gain Gb
#define ISP_APOUT_WBGIN_B  0xE816  // [15:0]  White Balance Gain B

// Color Correction Matrix Registers
#define ISP_LMTX_MODE \
  0xD815  // [0]  Control of Color Correction Matrix 0: OFF 1: ON
#define ISP_LMTX_RG_VAL \
  0xD816  // [9:0]  Color Correction Matrix Coefficient RG (S2.7)
#define ISP_LMTX_RB_VAL \
  0xD818  // [9:0]  Color Correction Matrix Coefficient RB (S2.7)
#define ISP_LMTX_GR_VAL \
  0xD81A  // [9:0]  Color Correction Matrix Coefficient GR (S2.7)
#define ISP_LMTX_GB_VAL \
  0xD81C  // [9:0]  Color Correction Matrix Coefficient GB (S2.7)
#define ISP_LMTX_BR_VAL \
  0xD81E  // [9:0]  Color Correction Matrix Coefficient BR (S2.7)
#define ISP_LMTX_BG_VAL \
  0xD820  // [9:0]  Color Correction Matrix Coefficient BG (S2.7)

// Gamma Correction Control Register
#define ISP_GAMMA_MODE 0xD814  // [0]  Gamma Mode 0: OFF 1: ON
#define G_KNOT_R000 \
  0xD850  // [8:0]  Output value (0-255) for R input value 0x000
#define G_KNOT_G000 \
  0xD8A8  // [8:0]  Output value (0-255) for G input value 0x000
#define G_KNOT_B000 \
  0xD900  // [8:0]  Output value (0-255) for B input value 0x000

// Saturation Adjustment Registers
#define HUEGAIN_COEF0_RYGAIN1 0xD960  // Cr RYgain 1 Control signal (U2.6)

// Y-Gamma Correction Resisters
#define ISP_YGAMMA_MODE 0xD826  // [0]  Y Gamma Mode 0: x2 mode 1: x1 mode
#define ISP_YGAMMA_KNOT_Y0 \
  0xD828  // [31:0]  [6:0] : KNOT000 (S6.0 : for all Knot values) [14:8] :
          // KNOT010 [22:16] : KNOT020 [30:24] : KNOT030

// Dewarp Scaling-related Registers
#define DWP_AP_VC_HOFFSET \
  0xD500  // [11:0]  Horizontal offset value for virtual corrected image.
          // Specify a range from 0 to 4056.
#define DWP_AP_VC_HSIZE \
  0xD504  // [11:0]  Horizontal clip size (width) for virtual corrected image.
          // Specify a range from OUTPUT_HSIZE to 4056.
#define DWP_AP_PPF_HLEVEL \
  0xD508  // [7:0]   PolyPhaseFilter for scaling Horizontal level Specify U2.6
          // type in the range of 0.0 < value <= to 3.0. When 1.0 is specified,
          // an appropriate filter according to the reduction ratio can be
          // realized. When it is desired to intentionally set the strength of
          // the filter, the larger the value, the wider the filter is applied
          // and the filter becomes a smooth filter.

// DWP Distortion Correction
#define DWP_AP_CPOINT_MODE \
  0xD50A  // [0]  Control point mode 0: Do not use control points (do not
          // perform distortion correction processing) 1: Use control points
          // (perform distortion correction processing)
#define DWP_OPT_VALUE \
  0xD50D  // [7:0] Specifies Magnification for converting the scaled image to
          // the output image. The maximum value is 128 (1.0 times)

// Normalization Registers
#define DNN0_INPUT_NORM_CH0 \
  0xD708  // [8:0] DNN0_INPUT_NORM_CH0 Normalized value for CH0 of DNN0.
#define DNN0_INPUT_NORM_SHIFT_CH0 \
  0xD70A  // [0]  Normalized right shift value for CH0 of DNN0. 0: 0 bit shift
          // (not shift) 1: 1 bit shift
#define DNN0_INPUT_NORM_CLIP_MAX_CH0 \
  0xD70C  // [8:0]  Normalized clip value for CH0 of DNN0.(MAX)
#define DNN0_INPUT_NORM_CLIP_MIN_CH0 \
  0xD70E  // [8:0]  Normalized clip value for CH0 of DNN0.(MIN)

// YC Conversion Registers
#define LEV_PL_YCMTRX0_K01 \
  0xD604  // [11:0]  Set coefficient K01 value for convert to YC. S1.10
#define LEV_PL_YCMTRX_Y_CLIP \
  0xD61C  // [8:0]   Set minimum clip value for Y signal of YC conversion.
          // Setting value is signed integer and bit8 is sign bit. S8.0 [24:16]
          // Set maximum clip value for Y signal of YC conversion. Setting value
          // is signed integer and bit8 is sign bit. S8.0
#define LEV_PL_NORM_YP_YADD \
  0xD62A  // [8:0]   Set addition value for Y signal that is for latter stage
          // output in pipeline of signal processing. Setting value is signed
          // integer and bit8 is sign bit.
#define LEV_PL_NORM_YP_CLIP \
  0xD62C  // [8:0]   Set minimum clip value for Y signal that is for output to
          // MDET and FDET. Setting value is signed integer and bit8 is sign
          // bit. S8.0 [24:16] Set maximum clip value for Y signal that is for
          // output to MDET and FDET. Setting value is signed integer and bit8
          // is sign bit. S8.0

// YUV Clip Setting Registers
#define DNN0_NORM_YM_CLIP 0xD7D8
#define DNN0_NORM_CB_CLIP 0xD7DC
#define DNN0_NORM_CR_CLIP 0xD7E0
#define DNN1_NORM_YM_CLIP 0xD7E4
#define DNN1_NORM_CB_CLIP 0xD7E8
#define DNN1_NORM_CR_CLIP 0xD7EC
#define DNN2_NORM_YM_CLIP 0xD7F0
#define DNN2_NORM_CB_CLIP 0xD7F4
#define DNN2_NORM_CR_CLIP 0xD7F8

// Rotation Register
#define ROT_ROTATION_ANGLE \
  0xD680  // [1:0]  Specify rotation angle of DNN input image. 0 : 0degree 1 :
          // 90degree 2 : 180degree 3 : 270degree

// GPH-related Registers
#define GRP_PARAM_HOLD \
  0x0104  // [0]  Hold the grouped parameter.  0: no hold (changes made in hold
          // state take effects on the same frame boundary).  1: hold (Hold the
          // retimed parameters until the bit is set to '0').
#define DD_SEL_GPH \
  0xD028  // [1:0]  Use of GPH function. (write only) 0: Control based on
          // GRP_PARAM_HOLD 1: Control based on DD_GRP_PARAM_HOLD_PDH 2: Do not
          // use GPH function
#define DD_GRP_PARAM_HOLD_PDH \
  0xD029  // [0]  Update multiple parameters in the same frame for PDH
          // (available when DD_SEL_GPH = 1) (write only) 0: no hold 1: hold

// Image Sensor Registers
#define EBD_SIZE_V            0xBCF1
#define DIG_CROP_X_OFFSET     0x0408
#define DIG_CROP_Y_OFFSET     0x040A
#define DIG_CROP_IMAGE_WIDTH  0x040C
#define DIG_CROP_IMAGE_HEIGHT 0x040E
#define SCALE_MODE            0x0401
#define SCALE_M               0x0404
#define SCALE_MODE_EXT        0x3261
#define SCALE_M_EXT           0x3264
#define X_OUT_SIZE            0x034C
#define Y_OUT_SIZE            0x034E
#define SCAN_MODE             0x3F59
#define X_ADD_STA             0x0344
#define Y_ADD_STA             0x0346
#define X_ADD_END             0x0348
#define Y_ADD_END             0x034A
#define Y_ADD_STA_SCAN        0x3220
#define Y_ADD_END_SCAN        0x3222
#define Y_ADD_STA_READ        0x3224
#define Y_ADD_END_READ        0x3226

// Undocumented Registers
#define BINNING_CUDU                   0x3241
#define DUBE_SUM_WEIGHT_MODE           0x3242
#define DPC2D_ZAF_MIX_CMP_EN_M06       0x3606
#define DPC2D_ZAF_MIX_CMP_EN_M07       0x3607
#define PDAF_CTRL1_M0E                 0x3E34
#define PDAF_CTRL2_M0E                 0x3E38
#define CIT_MARGIN_CU00                0x4BC0
#define RG_DPC2DS_TOGGLE_HBLK_NUM_DUB  0x7BA8
#define RG_PSTSCL_HBLK_CLK_GATE_EN_DUB 0x886B
#define LEV_PL_GAIN_VALUE              0xD600
#define CKN_DUMMY                      0xBCFF

// H Shading
#define VGRAV_MANU_BYPASS                  0x3F26
#define DTCMEM_2DS_DLY                     0x3F4A
#define SUNEN0_SUN_OFF_T0_UP_R             0x579a
#define SUNEN0_SUN_OFF_T0_DN_R             0x579c
#define SUNEN1_SUN_OFF_T0_UP_R             0x57ac
#define SUNEN1_SUN_OFF_T0_DN_R             0x57ae
#define SUNEN2_SUN_OFF_T0_UP_R             0x57be
#define SUNEN2_SUN_OFF_T0_DN_R             0x57c0
#define SUNEN3_SUN_OFF_T0_UP_R             0x57d0
#define SUNEN3_SUN_OFF_T0_DN_R             0x57d2
#define DEFAULT_10BIT_WID07_R              0x5324
#define DEFAULT_10BIT_WID08_R              0x5326
#define WAIT_PIX_CNT_MAX_MODEA             0xBCA7
#define VSUNPLV_MODEA_OPB_VISIBLE_RNG0     0x5FCC
#define VSUNPLV_MODEA_OPB_VISIBLE_RNG1     0x5FD7
#define VSUNPLV_MODEA_OPB_VISIBLE_RNG2     0x5FE2
#define VSUNPLV_MODEA_OPB_VISIBLE_RNG3     0x5FED
#define VSUNPLV_MODEA_OPB_VISIBLE_RNG4     0x5FF8
#define VSUNPLV_MODEA_OPB_VISIBLE_RNG5     0x6003
#define VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG5 0x6006
#define GLINK_ADTHR_EN                     0x5D0B
#define DGCLPDITHER_AGAINTH_EN_DUF         0x6F6D
#define ADTHRCLK_ADTHR_MODEB_DEF_RNG0      0x61C9
#define HFR_10BIT_WID05_R                  0x5352
#define HFR_10BIT_WID07_R                  0x5356
#define HFR_10BIT_WID08_R                  0x5358
#define HFR_10BIT_WID10_R                  0x535c
#define SELBILM_MODEB_DEF_RNG0             0x6187
#define SELBILM_MODEB_DEF_RNG1             0x6189
#define SELBILM_MODEB_DEF_RNG2             0x618B
#define SELBILM_MODEB_DEF_RNG3             0x618D
#define SELBILM_MODEB_DEF_RNG4             0x618F
#define DG_CM_XPC_PAC_S_DEFAULT_T1_UP_R    0x5414
#define WAIT_PIX_CNT_MAX_MODEB             0xBCA8
#define VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG0 0x5FCF
#define VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG1 0x5FDA
#define VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG2 0x5FE5
#define VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG3 0x5FF0
#define VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG4 0x5FFB
#define VSUNPLV_MODEBM6DB_OPB_VISIBLE_RNG5 0x6006
#define DACOMPGAIN18_DEFAULT_RNG0          0x616E
#define DACOMPGAIN18_DEFAULT_RNG1          0x616F
#define DACOMPGAIN18_DEFAULT_RNG2          0x6170
#define DACOMPGAIN18_DEFAULT_RNG3          0x6171
#define DACOMPGAIN18_DEFAULT_RNG4          0x6172
#define DACOMPGAIN18_DEFAULT_RNG5          0x6173
#define DACOMPGAIN18_DEFAULT_RNG6          0x6174
#define DACOMPGAIN18_DEFAULT_RNG7          0x6175
#define DACOMPGAIN28_DEFAULT_RNG0          0x6176
#define DACOMPGAIN28_DEFAULT_RNG1          0x6178
#define DACOMPGAIN28_DEFAULT_RNG2          0x617a
#define DACOMPGAIN28_DEFAULT_RNG3          0x617c
#define DACOMPGAIN28_DEFAULT_RNG4          0x617e
#define DACOMPGAIN28_DEFAULT_RNG5          0x6180
#define DACOMPGAIN28_DEFAULT_RNG6          0x6182
#define DACOMPGAIN28_DEFAULT_RNG7          0x6184
#define DACOMPPHL18_DEFAULT_RNG0           0x5DFC
#define DACOMPPHL18_DEFAULT_RNG1           0x5E00
#define DACOMPPHL18_DEFAULT_RNG2           0x5E04
#define DACOMPPHL18_DEFAULT_RNG3           0x5E08
#define DACOMPPHL18_MODEB_DEF_RNG0         0x5DFD
#define DACOMPPHL18_MODEB_DEF_RNG1         0x5E01
#define DACOMPPHL18_MODEB_DEF_RNG2         0x5E05
#define DACOMPPHL18_MODEB_DEF_RNG3         0x5E09
#define DACOMPPHL18_MODEA_OPB_VISIBLE_RNG0 0x5DFE
#define DACOMPPHL18_MODEA_OPB_VISIBLE_RNG1 0x5E02
#define DACOMPPHL18_MODEA_OPB_VISIBLE_RNG2 0x5E06
#define DACOMPPHL18_MODEA_OPB_VISIBLE_RNG3 0x5E0A
#define DACOMPPHL18_MODEB_OPB_VISIBLE_RNG0 0x5DFF
#define DACOMPPHL18_MODEB_OPB_VISIBLE_RNG1 0x5E03
#define DACOMPPHL18_MODEB_OPB_VISIBLE_RNG2 0x5E07
#define DACOMPPHL18_MODEB_OPB_VISIBLE_RNG3 0x5E0B
#define DACOMPPHL28_DEFAULT_RNG0           0x5DEC
#define DACOMPPHL28_DEFAULT_RNG1           0x5DF0
#define DACOMPPHL28_DEFAULT_RNG2           0x5DF4
#define DACOMPPHL28_DEFAULT_RNG3           0x5DF8
#define DACOMPPHL28_MODEB_DEF_RNG0         0x5DED
#define DACOMPPHL28_MODEB_DEF_RNG1         0x5DF1
#define DACOMPPHL28_MODEB_DEF_RNG2         0x5DF5
#define DACOMPPHL28_MODEB_DEF_RNG3         0x5DF9
#define DACOMPPHL28_MODEA_OPB_VISIBLE_RNG0 0x5DEE
#define DACOMPPHL28_MODEA_OPB_VISIBLE_RNG1 0x5DF2
#define DACOMPPHL28_MODEA_OPB_VISIBLE_RNG2 0x5DF6
#define DACOMPPHL28_MODEA_OPB_VISIBLE_RNG3 0x5DFA
#define DACOMPPHL28_MODEB_OPB_VISIBLE_RNG0 0x5DEF
#define DACOMPPHL28_MODEB_OPB_VISIBLE_RNG1 0x5DF3
#define DACOMPPHL28_MODEB_OPB_VISIBLE_RNG2 0x5DF7
#define DACOMPPHL28_MODEB_OPB_VISIBLE_RNG3 0x5DFB
#define DACOMPPHD_DEFAULT_RNG0             0x5DDC
#define DACOMPPHD_DEFAULT_RNG1             0x5DE0
#define DACOMPPHD_DEFAULT_RNG2             0x5DE4
#define DACOMPPHD_DEFAULT_RNG3             0x5DE8
#define DACOMPPHD_MODEB_DEF_RNG0           0x5DDD
#define DACOMPPHD_MODEB_DEF_RNG1           0x5DE1
#define DACOMPPHD_MODEB_DEF_RNG2           0x5DE5
#define DACOMPPHD_MODEB_DEF_RNG3           0x5DE9
#define DACOMPPHD_MODEA_OPB_VISIBLE_RNG0   0x5DDE
#define DACOMPPHD_MODEA_OPB_VISIBLE_RNG1   0x5DE2
#define DACOMPPHD_MODEA_OPB_VISIBLE_RNG2   0x5DE6
#define DACOMPPHD_MODEA_OPB_VISIBLE_RNG3   0x5DEA
#define DACOMPPHD_MODEB_OPB_VISIBLE_RNG0   0x5DDF
#define DACOMPPHD_MODEB_OPB_VISIBLE_RNG1   0x5DE3
#define DACOMPPHD_MODEB_OPB_VISIBLE_RNG2   0x5DE7
#define DACOMPPHD_MODEB_OPB_VISIBLE_RNG3   0x5DEB
#define GAINSEL_DEFAULT_RNG0               0x5DCC
#define GAINSEL_DEFAULT_RNG1               0x5DD0
#define GAINSEL_DEFAULT_RNG2               0x5DD4
#define GAINSEL_DEFAULT_RNG3               0x5DD8
#define GAINSEL_MODEB_DEF_RNG0             0x5DCD
#define GAINSEL_MODEB_DEF_RNG1             0x5DD1
#define GAINSEL_MODEB_DEF_RNG2             0x5DD5
#define GAINSEL_MODEB_DEF_RNG3             0x5DD9
#define GAINSEL_MODEA_OPB_VISIBLE_RNG0     0x5DCE
#define GAINSEL_MODEA_OPB_VISIBLE_RNG1     0x5DD2
#define GAINSEL_MODEA_OPB_VISIBLE_RNG2     0x5DD6
#define GAINSEL_MODEA_OPB_VISIBLE_RNG3     0x5DDA
#define GAINSEL_MODEB_OPB_VISIBLE_RNG0     0x5DCF
#define GAINSEL_MODEB_OPB_VISIBLE_RNG1     0x5DD3
#define GAINSEL_MODEB_OPB_VISIBLE_RNG2     0x5DD7
#define GAINSEL_MODEB_OPB_VISIBLE_RNG3     0x5DDB

typedef enum {
  // FULL
  ES_FRAMERATE_TYPE_FULL_999 = 0,
  ES_FRAMERATE_TYPE_FULL_99,
  // CROP
  ES_FRAMERATE_TYPE_CROP_1998,
  ES_FRAMERATE_TYPE_CROP_1498,
  ES_FRAMERATE_TYPE_CROP_1248,
  ES_FRAMERATE_TYPE_CROP_999,
  ES_FRAMERATE_TYPE_CROP_99,
  // SCALE
  ES_FRAMERATE_TYPE_SCALE_1998,
  ES_FRAMERATE_TYPE_SCALE_1498,
  ES_FRAMERATE_TYPE_SCALE_1248,
  ES_FRAMERATE_TYPE_SCALE_999,
  ES_FRAMERATE_TYPE_SCALE_99,
  // BINNING
  ES_FRAMERATE_TYPE_BINNING_2997,
  ES_FRAMERATE_TYPE_BINNING_2497,
  ES_FRAMERATE_TYPE_BINNING_1998,
  ES_FRAMERATE_TYPE_BINNING_1498,
  ES_FRAMERATE_TYPE_BINNING_1248,
  ES_FRAMERATE_TYPE_BINNING_999,
  ES_FRAMERATE_TYPE_BINNING_99,
  // SCALE & CROP
  ES_FRAMERATE_TYPE_SCALE_CROP_1998,
  ES_FRAMERATE_TYPE_SCALE_CROP_1498,
  ES_FRAMERATE_TYPE_SCALE_CROP_1248,
  ES_FRAMERATE_TYPE_SCALE_CROP_999,
  ES_FRAMERATE_TYPE_SCALE_CROP_99,

  ES_FRAMERATE_TYPE_MAX
} ES_FRAMERATE_TYPE;

typedef struct {
  uint16 lineLengthPck;
  uint16 lineLengthInck;
  uint16 frmLineLen;
  uint8 fllLshift;
  uint16 dnnMaxRunTime;
  uint16 integTime;
} esFramerateSetting;

// Globals ---------------------------------------------------------------------
extern const esI2C_RegisterData gIMX500_sensor_init_table[];
extern const uint16 gDefaultLMTX[ES_IMX500_ISP_LMTX_VAL_NUM];
extern const uint32 gDefaultGammaCorrection[ES_IMX500_ISP_GMC_UINT32_NUM];
extern const uint32 gDefaultYGamma[ES_IMX500_ISP_YGAMMA_UINT32_NUM];
extern const uint32 gHueGainCoef[ES_IMX500_ISP_HUE_UINT32_NUM];
extern const uint16 gLscKnotR[ES_IMX500_ISP_LSCKNOT_NUM];
extern const uint16 gLscKnotGR[ES_IMX500_ISP_LSCKNOT_NUM];
extern const uint16 gLscKnotGB[ES_IMX500_ISP_LSCKNOT_NUM];
extern const uint16 gLscKnotB[ES_IMX500_ISP_LSCKNOT_NUM];
extern const esFramerateSetting gFramerateSettings[ES_FRAMERATE_TYPE_MAX];

// Functions -------------------------------------------------------------------
ES_API_ERROR esiIMX500_Command(esDeviceHandle inDevice, const void *inImage,
                               size_t inImageSize, uint32 inFlashAddr,
                               uint8 inCMD, uint8 inTransCMD, uint8 inUpdateCMD,
                               uint8 inLoadMode, uint8 inImageType,
                               uint8 inPreWsitStatus, uint8 inPostWsitStatus,
                               uint32 inWaitTimeout);
ES_API_ERROR esiIMX500_CommandBegin(esI2C_Handle inI2C_Handle,
                                    size_t inImageSize, uint32 inFlashAddr,
                                    uint8 inCMD, uint8 inTransCMD,
                                    uint8 inUpdateCMD, uint8 inLoadMode,
                                    uint8 inImageType, uint8 *outReply_sts_cnt,
                                    size_t *outImageDivNum);
ES_API_ERROR esiIMX500_CoomandSPI_Start(int inIndex, esI2C_Handle inI2C_Handle,
                                        uint8 *ioReply_sts_cnt,
                                        uint8 inWsitStatus);
ES_API_ERROR esiIMX500_CoomandSPI_Wait(esI2C_Handle inI2C_Handle,
                                       uint32 inWaitTimeout);
ES_API_ERROR esiIMX500_CommandUpdateCancel(esI2C_Handle inI2C_Handle,
                                           uint8 inReply_sts_cnt,
                                           uint32 inWaitTimeout);
ES_API_ERROR esiIMX500_CommandEnd(esI2C_Handle inI2C_Handle,
                                  uint8 inReply_sts_cnt, uint8 inWsitStatus,
                                  uint32 inWaitTimeout);
ES_API_ERROR esiIMX500_GetIVTPXCK(int inIndex, esI2C_Handle inI2C_Handle,
                                  uint32 *outIVTPXCK);

#endif  // #ifdef DEVICE_IMX500_H_
