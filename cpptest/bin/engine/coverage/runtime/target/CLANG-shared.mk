#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration for building dynamic runtime library with the clang compiler

# The following variables are used to compile the runtime source files:
CC:=clang
CFLAGS:=-fPIC -DCPPTEST_SHARED=1
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=clang
LIBTOOL_FLAGS:=-shared
LIBTOOL_OUT_FLAG:=-o 
LIB_PREFIX:=lib
LIB_EXT:=so


# The following variables are used to build the test executable:
LD:=clang
LDFLAGS:=-shared
LD_OUT_FLAG:=-o 
OUT_EXT:=out

