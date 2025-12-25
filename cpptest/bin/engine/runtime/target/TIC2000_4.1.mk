#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for Texas Instruments TMS320C2000 C/C++ Compiler (TIC 4.1).
# Modify it to fit your projects build flags.

# Be sure to have environment variable TI_DIR defined already (it shall be if you want to use TIC properly)

# The following variables are used to compile the runtime source files:

CC:=cl2000
CFLAGS:=-i"$(TI_DIR)/c2000/csl/include" -i"$(TI_DIR)/c2000/xdais/include" -i"$(TI_DIR)/c2000/cgtools/include" -i"$(TI_DIR)/c2000/rtdx/include" -i"$(TI_DIR)/c2000/bios/include" -v28
CC_COMPILE_FLAG:=-c 
#CC_OUT_FLAG:=
CC_OUT_DIR_FLAG:=-fr=
OBJ_EXT:=obj


# The following variables are used to create the runtime library:
LIBTOOL:=ar2000
LIBTOOL_FLAGS:=-a
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=
LIB_EXT:=lib


# The following variables are used to build the test executable:
LD:=lnk2000
LDFLAGS:=-q -c -x -l"$(TI_DIR)/c2000/cgtools/lib/rts2800.lib"
LD_OUT_FLAG:=-o 
OUT_EXT:=out
