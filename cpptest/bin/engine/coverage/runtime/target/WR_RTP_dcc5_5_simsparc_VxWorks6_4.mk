#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration used with VxWorks RTPs and:
#  - Wind River diab-5.5 (Workbench 2.6) compiler for VxWorks-6.4 simulator
#  - Wind River diab-5.4 (Workbench 2.5) compiler for VxWorks-6.3 simulator

# Be sure to have Workbench/VxWorks environment set properly.

# The following variables are used to compile the runtime source files:
CC:=dcc
CFLAGS:=-D_VX_CPU=_VX_SIMSPARCSOLARIS -D_VX_TOOL_FAMILY=diab -D_VX_TOOL=diab "-I$(WIND_BASE)/target/usr/h/wrn/coreip" "-I$(WIND_BASE)/target/usr/h" -tSPARCFH:rtpsim -Xansi -Xforce-declarations -Xmake-dependency=0xd
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=dar
LIBTOOL_FLAGS:=-ruv
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=dplus
LDFLAGS:=-tSPARCFH:rtpsim -Xansi -Xforce-declarations -Xmake-dependency=0xd -lstlstd "-L$(WIND_BASE)/target/usr/lib/simso/SIMSPARCSOLARIS/common"
LD_OUT_FLAG:=-o 
OUT_EXT:=out

