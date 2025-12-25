#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

#Turn on special options handling for HEW
HEWOPTIONSHANDLING:=1

# The following variables are used to compile the runtime source files:
CC:=shc
CFLAGS:=-debug -cpu=sh2 -pic=1 -gbr=auto -nologo
CC_COMPILE_FLAG:=
CC_OUT_FLAG:=-obj=
OBJ_EXT:=obj


# The following variables are used to create the runtime library:
LIBTOOL:=optlnk
LIBTOOL_FLAGS:=-form=Library -nologo
LIBTOOL_OUT_FLAG:=-out=
LIB_PREFIX:=
LIB_EXT:=lib


# The following variables are used to build the test executable:
LD:=shc
LDFLAGS:=
LD_OUT_FLAG:=
OUT_EXT:=out
