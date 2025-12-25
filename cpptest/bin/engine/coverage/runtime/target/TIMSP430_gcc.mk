#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for Texas Instruments MSP430 C/C++ GNU GCC Compiler
# Modify it to fit your projects build flags.

# The following variables are used to compile the runtime source files:

CC:=msp430-elf-gcc
CFLAGS:=-mlarge -O3
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o

# The following variables are used to create the runtime library:
LIBTOOL:=msp430-elf-ar
LIBTOOL_FLAGS:=-ru 
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=msp430-elf-gcc
LDFLAGS:=-O3 -mlarge -Wl,--start-group -lc "-Wl,--end-group
LD_OUT_FLAG:=-o 
OUT_EXT:=out
