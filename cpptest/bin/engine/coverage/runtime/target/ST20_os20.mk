#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration for ST20 Embedded Toolset

# The following variables are used to compile the runtime source files:
CC:=st20cc
CFLAGS:=-c -c2 -runtime os20
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=tco


# The following variables are used to create the runtime library:
LIBTOOL:=ar
LIBTOOL_FLAGS:=-ruv
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=lib


# The following variables are used to build the test executable:
LD:=st20cc
LDFLAGS:=-c2 -runtime os20
LD_OUT_FLAG:=-o 
OUT_EXT:=lku
