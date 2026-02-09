# ----------------------------------------------------------------------
#  Macros for library
# ----------------------------------------------------------------------
SDK_DIR			= ../../../sdk
SDK_INC_DIR		= $(SDK_DIR)/include
SDK_SRC_DIR		= $(SDK_DIR)/source
SDK_DEVICE_SRC_DIR	= $(SDK_SRC_DIR)/device
SDK_DEVICE_INC_DIR	= $(SDK_SRC_DIR)/device
SDK_HAL_INC_DIR		= $(SDK_SRC_DIR)/hal/linux
SDK_HAL_SRC_DIR		= $(SDK_SRC_DIR)/hal/linux
SDK_SRC_DIRS		= $(SDK_SRC_DIR) $(SDK_DEVICE_SRC_DIR) $(SDK_HAL_SRC_DIR)
SDK_OBJS_C	= 	\
	esdk.o	\
	es_device.o	\
	es_i2c.o	\
	es_imx500.o	\
	es_module.o	\
	es_spi.o	\
	imx500.o	\
	hal_device.o	\
	hal_esdk.o	\
	hal_module.o	\
	hal_spi.o
SDK_OBJS_CPP = 	\
	hal_i2c.o	\
	hal_i2c_lin.o
SDK_SOURCES_C	= $(SDK_OBJS_C:.o=.c)
SDK_SOURCES_CPP	= $(SDK_OBJS_CPP:.o=.cpp)
SDK_DEPENDS	= $(SDK_OBJS_C:.o=.d) $(SDK_OBJS_CPP:.o=.d)
SDK_CFLAGS	= -DESDK_RASPI -DHAL_LOG_ERROR_DISABLE -DHAL_LOG_WARNING_DISABLE -DHAL_LOG_INFO_DISABLE -DHAL_LOG_DEBUG_DISABLE -DHAL_LOG_DUMP_DISABLE

SDK_NAME	= libesdk.a

# ----------------------------------------------------------------------
#  Macros for libcamera
# ----------------------------------------------------------------------
LIBCAMERA_CFLAGS	= -DHAL_USE_LIBCAMERA
LIBCAMERA_LDFLAGS	=

# ----------------------------------------------------------------------
#  Macros for Common part
# ----------------------------------------------------------------------
SOURCES		= $(SDK_SOURCES_C) $(SDK_SOURCES_CPP)
DEPENDS		= $(SDK_DEPENDS)
OBJS		= $(SDK_OBJS_C) $(SDK_OBJS_CPP)
TARGET		= $(SDK_NAME)
TARGET_LIB_DIR	= $(SDK_DIR)/lib
TARGET_DIR	= $(TARGET_LIB_DIR)/raspi_libcamera

# ----------------------------------------------------------------------
#  Build Options
# ----------------------------------------------------------------------
CXX				?= $(CROSS_COMPILE)g++
AR				?= $(CROSS_COMPILE)ar
LD				?= $(CROSS_COMPILE)$(CC)
CFLAGS		= -MD -fpic -O3 -g $(SDK_CFLAGS) $(LIBCAMERA_CFLAGS)
LDFLAGS 	=
#INCLUDES	= -I /usr/include -I $(SDK_INC_DIR) -I $(SDK_HAL_INC_DIR) -I $(SDK_DEVICE_INC_DIR)
INCLUDES	= -I $(SDK_INC_DIR) -I $(SDK_HAL_INC_DIR) -I $(SDK_DEVICE_INC_DIR)
VPATH		= $(SDK_SRC_DIRS)

# ----------------------------------------------------------------------
#  Default Rules
# ----------------------------------------------------------------------
.c.o:
	$(CXX) $(CFLAGS) $(INCLUDES) -o $@ -c $<

.c.d:
	$(CXX) $(CFLAGS) $(INCLUDES) -o $@ -c $<

.cpp.o:
	$(CXX) $(CFLAGS) $(INCLUDES) -o $@ -c $<

.cpp.d:
	$(CXX) $(CFLAGS) $(INCLUDES) -o $@ -c $<

# ----------------------------------------------------------------------
#  Build Rules
# ----------------------------------------------------------------------
all: $(TARGET)

$(DEPENDS) : $(SOURCES)

$(TARGET) : $(OBJS)
	$(AR) r $(TARGET) $(OBJS)
	@if [ ! -d $(TARGET_LIB_DIR) ]; then \
		mkdir $(TARGET_LIB_DIR); \
	fi
	@if [ ! -d $(TARGET_DIR) ]; then \
		mkdir $(TARGET_DIR); \
	fi
	cp $(TARGET) $(TARGET_DIR)/$(TARGET)

.PHONY : clean depend
clean:
	$(RM) $(TARGET) $(OBJS) $(DEPENDS)
	$(RM) $(TARGET_DIR)/$(TARGET)

-include $(DEPENDS)
