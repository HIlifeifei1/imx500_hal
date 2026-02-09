# Copyright 2022 Sony Semiconductor Solutions Corporation.
#
# This is UNPUBLISHED PROPRIETARY SOURCE CODE of Sony Semiconductor
# Solutions Corporation.
# No part of this file may be copied, modified, sold, and distributed in any
# form or by any means without prior explicit permission in writing from
# Sony Semiconductor Solutions Corporation.

cmake_minimum_required(VERSION 3.15)
project(imx500_hal CXX)

set(ESDK_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/eSDK_RasPi_libcamera/src)

add_custom_target(esdk COMMAND make
  WORKING_DIRECTORY ${ESDK_SRC_DIR}/builds/raspi_libcamera/eSDK
)

add_library(${PROJECT_NAME} SHARED
  src/imx500_hal.cpp)

target_include_directories(${PROJECT_NAME} PRIVATE
  ${ESDK_SRC_DIR}/sdk/include)

target_link_libraries(${PROJECT_NAME}
  ${ESDK_SRC_DIR}/sdk/lib/raspi_libcamera/libesdk.a
  -Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/imx500_hal.map)

set_target_properties(${PROJECT_NAME} PROPERTIES
  POSITION_INDEPENDENT_CODE ON
  CXX_STANDARD 14
  CXX_STANDARD_REQUIRED YES
  CXX_EXTENSIONS NO
)

install(TARGETS ${PROJECT_NAME} DESTINATION lib)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/src/imx500_hal.h
  DESTINATION include/imx500_hal)
