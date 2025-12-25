#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# The following variables are used to compile the runtime source files:
CC:=bcc32.exe
CFLAGS:=-DCPPTEST_SHARED=0
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=obj


# The following variables are used to create the runtime library:
LIBTOOL:=tlib.exe
LIBTOOL_FLAGS:=
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=
LIB_EXT:=LIB


# The following variables are used to build the test executable:
LD:=ilink32.exe
LDFLAGS:=-q
LD_OUT_FLAG:=-o 
OUT_EXT:=exe
