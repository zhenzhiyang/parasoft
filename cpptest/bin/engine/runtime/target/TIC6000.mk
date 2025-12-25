#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for Texas Instruments TMS320C6x C/C++ Compiler.
# Modify it to fit your projects build flags.

# Set the C6X_C_DIR variable (see manual).

# The following variables are used to compile the runtime source files:

CC:=cl6x
CFLAGS:=
CC_COMPILE_FLAG:=-c 
#CC_OUT_FLAG:=
CC_OUT_DIR_FLAG:=-fr=
OBJ_EXT:=obj

# The following variables are used to create the runtime library:
LIBTOOL:=ar6x
LIBTOOL_FLAGS:=-a
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=
LIB_EXT:=lib


# The following variables are used to build the test executable:
LD:=lnk6x
LDFLAGS:=-q -c -x
LD_OUT_FLAG:=-o 
OUT_EXT:=out
