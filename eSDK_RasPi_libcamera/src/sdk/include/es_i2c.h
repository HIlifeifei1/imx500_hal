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
  \file     es_i2c.h
  \version  1.0.0
  \brief    I2C bus access functions (I2C bus access interface)
*/

#ifndef E_SDK_I2C_H_
#define E_SDK_I2C_H_
#ifdef __cplusplus
extern "C" {
#endif

// Includes --------------------------------------------------------------------
#include "es_types.h"

// Types -----------------------------------------------------------------------
/**
 * Handle for the I2C bus
 */
typedef const void *esI2C_Handle;

/**
 * This structure holds necessary information for I2C combined read/write
 * operations
 */
typedef struct {
  bool isRead;    /*!< Set this flag, if the operation is read */
  uint16 address; /*!< i2c slave address */
  uint8 *data;    /*!< Pointer to data */
  size_t size;    /*!< Size of data */
} esI2C_Transaction;

/**
 * This structure holds necessary information for writing i2c register
 */
typedef struct {
  uint16 address;
  uint16 data;
} esI2C_RegisterData;

#define ES_I2C_REG_DATA_TABLE_EOT 0xFFFF
#define ES_REGISTER_TABLE_MAX_NUM (16 * 1024 * 1024)  // 16M entries

// Functions -------------------------------------------------------------------
/**
 * \b esI2C_Open opens and initializes a i2c bus from the specified
 * module handle.
 * The opened bus must be closed (\b esI2C_Close) when no longer needed.
 *
 * @param[out]    outI2C          Opend, reday-to-use handle for the i2c bus
 * @param[in]     inModule        Handle for the module
 * @param[in]     inIndex         Index of the i2c bus
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success ES_RESULT_HANDLE_ALREADY_OPENED means that the i2c bus is already
 *                opened. In this case, the function set a valid handle to
 * outI2C
 */
ES_API_ERROR esI2C_Open(esI2C_Handle *outI2C, esModuleHandle inModule,
                        int inIndex);

/**
 * \b esI2C_Close closes and cleans up a i2c bus opened by
 * \b esI2C_Open.
 * The opened bus must be closed by this function when no longer needed.
 *
 * @param[in]     inI2C           Handle of the i2c bus for closing
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_Close(esI2C_Handle inI2C);

/**
 * \b esI2C_GetNum retrieves the number of the i2c bus associated
 * with the specified module handle
 *
 * @param[in]     inModule        Handle of the module
 * @param[out]    outNum          Number of the bus
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_GetNum(esModuleHandle inModule, int *outNum);

/**
 * \b esI2C_GetName copies the name of the i2c bus specified by an index into
 * the buffer.
 *
 * @param[in]     inModule        Handle of the module
 * @param[in]     inIndex         Index of the i2c bus
 * @param[inout]  ioBufSize       Size of the buffer (The function sets the
 * length of the name copied into the buffer)
 * @param[out]    outBuf          Buffer for storing the name of the device
 * (Null terminated char string)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_GetName(esModuleHandle inModule, int inIndex,
                           size_t *ioBufSize, char *outBuf);

/**
 * \b esI2C_Write writes data to the i2c slave device specified by the
 * inSlaveAddr
 *
 * @param[in]     inI2C           Handle of the i2c bus
 * @param[in]     inSlaveAddr     I2C slave address
 * @param[in]     inData          Data to write
 * @param[in]     inByteCount     Write size in byte
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_Write(esI2C_Handle inI2C, uint16 inSlaveAddr,
                         const uint8 *inData, size_t inByteCount);

/**
 * \b esI2C_Read reads data from the i2c slave device and copies received data
 * into outData
 *
 * @param[in]     inI2C           Handle of the i2c bus
 * @param[in]     inSlaveAddr     I2C slave address
 * @param[out]    outData         Buffer to store read data
 * @param[in]     inByteCount     Read size in byte
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_Read(esI2C_Handle inI2C, uint16 inSlaveAddr, uint8 *outData,
                        size_t inByteCount);

/**
 * \b esI2C_ReadWrite performs combined read/write transactions on the specified
 * i2c bus
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     ioTransaction     List of i2c transaction
 * @param[in]     inTransactionNum  number of transactions
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_ReadWrite(esI2C_Handle inI2C,
                             esI2C_Transaction *ioTransaction,
                             size_t inTransactionNum);

// Register access related functions
/**
 * \b esI2C_ReadRegister performs register read on the specified
 * i2c bus (Addr : 16bit, Data : 8bit)
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[out]    outData           Buffer to store read data (uint8)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_ReadRegister(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                uint16 inRegAddr, uint8 *outData);

// Register access related functions
/**
 * \b esI2C_ReadRegister16 performs register read on the specified
 * i2c bus (Addr : 16bit, Data : 16bit)
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[out]    outData           Buffer to store read data (uint16)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_ReadRegister16(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                  uint16 inRegAddr, uint16 *outData);

// Register access related functions
/**
 * \b esI2C_ReadRegister16 performs register read on the specified
 * i2c bus (Addr : 16bit, Data : 32bit)
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[out]    outData           Buffer to store read data (uint32)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_ReadRegister32(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                  uint16 inRegAddr, uint32 *outData);

/**
 * \b esI2C_ReadRegisterA8 performs register read on the specified
 * i2c bus (Addr : 16bit, Data : 8bit)
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[out]    outData           Buffer to store read data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_ReadRegisterA8(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                  uint8 inRegAddr, uint8 *outData);

/**
 * \b esI2C_ReadRegisterEx performs register read on the specified
 * i2c bus
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[in]     inRegAddrSize     Size of the register address data
 * (1/2/4/-2/-4 only. minus means flip endian)
 * @param[out]    outData           Buffer to store read data
 * @param[in]     inSize            Read size in byte  (1/2/4/-2/-4 only. minus
 * means flip endian)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_ReadRegisterEx(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                  const uint32 inRegAddr, int8 inRegAddrSize,
                                  void *outData, int8 inSize);

/**
 * \b esI2C_WriteRegister performs register write on the specified
 * i2c bus (Addr : 16bit, Data : 8bit)
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[out]    inData            Buffer to store write data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_WriteRegister(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                 uint16 inRegAddr, uint8 inData);

/**
 * \b esI2C_WriteRegister16 performs register write on the specified
 * i2c bus (Addr : 16bit, Data : 16bit)
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[out]    inData            Buffer to store write data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_WriteRegister16(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                   uint16 inRegAddr, uint16 inData);

/**
 * \b esI2C_WriteRegister32 performs register write on the specified
 * i2c bus (Addr : 16bit, Data : 32bit)
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[out]    inData            Buffer to store write data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_WriteRegister32(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                   uint16 inRegAddr, uint32 inData);

/**
 * \b esI2C_WriteRegisterA8 performs register write on the specified
 * i2c bus (Addr : 8bit, Data : 8bit)
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[out]    inData            Buffer to store write data
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_WriteRegisterA8(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                   uint8 inRegAddr, uint8 inData);

/**
 * \b esI2C_WriteRegisterEx performs register write on the specified
 * i2c bus
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[in]     inRegAddrSize     Size of the register address data
 * (1/2/4/-2/-4 only. minus means flip endian)
 * @param[out]    inData            Buffer to store write data
 * @param[in]     inSize            Read size in byte (1/2/4/-2/-4 only. minus
 * means flip endian)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_WriteRegisterEx(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                   uint32 inRegAddr, int8 inRegAddrSize,
                                   const void *inData, int8 inSize);

/**
 * \b esI2C_WaitRegister waits for changing the register value to the specified
 * value
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[in]     inData            Register value to wait
 * @param[in]     inTimeout         Wait timeout [ms]
 * @param[in]     inInterval        Polling interval [ms]
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_WaitRegister(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                uint16 inRegAddr, uint8 inData,
                                uint32 inTimeout, uint32 inInterval);

/**
 * \b esI2C_WaitRegisterA8 waits for changing the register value to the
 * specified value
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[in]     inData            Register value to wait
 * @param[in]     inTimeout         Wait timeout [ms]
 * @param[in]     inInterval        Polling interval [ms]
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_WaitRegisterA8(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                  uint8 inRegAddr, uint8 inData,
                                  uint32 inTimeout, uint32 inInterval);

/**
 * \b esI2C_WaitRegisterEx waits for changing the register value to the
 * specified value
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inRegAddr         Register address data
 * @param[in]     inRegAddrSize     Size of the register address data
 * (1/2/4/-2/-4 only. minus means flip endian)
 * @param[in]     inData            Register value to wait
 * @param[in]     inSize            Read size in byte (1/2/4/-2/-4 only. minus
 * means flip endian)
 * @param[in]     inTimeout         Wait timeout [ms]
 * @param[in]     inInterval        Polling interval [ms]
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_WaitRegisterEx(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                  uint32 inRegAddr, int8 inRegAddrSize,
                                  const void *inData, int8 inSize,
                                  uint32 inTimeout, uint32 inInterval);

/**
 * \b esI2C_WriteRegisterTable performs register writes using the register table
 * on the specified i2c bus (Addr : 16bit, Data : 8bit)
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inTable           Pointer for the register table (list of
 * esI2C_RegisterData)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_WriteRegisterTable(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                      const esI2C_RegisterData *inTable);

/**
 * \b esI2C_WriteRegisterTableA8 performs register writes using the register
 * table on the specified i2c bus (Addr : 8bit, Data : 8bit)
 *
 * @param[in]     inI2C             Handle of the i2c bus
 * @param[in]     inSlaveAddr       I2C slave address
 * @param[in]     inTable           Pointer for the register table (list of
 * esI2C_RegisterData)
 * @return        Result code for the function. Returns ES_SUCCESS (0) on
 * success
 */
ES_API_ERROR esI2C_WriteRegisterTableA8(esI2C_Handle inI2C, uint16 inSlaveAddr,
                                        const esI2C_RegisterData *inTable);

ES_API_ERROR hal_IMX500_DBG_SetNotificationFunctionDLog(void (*inFunc)(void *));
ES_API_ERROR esI2C_DBG_SetPrintI2C(bool isDbg);

#ifdef __cplusplus
}
#endif
#endif  // E_SDK_I2C_H_
