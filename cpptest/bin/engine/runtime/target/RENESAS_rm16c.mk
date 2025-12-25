#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# The following variables are used to compile the runtime source files:
CC:=nc30
CFLAGS:=-DCPPTEST_SHARED=0
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=r30


# The following variables are used to create the runtime library:
LIBTOOL:=lb30
LIBTOOL_FLAGS:=-a
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=
LIB_EXT:=lib


# The following variables are used to build the test executable:
LD:=ln30
LDFLAGS:=-l
LD_OUT_FLAG:=-o 
OUT_EXT:=x30
