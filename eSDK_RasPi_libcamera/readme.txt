eSDK for Raspberry Pi libcamera Release Notes

Release: eSDK for Raspberry Pi libcamera 1.0.44 (FF9 Release)
Date:    2021/10/20

0. About
This is the release for updating the libcamera.
(libcamera_imx500_c7ae5a50.tgz)

Build environment     : "2020-08-20-raspios-buster-arm64-lite"
Linux Kernel version  : 5.10.52-v8+
libcamera commit hash : c7ae5a50c10de1e790855d66842192c766da4dd3
                        (Short hash : c7ae5a50)

1.  API Modifications
  None

2. Added APIs
  None

3. Fixed Issues
  Updated example/raspi_libcamera/capture to accommodate libcamera changes
  made between d4043011 and c7ae5a50

4. How to use sdk/lib/raspi_libcamera/libeSDK.a
There are sample programs under the "examples" directory.
Please refer those examples first.
  example/raspi_libcamera/capture
  example/raspi_libcamera/eeprom_read
  example/raspi_libcamera/flash_boot
  example/raspi_libcamera/flash_update
  example/raspi_libcamera/i2cread
  example/raspi_libcamera/i2cwrite
  example/raspi_libcamera/led
  example/raspi_libcamera/rst_sw
  example/raspi_libcamera/spi_boot

 4.1 How to build examples
    cd example/raspi_libcamera/flash_boot
    make

5. How to build the eSDK from the source code
    cd src/builds/raspi_libcamera/eSDK
    make

  After the build, the library will be generated at the following location
  src/sdk/lib/raspi_libcamera

--------------------------------------------------------------------------------
Lucid Vision Labs
