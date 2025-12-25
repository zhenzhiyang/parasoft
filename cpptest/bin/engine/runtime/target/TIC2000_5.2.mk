#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# Make file configuration template for Texas Instruments TMS320C2000 C/C++ Compiler (TIC 5.2).
# Modify it to fit your projects build flags.

# Be sure to have environment variable TI_DIR defined already (it shall be if you want to use TIC properly)

# The following variables are used to compile the runtime source files:

CC:=cl2000
CFLAGS:=-g --silicon_version=28 --diag_warning=225 --sat_reassoc=off --large_memory_model --fp_reassoc=off --float_support=fpu32 --include_path="$(TI_DIR)/ccsv4/tools/compiler/c2000/include"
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
LDFLAGS:=-i"$(TI_DIR)/ccsv4/tools/compiler/c2000/lib" --reread_libs --rom_model -lrts2800_fpu32_eh.lib
LD_OUT_FLAG:=-o 
OUT_EXT:=out
