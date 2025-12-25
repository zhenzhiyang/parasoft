#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration used with VxWorks RTPs and Wind River gcc-3.3 & gcc-3.4
# (Workbench 2.5, 2.6) compiler for VxWorks-6.3 or 6.4 simulator

# Be sure to have Workbench/VxWorks environment set properly.

# The following variables are used to compile the runtime source files:
CC:=ccpentium
CFLAGS:=-D_VX_CPU=_VX_SIMPENTIUM -D_VX_TOOL_FAMILY=gnu -D_VX_TOOL=gnu -I"$(WIND_BASE)/target/usr/h/wrn/coreip" -I"$(WIND_BASE)/target/usr/h" -mtune=i486 -ansi -march=i486 -mrtp
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=arpentium
LIBTOOL_FLAGS:=-ruv
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=ccpentium
LDFLAGS:=-lstdc++ -L"$(WIND_BASE)/target/usr/lib/simpentium/SIMPENTIUM/common" -Wl,--start-group -Wl,--end-group
LD_OUT_FLAG:=-o 
OUT_EXT:=out

