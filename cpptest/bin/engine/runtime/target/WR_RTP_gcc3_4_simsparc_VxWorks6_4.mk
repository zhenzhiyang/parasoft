#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration used with VxWorks RTPs and Wind River gcc-3.3 & gcc-3.4
# (Workbench 2.5, 2.6) compiler for VxWorks-6.3 or 6.4 simulator

# Be sure to have Workbench/VxWorks environment set properly.

# The following variables are used to compile the runtime source files:
CC:=ccsparc
CFLAGS:=-ansi -mrtp -Wall "-I$(WIND_BASE)/target/usr/h" "-I$(WIND_BASE)/target/usr/h/wrn/coreip" -D_VX_CPU=_VX_SIMSPARCSOLARIS -D_VX_TOOL_FAMILY=gnu -D_VX_TOOL=gnu
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=arsparc
LIBTOOL_FLAGS:=-ruv
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=ccsparc
LDFLAGS:=-ansi -mrtp -Wall -lstdc++ "-L$(WIND_BASE)/target/usr/lib/simso/SIMSPARCSOLARIS/common" -Wl,--start-group -Wl,--end-group
LD_OUT_FLAG:=-o 
OUT_EXT:=out

