#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#
# Configuration for building dynamic runtime library (fPIC) with the hexagon clang compiler

# Check if SDK_SETUP_ENV is set or not for checking whether environment is set or not.
# Exit compilation if SDK_SETUP_ENV is not set.

SHELL=/bin/bash

ifndef SDK_SETUP_ENV
$(error Error! SDK Environment not set up -> please run setup_sdk_env script from Hexagon Clang ${CPT_COMPILER_MAJOR_VERSION}.${CPT_COMPILER_MINOR_VERSION} SDK root directory.)
endif

#include $(HEXAGON_SDK_ROOT)/build/make.d/utils.min

# include the variant specific .min files
# V = hexagon --> hexagon.min
# V = android --> android.min

ifndef V
$(error Variant must be provided, pass a variant by adding 'V=<desired Variant>' to your build command)
endif

SYSINCLUDES_SUBDIR:=rtos/qurt/compute$(V)/include
SYSINCLUDES:="-I$(HEXAGON_SDK_ROOT)/$(SYSINCLUDES_SUBDIR)/" \
			 "-I$(HEXAGON_SDK_ROOT)/$(SYSINCLUDES_SUBDIR)/qurt/" \
			 "-I$(HEXAGON_SDK_ROOT)/$(SYSINCLUDES_SUBDIR)/posix/"

ifeq ($(V),v68)
CFLAGS:=-m$(V) -DRUN_ON_V68 $(SYSINCLUDES)
else
CFLAGS:=-m$(V) $(SYSINCLUDES)
endif

ifndef HEXAGON_TOOLS_ROOT
HEXAGON_TOOLS_ROOT = $(DEFAULT_HEXAGON_TOOLS_ROOT)
endif

# The following variables are used to compile the runtime source files:
CC:=$(HEXAGON_TOOLS_ROOT)/Tools/bin/hexagon-clang
CC_COMPILE_FLAG:=-c -fPIC 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=$(HEXAGON_TOOLS_ROOT)/Tools/bin/llvm-ar
LIBTOOL_FLAGS:=-rsc
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=$(HEXAGON_TOOLS_ROOT)/Tools/bin/hexagon-clang
LDFLAGS:=-shared -m$(V)
LD_OUT_FLAG:=-o 
OUT_EXT:=out

