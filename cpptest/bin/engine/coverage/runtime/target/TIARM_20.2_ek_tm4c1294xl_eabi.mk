#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for Texas Instruments ARM C/C++ Compiler 20.2
# This version targets the EK-TM4C1294XL Launchpad Development Board

# Be sure to have environment variable TI_DIR defined already (it shall be if you want to use TIC properly)

# The following variables are used to compile the runtime source files:

CC:=armcl
CFLAGS:=
CC_COMPILE_FLAG:=-c -mv7M4 --abi=eabi --printf_support=full -me --code_state=16 --define=PART_TM4C1294NCPDT --define=TARGET_IS_TM4C129_RA2 --float_support=FPv4SPD16 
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
# NOTE: these stack and heap sizes assume that 0x3000 bytes for stack and
# 0x10000 (64k) bytes is available for heap. Tweak these values as needed
LD:=armlnk
LDFLAGS:= --rom_model --stack_size=0x3000 --heap_size=0x10000
LD_OUT_FLAG:=-o 
OUT_EXT:=out