#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for Texas Instruments TMS470 C/C++ Compiler 4.9.X
# Modify it to fit your projects build flags.

# Be sure to have environment variable TI_DIR defined already (it shall be if you want to use TIC properly)

# The following variables are used to compile the runtime source files:

CC:=cl470
CFLAGS:=-i"$(TI_DIR)/ccsv5/tools/compiler/tms470/include"
CC_COMPILE_FLAG:=-c -mv7M3 --abi=ti_arm9_abi --printf_support=full 
#CC_OUT_FLAG:=
CC_OUT_DIR_FLAG:=-fr=
OBJ_EXT:=obj

# The following variables are used to create the runtime library:
LIBTOOL:=ar470
LIBTOOL_FLAGS:=-a
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=
LIB_EXT:=lib


# The following variables are used to build the test executable:
LD:=lnk470
LDFLAGS:=-q -c -x --stack_size=0x2000 --heap_size=0x2000 -l"$(TI_DIR)/ccsv5/tools/compiler/tms470/lib/rtsv7M3_T_be_tiarm9.lib"
LD_OUT_FLAG:=-o 
OUT_EXT:=out
