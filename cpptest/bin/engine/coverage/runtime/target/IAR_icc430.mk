#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration for IAR MSP430 C/C++ compilers

# Be sure to have environment variable EW_DIR defined and the "$(EW_DIR)/430/bin" directory on path.

# The following variables are used to compile the runtime source files:
CC:=icc430
CFLAGS:=-D__MSP430GENERIC__ -e --dlib_config "$(EW_DIR)\430\LIB\DLIB\dl430ff.h" --silent
CC_COMPILE_FLAG:=
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=xar
LIBTOOL_FLAGS:=
LIBTOOL_OUT_FLAG:=-o 
LIB_PREFIX:=
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=xlink
LDFLAGS:=-f "$(EW_DIR)\430\CONFIG\lnk430.xcl" -D_STACK_SIZE=800 -rt "$(EW_DIR)\430\LIB\DLIB\dl430ff.r43" -D_DATA16_HEAP_SIZE=500 -s __program_start
LD_OUT_FLAG:=-o 
OUT_EXT:=r43
