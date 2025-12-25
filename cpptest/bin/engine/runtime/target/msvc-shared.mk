#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration for building static runtime library with gcc compiler

# The following variables are used to compile the runtime source files:
CC:=cl.exe
CFLAGS:=/MD /DCPPTEST_SHARED=1 /nologo
CC_COMPILE_FLAG:=/c 
CC_OUT_FLAG:=/Fo
OBJ_EXT:=obj


# The following variables are used to create the runtime library:
LIBTOOL:=link.exe
LIBTOOL_FLAGS:=/dll /nologo /out:"$(OUT_DIR)/$(LIB_NAME).dll"
LIBTOOL_OUT_FLAG:=/implib:
DLL_OUT_FLAG:=
LIB_PREFIX:=
LIB_EXT:=lib


# The following variables are used to build the test executable:
LD:=link
LDFLAGS:=/nologo /subsystem:CONSOLE
LD_OUT_FLAG:=/out:
OUT_EXT:=exe

