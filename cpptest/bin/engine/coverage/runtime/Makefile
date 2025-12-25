#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# This is the main C++test runtime library makefile



#####################################################
#                                                   #
#                Common settings                    #
#                                                   #
#####################################################

# Choose target configuration (appropriate file will be included):
TARGET_DIR:=target
TARGET_CFG:=gcc-static.mk

# Choose type of communication between runtime library and C++test:
CHANNEL_DIR:=channel
CHANNEL_TYPE:=file

# Specify C++test includes directory:
CPPTEST_INC_DIR:=include

# Specify the output directory for runtime library:
OUT_DIR:=build


#####################################################
#                                                   #
#              Target configuration                 #
#                                                   #
#####################################################

# Target configuration should define the following variables:
#
# PLATFORM, CC, CFLAGS, CC_COMPILE_FLAG, CC_OUT_FLAG, OBJ_EXT

TARGET_FILE:=$(TARGET_DIR)/$(TARGET_CFG)

# Including target config:
include $(TARGET_FILE)

# Specify NO_THREADS_FLAG    
CPPTEST_NO_THREADS=-DCPPTEST_NO_THREADS

#####################################################
#                                                   #
#             Communication channel                 #
#                                                   #
#####################################################

# Communication channel configuration should define the following variables:
#
# CHANNEL_CONFIG_MACRO

CHANNEL_FILE=$(CHANNEL_DIR)/$(CHANNEL_TYPE).mk

# Including communication channel configuration
include $(CHANNEL_FILE)

#####################################################
#                                                   #
#              Include dirs                         #
#                                                   #
#####################################################

ifdef HEWOPTIONSHANDLING
INCLUDES:="-I=$(CPPTEST_INC_DIR)"
else
INCLUDES:="-I$(CPPTEST_INC_DIR)"
endif

#####################################################
#                                                   #
#              Sources and objects                  #
#                                                   #
#####################################################

RUNTIME_SRC:=src/cpptest.c
RUNTIME_OBJ:=$(OUT_DIR)/cpptest.$(OBJ_EXT)

#####################################################
#                                                   #
#                 Makefile rules                    #
#                                                   #
#####################################################

.PHONY: all clean test

# Default goal
all: $(OUT_DIR) $(RUNTIME_OBJ) $(TARGET_SPECIAL_GOAL)

# # Rule for object's directories
$(OUT_DIR):
	mkdir -p $@

# Rule for object building:
ifdef CC_OUT_DIR_FLAG  # this one is for compilers that don't support direct output file specification
$(RUNTIME_OBJ): $(RUNTIME_SRC)
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) $(CHANNEL_CONFIG_MACRO) $(CPPTEST_NO_THREADS) $(INCLUDES) $(CC_COMPILE_FLAG)"$<" $(CC_OUT_DIR_FLAG)"$(dir $@)"
else                   # this (regular) one is for the rest of compilers
$(RUNTIME_OBJ): $(RUNTIME_SRC)
	$(CC) $(CFLAGS) $(EXTRA_CFLAGS) $(CHANNEL_CONFIG_MACRO) $(CPPTEST_NO_THREADS) $(INCLUDES) $(CC_COMPILE_FLAG)"$<" $(CC_OUT_FLAG)"$@"
endif

# Clean the runtime library
clean:
	rm -fr $(OUT_DIR)
