#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for Texas Instruments MSP430 C/C++ Compiler v3.2
# Modify it to fit your projects build flags.

# Be sure to have environment variable TI_DIR defined already (it shall be if you want to use TIC properly)

# The following variables are used to compile the runtime source files:

CC:=cl430
CFLAGS:=-i"$(TI_DIR)/ccsv4/tools/compiler/msp430/include" 
CC_COMPILE_FLAG:=-c -ml -v=mspx 
#CC_OUT_FLAG:=
CC_OUT_DIR_FLAG:=-fr=
OBJ_EXT:=obj

# The following variables are used to create the runtime library:
LIBTOOL:=ar430
LIBTOOL_FLAGS:=-a
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=
LIB_EXT:=lib


# The following variables are used to build the test executable:
LD:=lnk430
LDFLAGS:=-q -c -x -l"$(TI_DIR)/ccsv4/tools/compiler/msp430/lib/rts430xl_eh.lib"
LD_OUT_FLAG:=-o 
OUT_EXT:=out
