#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for Texas Instruments ARM C/C++ Compiler 5.1
# Formerly known as TMS470 prior to version 5.0
# Modify it to fit your projects build flags.

# Be sure to have environment variable TI_DIR defined already (it shall be if you want to use TIC properly)

# The following variables are used to compile the runtime source files:

CC:=armcl
CFLAGS:=-i"$(TI_DIR)/ccsv5/tools/compiler/arm/include"
CC_COMPILE_FLAG:=-c --gcc -mv7M3 --abi=ti_arm9_abi --printf_support=full 
#CC_OUT_FLAG:=
CC_OUT_DIR_FLAG:=-fr=
OBJ_EXT:=obj

# The following variables are used to create the runtime library:
LIBTOOL:=armar
LIBTOOL_FLAGS:=-a
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=
LIB_EXT:=lib


# The following variables are used to build the test executable:
LD:=armlnk
LDFLAGS:=-q -c -x --stack_size=0x2000 --heap_size=0x2000 -l"$(TI_DIR)/ccsv5/tools/compiler/arm/lib/rtsv7M3_T_be_tiabi9.lib"
LD_OUT_FLAG:=-o 
OUT_EXT:=out
