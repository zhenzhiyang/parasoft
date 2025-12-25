#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration for IAR C/C++ Compilers for Renesas RX

# Be sure to have environment variable EW_DIR defined and the "$(EW_DIR)/rx/bin" directory on path.

# The following variables are used to compile the runtime source files:
CC:=iccrx
CFLAGS:="--dlib_config=full" --silent
CC_COMPILE_FLAG:=
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=iarchive
LIBTOOL_FLAGS:=--create
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=ilinkrx
LDFLAGS:=
LD_OUT_FLAG:=-o 
OUT_EXT:=out
