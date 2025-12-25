#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# The following variables are used to compile the runtime source files:
CC:=arm-none-linux-gnueabi-gcc
CFLAGS:=-DCPPTEST_SHARED=0
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=arm-none-linux-gnueabi-ar
LIBTOOL_FLAGS:=-ru
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=arm-none-linux-gnueabi-gcc
LDFLAGS:=
LD_OUT_FLAG:=-o 
OUT_EXT:=out
