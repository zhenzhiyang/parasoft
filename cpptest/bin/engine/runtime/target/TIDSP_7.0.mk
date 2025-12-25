#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for Texas Instruments TMS320C2x/C2xx/C5xC C Compiler Shell (7.0).
# Modify it to fit your projects build flags.

# Be sure to have environment variable TI_DIR defined already (it shall be if you want to use TIC properly)

# The following variables are used to compile the runtime source files:

CC:=dspcl
CFLAGS:=-i"$(TI_DIR)" -v2xx
CC_COMPILE_FLAG:=-c 
#CC_OUT_FLAG:=
CC_OUT_DIR_FLAG:=-fr=
OBJ_EXT:=obj


# The following variables are used to create the runtime library:
LIBTOOL:=dspar
LIBTOOL_FLAGS:=-a
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=
LIB_EXT:=lib


# The following variables are used to build the test executable:
LD:=dsplnk
LDFLAGS:=-q -c -x -l"$(TI_DIR)/rts2xx.lib"
LD_OUT_FLAG:=-o 
OUT_EXT:=out
