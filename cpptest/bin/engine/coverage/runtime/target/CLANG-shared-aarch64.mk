#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

SYSTEM_TARGET:=aarch64-unknown-linux-gnu
SYSTEM_MICROARCHITECTURE:=armv8-a
SYSTEM_FPU:=neon-vfpv4
SYSTEM_FLOAT_ABI:=hard
ifndef CLANG_16_0_aarch64_SYSROOT
$(error This mk file is meant for use with QEMU user mode emulation, please specify the path to the root of your aarch64/arm userspace root)
endif

SYSTEM_EXTRA_FLAGS:=-fuse-ld=lld -march=$(SYSTEM_MICROARCHITECTURE) -mfpu=$(SYSTEM_FPU) -mfloat-abi=$(SYSTEM_FLOAT_ABI) --sysroot=$(CLANG_16_0_aarch64_SYSROOT) --target=$(SYSTEM_TARGET)
# Configuration for building an aarch64/arm shared library

# The following variables are used to compile the runtime source files:
CC:=clang
CFLAGS:=-fPIC -DCPPTEST_SHARED=1 $(SYSTEM_EXTRA_FLAGS)
CC_COMPILE_FLAG:=-c 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=clang
LIBTOOL_FLAGS:=-shared $(SYSTEM_EXTRA_FLAGS)
LIBTOOL_OUT_FLAG:=-o 
LIB_PREFIX:=lib
LIB_EXT:=so


# The following variables are used to build the test executable:
LD:=clang
LDFLAGS:=-shared $(SYSTEM_EXTRA_FLAGS)
LD_OUT_FLAG:=-o 
OUT_EXT:=out

