#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for GCC for Tricore.
# Modify it to fit your projects build flags.

# The following variables are used to compile the runtime source files:
CC:=tricore-gcc
CFLAGS:=-mcpu=tc27xx 
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=tricore-ar
LIBTOOL_FLAGS:=-ruv
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=tricore-gcc
LDFLAGS:=
LD_OUT_FLAG:=-o 
OUT_EXT:=out
