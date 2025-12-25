#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for Texas Instruments ARM C/C++ Compiler 7
# Modify it to fit your projects build flags.

# Be sure to have environment variable TI_DIR defined already (it shall be if you want to use TIC properly)

# The following variables are used to compile the runtime source files:

CC:=arm-none-eabi-gcc
CFLAGS:=
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o
OBJ_EXT:=o

# The following variables are used to create the runtime library:
LIBTOOL:=arm-none-eabi-ar
LIBTOOL_FLAGS:=-ru
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=arm-none-eabi-gcc
LDFLAGS:=
LD_OUT_FLAG:=-o 
OUT_EXT:=out
