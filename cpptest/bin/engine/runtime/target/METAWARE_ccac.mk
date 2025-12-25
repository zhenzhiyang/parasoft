#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

# NOTE: This is an _example_ of how to build the runtime with ccac. 
# You must adapt this file to reflect your build arguments.
# The following variables are used to compile the runtime source files:
CC:=ccac
CFLAGS:=
CC_COMPILE_FLAG:= -Hnocopyr -Hfxapi -av2hs -core4 -Xdual_issue -Xdsp3 -Xlib -Xll64 -Xunaligned -Xdsp_wide -Xdsp_complex -Xdsp_itu -Xdsp_accshift=full -Xmpy_option=qmpyh -Xdiv_rem=radix4 -Xdsp_divsqrt=radix4 -Xdsp_ctrl=preshift,guard,up 
CC_OUT_FLAG:=-o 
OBJ_EXT:=o


# The following variables are used to create the runtime library:
LIBTOOL:=arac
LIBTOOL_FLAGS:=-ru
LIBTOOL_OUT_FLAG:=
LIB_PREFIX:=lib
LIB_EXT:=a


# The following variables are used to build the test executable:
LD:=ldac
LDFLAGS:= -Hnocopyr -Hfxapi -av2hs -core4 -Xdual_issue -Xdsp3 -Xlib -Xll64 -Xunaligned -Xdsp_wide -Xdsp_complex -Xdsp_itu -Xdsp_accshift=full -Xmpy_option=qmpyh -Xdiv_rem=radix4 -Xdsp_divsqrt=radix4 -Xdsp_ctrl=preshift,guard,up 
LD_OUT_FLAG:=-o 
OUT_EXT:=out
