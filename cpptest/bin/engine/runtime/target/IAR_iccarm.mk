#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration for IAR ICCARM C/C++ Compiler versions newer or equal v. 6.1x

# Be sure to have environment variable EW_DIR defined and the "$(EW_DIR)/arm/bin" directory on path.

# The following variables are used to compile the runtime source files:
CC:=iccarm
CFLAGS:=--cpu=ARM7TDMI --fpu=None --thumb "--dlib_config=$(EW_DIR)\arm\INC\c\DLib_Config_Full.h" "-I$(EW_DIR)\arm\INC\c" --silent
CC_COMPILE_FLAG:=
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=ar
LIBTOOL_FLAGS:=-ru
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=ilinkarm
LDFLAGS:=
LD_OUT_FLAG:=-o 
OUT_EXT:=out
