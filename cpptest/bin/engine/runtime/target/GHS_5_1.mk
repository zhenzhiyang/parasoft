#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for GHS Multi 5.1 for V850.
# Modify it to fit your projects build flags.

# The following variables are used to compile the runtime source files:

CC:=ccv850
CFLAGS:=
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o

# The following variables are used to create the runtime library:
LIBTOOL:=ax
LIBTOOL_FLAGS:=-r
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=ccv850
LDFLAGS:=
LD_OUT_FLAG:=-o 
OUT_EXT:=out
