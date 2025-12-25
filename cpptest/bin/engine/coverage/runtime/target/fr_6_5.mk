#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration for building runtime library with FR Softune compiler

#Turn on special options handling for FUJITSU FR SOFTUNE
FR_SOFTUNE_OPTIONSHANDLING:=1

# The following variables are used to compile the runtime source files:
CC:=fcc911s
CFLAGS:= -cpu MB91V240
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=obj


# The following variables are used to create the runtime library:
LIBTOOL:=flibs
LIBTOOL_FLAGS:=-cpu MB91V240
LIBTOOL_OUT_FLAG:=
LIBTOOL_INPUT_FLAG:=-r
LIB_PREFIX:=
LIB_EXT:=lib


# The following variables are used to build the test executable:
LD:=flnk911s
LDFLAGS:=-cpu MB91V240
LD_OUT_FLAG:=-o
OUT_EXT:=abs
