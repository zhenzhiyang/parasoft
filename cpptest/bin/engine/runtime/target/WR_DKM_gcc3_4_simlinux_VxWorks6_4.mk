#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration used with VxWorks DKMs and Wind River gcc-3.3 & gcc-3.4
# (Workbench 2.5, 2.6) compiler for VxWorks-6.3 or 6.4 simulator
# ...on Linux (SIMLINUX)

# Be sure to have Workbench/VxWorks environment set properly.

# The following variables are used to compile the runtime source files:
CC:=ccpentium
CFLAGS:=-DCPU=SIMLINUX -DTOOL_FAMILY=gnu -DTOOL=gnu -D_WRS_KERNEL -I"$(WIND_BASE)/target/h/wrn/coreip" -I"$(WIND_BASE)/target/h" -mtune=i486 -ansi -march=i486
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
LDFLAGS:=-r -nostdlib -Wl,-X
LD_OUT_FLAG:=-o 
OUT_EXT:=out

