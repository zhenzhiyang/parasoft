#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# The following variables are used to compile the runtime source files:
CC:=arm-elf-gcc
CFLAGS:=-DCPPTEST_SHARED=0 -DCPPTEST_GNUARM_NXT -ffreestanding -fsigned-char -mcpu=arm7tdmi -Os -Winline -Wall -Werror-implicit-function-declaration --param max-inline-insns-single=1000 -mthumb -mthumb-interwork -ffunction-sections -fdata-sections -std=gnu99 -iquote $(NXTOSEK_DIR)/lejos_nxj/src/nxtvm/platform/nxt -iquote $(NXTOSEK_DIR)/lejos_nxj/src/nxtvm/javavm -iquote $(NXTOSEK_DIR)/ecrobot
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=arm-elf-ar
LIBTOOL_FLAGS:=-ru
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=arm-elf-gcc
LDFLAGS:=
LD_OUT_FLAG:=-o 
OUT_EXT:=out
