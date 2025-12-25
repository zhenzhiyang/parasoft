#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration for building static runtime library with gcc compiler

# The following variables are used to compile the runtime source files:
CC:=cl.exe
CFLAGS:=/MD /nologo -DCPPTEST_SHARED=0
CC_COMPILE_FLAG:=/c 
CC_OUT_FLAG:=/Fo
OBJ_EXT:=obj


# The following variables are used to create the runtime library:
LIBTOOL:=lib.exe
LIBTOOL_FLAGS:=/nologo
LIBTOOL_OUT_FLAG:=/out:
LIB_PREFIX:=lib
LIB_EXT:=lib


# The following variables are used to build the test executable:
LD:=link
LDFLAGS:=/nologo /subsystem:CONSOLE
LD_OUT_FLAG:=/out:
OUT_EXT:=exe

