#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Configuration used with VxWorks DKMs and:
#  - Wind River diab-5.5 (Workbench 2.6) compiler for VxWorks-6.4 simulator
#  - Wind River diab-5.4 (Workbench 2.5) compiler for VxWorks-6.3 simulator
# ...on Sparc (SIMSPARCSOLARIS)

# Be sure to have Workbench/VxWorks environment set properly.

# The following variables are used to compile the runtime source files:
CC:=dcc
CFLAGS:=-tSPARCFH:vxworks64 -W:c:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only -Xforce-declarations "-I$(WIND_BASE)/target/h" "-I$(WIND_BASE)/target/h/wrn/coreip" -DCPU=SIMSPARCSOLARIS -DTOOL_FAMILY=diab -DTOOL=diab -D_WRS_KERNEL
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=dar
LIBTOOL_FLAGS:=-ruv
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=dld
LDFLAGS:=-tSPARCFH:vxworks64 -Xdollar-in-ident -Xforce-declarations -X -r5
LD_OUT_FLAG:=-o 
OUT_EXT:=out
