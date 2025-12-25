#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration for ARM C/C++ Compiler 5.0

# Be sure to have environment variable ARMCC50INC defined already

# The following variables are used to compile the runtime source files:
CC:=armcc
CFLAGS:=-I"$(ARMCC50INC)/" --no_depend_system_headers --exceptions
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=armar
LIBTOOL_FLAGS:=-ruv
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=armlink
LDFLAGS:=
LD_OUT_FLAG:=-o 
OUT_EXT:=out
