#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration used with VxWorks Wind River llvm 8.0.0.2 (Workbench 4.0)
# compiler for VxWorks-7.0 simulator

# Be sure to have Workbench/VxWorks environment set properly.

# The following variables are used to compile the runtime source files:
CC:=clang
CFLAGS:=-D_VX_TOOL_FAMILY=llvm -D_VX_TOOL=llvm -D__VXWORKS__ -D__vxworks
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=arpentium
LIBTOOL_FLAGS:=-ruv
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=ldpentium
LDFLAGS:=--start-group --as-needed -lc -lc_internal -llvm -lcplusplus -lllvmcplus -ldl --end-group
LD_OUT_FLAG:=-o 
OUT_EXT:=out

