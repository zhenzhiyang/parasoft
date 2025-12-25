#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration for ST40 compiler

# The following variables are used to compile the runtime source files:
CC:=sh4gcc
CFLAGS:=-fomit-frame-pointer -fno-strict-aliasing -mruntime=os21
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=sh4ar
LIBTOOL_FLAGS:=-ruv
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=sh4gcc
LDFLAGS:=-mruntime=os21 -mboard=mb317p1 -Xlinker -lm -g
LD_OUT_FLAG:=-o 
OUT_EXT:=out
