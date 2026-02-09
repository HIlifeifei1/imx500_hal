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
  \file     es_capture.h
  \version  1.0.0
  \brief    Image capture related functions (Image Capture Interface)
*/

#ifndef E_SDK_CAPTURE_H_
#define E_SDK_CAPTURE_H_
#ifdef __cplusplus
extern "C" {
#endif

// Includes --------------------------------------------------------------------
#include "es_types.h"

// Typdefs ---------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  esCaptureHandle
// -----------------------------------------------------------------------------
/**
 * Handle for the image capture interface
 */
typedef const void *esCaptureHandle;

// -----------------------------------------------------------------------------
//  esCaptureFormat
// -----------------------------------------------------------------------------
/**
 * This structure holds image format information for the image capture interface
 * (see also V4L2 v4l2_pix_format structure)
 */
typedef struct {
  uint32 width;       /*!< Width of the image in pixels*/
  uint32 height;      /*!< Height of the image in pixels */
  uint32 pixelFormat; /*!< The pixel format or type of compression of the image.
                         This is a little endian four character code. */
  uint32 field;       /*!< Field order, from enum v4l2_field */
  uint32 bytesperline; /*!< Distance in bytes between the leftmost pixels in two
                          adjacent lines */
  uint32 sizeimage; /*!< Size in bytes of the buffer to hold a complete image */
  uint32 colorspace;   /*!< Image colorspace, from enum v4l2_colorspace */
  uint32 priv;         /*!< Reserved for future use */
  uint32 flags;        /*!< Reserved for future use */
  uint32 encoding;     /*!< Reserved for future use */
  uint32 quantization; /*!< Reserved for future use */
  uint32 xfer_func;    /*!< Reserved for future use */

  uint32 dnn_output_mode; /*!< DNN output mode via MIPI interface (0=disable dnn
                             output, 1=enable dnn output) */

  uint32 dnn_ch7_x; /*!< DNN output width of ch.7 (Input Tensor) */
  uint32 dnn_ch7_y; /*!< DNN output height of ch.7 (Input Tensor) */
  uint32
      dnn_ch7_vcid; /*!< DNN output virtual channel ID of ch.7 (Input Tensor) */
  uint32 dnn_ch7_dt;      /*!< DNN output data type of ch.7 (Input Tensor) */
  uint32 dnn_ch7_packing; /*!< DNN output pixel to byte packing of ch.7 (Input
                             Tensor) */

  uint32 dnn_ch8_x;       /*!< DNN output width of ch.8 (Output Tensor) */
  uint32 dnn_ch8_y;       /*!< DNN output height of ch.8 (Output Tensor) */
  uint32 dnn_ch8_vcid;    /*!< DNN output virtual channel ID of ch.8 (Output
                             Tensor) */
  uint32 dnn_ch8_dt;      /*!< DNN output data type of ch.8 (Output Tensor) */
  uint32 dnn_ch8_packing; /*!< DNN output pixel to byte packing of ch.8 (Output
                             Tensor) */

  uint32 dnn_ch6_x;       /*!< Reserved for future use */
  uint32 dnn_ch6_y;       /*!< Reserved for future use */
  uint32 dnn_ch6_vcid;    /*!< Reserved for future use */
  uint32 dnn_ch6_dt;      /*!< Reserved for future use */
  uint32 dnn_ch6_packing; /*!< Reserved for future use */

  uint32 dnn_ch9_x;       /*!< Reserved for future use */
  uint32 dnn_ch9_y;       /*!< Reserved for future use */
  uint32 dnn_ch9_vcid;    /*!< Reserved for future use */
  uint32 dnn_ch9_dt;      /*!< Reserved for future use */
  uint32 dnn_ch9_packing; /*!< Reserved for future use */

} esCaptureFormat;

// -----------------------------------------------------------------------------
//  esCaptureFract
// -----------------------------------------------------------------------------
/**
 * This structure holds a number in fractional representation for the image
 * capture interface
 */
typedef struct {
  uint32 numerator;   /*!< numerator of a fraction representation */
  uint32 denominator; /*!< denominator of a fraction representation */
} esCaptureFract;

// -----------------------------------------------------------------------------
//  esCaptureStepWise
// -----------------------------------------------------------------------------
/**
 * This structure holds min, max and step values in fractional representation
 * for the image capture interface
 */
typedef struct {
  esCaptureFract min;  /*!< minimum value in a fraction representation */
  esCaptureFract max;  /*!< maximum value in a fraction representation */
  esCaptureFract step; /*!< step value in a fraction representation */
} esCaptureStepWise;

// -----------------------------------------------------------------------------
//  esCaptureInterval
// -----------------------------------------------------------------------------
/**
 * This structure holds a frame interval values in fractional representation for
 * the image capture interface
 */
typedef struct {
  uint32 type; /*!< type */
  union {
    esCaptureFract discrete; /*!< discrete value in a fraction representation */
    esCaptureStepWise stepwise; /*!< stepwise information */
  };
} esCaptureInterval;

// Enums -----------------------------------------------------------------------
// -----------------------------------------------------------------------------
//  ES_CAP_PARAM
// -----------------------------------------------------------------------------
/**
 * This enum represents the ID of parameter that can be set/get by parameter
 * related functions
 */
typedef enum {
  ES_CAP_PARAM_UNKNOWN = 0, /*!<  */
  //
  ES_CAP_PARAM_BLACK_LEVEL = 0x0100, /*!<  */
  //
  ES_CAP_PARAM_GAIN = 0x0200,   /*!<  */
  ES_CAP_PARAM_ANALOG_GAIN,     /*!<  */
  ES_CAP_PARAM_DIGITAL_GAIN,    /*!<  */
  ES_CAP_PARAM_ANALOG_GAIN_GR,  /*!<  */
  ES_CAP_PARAM_ANALOG_GAIN_GB,  /*!<  */
  ES_CAP_PARAM_ANALOG_GAIN_R,   /*!<  */
  ES_CAP_PARAM_ANALOG_GAIN_B,   /*!<  */
  ES_CAP_PARAM_DIGITAL_GAIN_GR, /*!<  */
  ES_CAP_PARAM_DIGITAL_GAIN_GB, /*!<  */
  ES_CAP_PARAM_DIGITAL_GAIN_R,  /*!<  */
  ES_CAP_PARAM_DIGITAL_GAIN_B,  /*!<  */
  //
  ES_CAP_PARAM_EXPOSURE = 0x0300, /*!<  */
  //
  ES_CAP_PARAM_AUTO_EXPOSURE_EN = 0x1000, /*!<  */
  ES_CAP_PARAM_AUTO_GAIN_EN,              /*!<  */
  ES_CAP_PARAM_AE_ALGORITHM,              /*!<  */
  //
  ES_CAP_PARAM_AWB_EN = 0x1100, /*!<  */
  ES_CAP_PARAM_AWB_ALGORITHM,   /*!<  */
  //
  ES_CAP_PARAM_GAMMA_EN = 0x2000, /*!<  */
  ES_CAP_PARAM_GAMMA,             /*!<  */
  //
  ES_CAP_PARAM_COLOR_MATRIX_EN = 0x2100, /*!<  */
  ES_CAP_PARAM_COLOR_MATRIX,             /*!<  */
  //
  ES_CAP_PARAM_MODULE_SPECIFIC = 0x8000, /*!<  */
  ES_CAP_PARAM_DEVICE_SPECIFIC = 0x9000, /*!<  */
  ES_CAP_PARAM_UER_SPECIFIC    = 0xC000  /*!<  */
} ES_CAP_PARAM;

// Functions -------------------------------------------------------------------
/**
 * \b esCaptureOpen opens and initializes a capture interface from the specified
 * module handle.
 * The opened interface must be closed (\b esCaptureClose) when no longer
 * needed.
 *
 * @param[out]    outCapture      Opend, reday-to-use handle for the interface
 * @param[in]     inModule        Handle for the module
 * @param[in]     inIndex         Index of the capture interface
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureOpen(esCaptureHandle *outCapture, esModuleHandle inModule,
                           int inIndex);

/**
 * \b esCaptureClose closes and cleans up a capture interface opened by
 * \b esCaptureOpen.
 * The opened interface must be closed by this function when no longer needed.
 *
 * @param[in]     inCapture       Handle of the interface for closing
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureClose(esCaptureHandle inCapture);

/**
 * \b esCaptureGetNum retrieves the number of the capture interface associated
 * with the specified module handle
 *
 * @param[in]     inModule        Handle of the module
 * @param[out]    outNum          Number of capture interface
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetNum(esModuleHandle inModule, int *outNum);

/**
 * \b esCaptureGetName copies the name of the capture interface specified by an
 * index into the buffer.
 *
 * @param[in]     inModule        Handle of the module
 * @param[in]     inIndex         Index of the capture interface
 * @param[inout]  ioBufSize       Size of the buffer (The function sets the
 * length of the name copied into the buffer)
 * @param[out]    outBuf          Buffer for storing the name of the capture
 * interface (Null terminated char string)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetName(esModuleHandle inModule, int inIndex,
                              size_t *ioBufSize, char *outBuf);

/**
 * \b esCaptureGetFormatNum retrieves the number of image format associated
 * with the specified module handle
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[out]    outNum          Number of the image format
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetFormatNum(esCaptureHandle inCapture, int *outNum);

/**
 * \b esCaptureGetFormat retrieves the image format by an index.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inFormatIndex   Index of the image format to retrieve the
 * format
 * @param[out]    outFormat       Structure of the image format
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetFormat(esCaptureHandle inCapture, int inFormatIndex,
                                esCaptureFormat *outFormat);

/**
 * \b esCaptureGetIntervalNum retrieves the number of the image capturing
 * interval associated with the specified image format.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inFormatIndex   Index of the image format to retrieve the
 * interval
 * @param[out]    outNum          Number of the intervals
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetIntervalNum(esCaptureHandle inCapture,
                                     int inFormatIndex, int *outNum);

/**
 * \b esCaptureGetInterval retrieves the image capturing interval of
 * the specified image format and the interval index
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inFormatIndex   Index of the image format to retrieve the
 * interval
 * @param[in]     inIntervalIndex Index of the the interval
 * @param[out]    outInterval     Interval
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetInterval(esCaptureHandle inCapture, int inFormatIndex,
                                  int inIntervalIndex,
                                  esCaptureInterval *outInterval);

/**
 * \b esCaptureStartStream starts image capturing with the specified
 * image format and interval
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inFormat        Image format to start image capturing
 * @param[in]     inInterval      Image capturing interval
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureStartStream(esCaptureHandle inCapture,
                                  const esCaptureFormat *inFormat,
                                  const esCaptureInterval *inInterval);

/**
 * \b esCaptureStopStream stops image capturing
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureStopStream(esCaptureHandle inCapture);

/**
 * \b esCaptureGetImage copies the captured image into the buffer.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[inout]  ioImageSize     Size of the buffer (The function sets the size
 * of the image copied into the buffer)
 * @param[out]    outImage        Buffer for storing the captured image
 * @param[out]    outFrameCount   Capture time count of the captured image
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetImage(esCaptureHandle inCapture, size_t *ioImageSize,
                               void *outImage, uint32 *outFrameCount);

/**
 * \b esCaptureGetEmbeddedData copies the captured embedded data into the
 * buffer.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[inout]  ioDataSize      Size of the buffer (The function sets the size
 * of the image copied into the buffer)
 * @param[out]    outData         Buffer for storing the captured data
 * @param[out]    outDataCount    Capture time count of the captured data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetEmbeddedData(esCaptureHandle inCapture,
                                      size_t *ioDataSize, void *outData,
                                      uint32 *outDataCount);

/**
 * \b esCaptureGetImageWithEmbeddedData copies the captured image and embedded
 * data into the buffers.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[inout]  ioImageSize     Size of the image buffer (The function sets
 * the size of the image copied into the buffer)
 * @param[out]    outImage        Buffer for storing the captured image
 * @param[inout]  ioDataSize      Size of the data buffer (The function sets the
 * size of the embedded data copied into the buffer)
 * @param[out]    outData         Buffer for storing the embedded data
 * @param[out]    outFrameCount   Capture time count of the captured image
 * @param[out]    outDataCount    Capture time count of the captured data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetImageWithEmbeddedData(
    esCaptureHandle inCapture, size_t *ioImageSize, void *outImage,
    size_t *ioDataSize, void *outData, uint32 *outFrameCount,
    uint32 *outDataCount);

/**
 * \b esCaptureGetParameter retrieves the parameter specified by inParamID.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       ID of parameter to retrieve
 * @param[inout]  ioParameter     Union to store retrieved parameter (need to
 * set 'type' beforehand)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetParameter(esCaptureHandle inCapture, int inParamID,
                                   esParam *ioParameter);

/**
 * \b esCaptureSetParameter sets the parameter specified by inParamID.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       ID of parameter to retrieve
 * @param[in]     inParameter     Union to specify parameter
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureSetParameter(esCaptureHandle inCapture, int inParamID,
                                   esParam inParameter);

/**
 * \b esCaptureGetParameterDefault retrieves the default value of the parameter
 * specified by inParamID.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       ID of parameter to retrieve
 * @param[inout]  ioParameter     Union to store retrieved default parameter
 * (need to set 'type' beforehand)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetParameterDefault(esCaptureHandle inCapture,
                                          int inParamID, esParam *ioParameter);

/**
 * \b esCaptureGetParameterMin retrieves the minimum value of the parameter
 * specified by inParamID.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       ID of parameter to retrieve
 * @param[inout]  ioParameter     Union to store retrieved the minimum value of
 * the parameter (need to set 'type' beforehand)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetParameterMin(esCaptureHandle inCapture, int inParamID,
                                      esParam *ioParameter);

/**
 * \b esCaptureGetParameterMin retrieves the maximum value of the parameter
 * specified by inParamID.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       ID of parameter to retrieve
 * @param[inout]  ioParameter     Union to store retrieved the maximum value of
 * the parameter (need to set 'type' beforehand)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetParameterMax(esCaptureHandle inCapture, int inParamID,
                                      esParam *ioParameter);

/**
 * \b esCaptureGetRawParameter retrieves the raw parameter specified by
 * inParamID.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       ID of parameter to retrieve
 * @param[inout]  ioParameter     Union to store retrieved raw parameter (need
 * to set 'type' beforehand)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetRawParameter(esCaptureHandle inCapture, int inParamID,
                                      esParam *ioParameter);

/**
 * \b esCaptureSetRawParameter sets the raw parameter specified by inParamID.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       ID of parameter to retrieve
 * @param[in]     inParameter     Union to specify raw parameter
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureSetRawParameter(esCaptureHandle inCapture, int inParamID,
                                      esParam inParameter);

/**
 * \b esCaptureGetRawParameterDefault retrieves the default value of the raw
 * parameter specified by inParamID.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       ID of parameter to retrieve
 * @param[inout]  ioParameter     Union to store retrieved default raw parameter
 * (need to set 'type' beforehand)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetRawParameterDefault(esCaptureHandle inCapture,
                                             int inParamID,
                                             esParam *ioParameter);

/**
 * \b esCaptureGetRawParameterMin retrieves the minimum value of the raw
 * parameter specified by inParamID.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       ID of parameter to retrieve
 * @param[inout]  ioParameter     Union to store retrieved the minimum value of
 * the raw parameter (need to set 'type' beforehand)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetRawParameterMin(esCaptureHandle inCapture,
                                         int inParamID, esParam *ioParameter);

/**
 * \b esCaptureGetRawParameterMax retrieves the maximum raw value of the
 * parameter specified by inParamID.
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       ID of parameter to retrieve
 * @param[inout]  ioParameter     Union to store retrieved the maximum value of
 * the raw parameter (need to set 'type' beforehand)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetRawParameterMax(esCaptureHandle inCapture,
                                         int inParamID, esParam *ioParameter);

/**
 * \b esCaptureGetNextAvailParam retrieves the next available parameter ID.
 * The first available parameter ID can be retrieved by specifying
 * ES_CAP_PARAM_UNKNOWN
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[inout]  ioParamID       Available parameter ID
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esCaptureGetNextAvailParam(esCaptureHandle inCapture,
                                        int *ioParamID);

/**
 * \b esCaptureIsParamAvailable checks whether the specified parameter ID is
 * available or not
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       Available parameter ID
 * @param[out]    outAvilable     Available or not
 * @return        Returns true if the specifiedd parameter is available
 */
ES_API_ERROR esCaptureIsParamAvailable(esCaptureHandle inCapture, int inParamID,
                                       bool *outAvilable);

/**
 * \b esCaptureIsParamReadOnly checks whether the specified parameter ID is
 * read only or not
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       Available parameter ID
 * @param[out]    outReadOnly     Read only or not
 * @return        Returns true if the specifiedd parameter is read only
 */
ES_API_ERROR esCaptureIsParamReadOnly(esCaptureHandle inCapture, int inParamID,
                                      bool *outReadOnly);

/**
 * \b esCaptureIsParamWriteOnly checks whether the specified parameter ID is
 * read only or not
 *
 * @param[in]     inCapture       Handle of the capture interface
 * @param[in]     inParamID       Available parameter ID
 * @param[out]    outWriteOnly    Write only or not
 * @return        Returns true if the specifiedd parameter is write only
 */
ES_API_ERROR esCaptureIsParamWriteOnly(esCaptureHandle inCapture, int inParamID,
                                       bool *outWriteOnly);

#ifdef __cplusplus
}
#endif
#endif  // E_SDK_CAPTURE_H_
