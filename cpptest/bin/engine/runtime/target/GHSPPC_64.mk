#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Common makefile configuration template for GHS MULTI for PPC.
# Modify it to fit your projects build flags.

# The following variables are used to compile the runtime source files:

CC:=ccppc
CFLAGS:= -ppc64 -cpu=ppc970
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o

# The following variables are used to create the runtime library:
LIBTOOL:=ax
LIBTOOL_FLAGS:=rC
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=ccppc
LDFLAGS:=
LD_OUT_FLAG:=-o 
OUT_EXT:=out
