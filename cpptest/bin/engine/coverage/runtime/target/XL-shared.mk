#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration for building dynamic runtime library with IBM XL compiler

# The following variables are used to compile the runtime source files:
CC:=xlc_r
CFLAGS:=-DCPPTEST_SHARED=1
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=xlc_r
LIBTOOL_FLAGS:=-qmkshrobj -Wl,-bM:SRE -Wl,-bsymbolic -Wl,-bautoexp -lpthread
LIBTOOL_OUT_FLAG:=-o 
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=xlc_r
LDFLAGS:=-Wl,-brtl -lpthread
LD_OUT_FLAG:=-o 
OUT_EXT:=out

