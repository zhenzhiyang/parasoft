#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for Altium TASKING Vx-toolset for TriCore C/C++ Compiler.
# Modify it to fit your projects build flags.
 
# The following variables are used to compile the runtime source files:

CC:=cctc
CFLAGS:=-c
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=artc
LIBTOOL_FLAGS:=-ruv
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=ltc
LDFLAGS:=
LD_OUT_FLAG:=-o 
OUT_EXT:=elf
