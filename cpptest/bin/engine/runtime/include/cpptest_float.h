/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Float_h__
#define __CppTest_Float_h__

#include "cpptest_portinfo.h"

#ifndef CPPTEST_FLOAT_H_NEEDED
#  if defined(__FLT_MAX__)
#    define CPPTEST_FLT_MAX __FLT_MAX__
#  else
#    define CPPTEST_FLOAT_H_NEEDED
#  endif
#endif

#ifndef CPPTEST_FLOAT_H_NEEDED
#  if defined(__FLT_MIN__)
#    define CPPTEST_FLT_MIN __FLT_MIN__
#  else
#    define CPPTEST_FLOAT_H_NEEDED
#  endif
#endif

#ifndef CPPTEST_FLOAT_H_NEEDED
#  if defined(__DBL_MAX__)
#    define CPPTEST_DBL_MAX __DBL_MAX__
#  else
#    define CPPTEST_FLOAT_H_NEEDED
#  endif
#endif

#ifndef CPPTEST_FLOAT_H_NEEDED
#  if defined(__DBL_MIN__)
#    define CPPTEST_DBL_MIN __DBL_MIN__
#  else
#    define CPPTEST_FLOAT_H_NEEDED
#  endif
#endif

#ifndef CPPTEST_FLOAT_H_NEEDED
#  if defined(__LDBL_MAX__)
#    define CPPTEST_LDBL_MAX __LDBL_MAX__
#  elif CPPTEST_HAS_LONG_DOUBLE
#    define CPPTEST_FLOAT_H_NEEDED
#  endif
#endif

#ifndef CPPTEST_FLOAT_H_NEEDED
#  if defined(__LDBL_MIN__)
#    define CPPTEST_LDBL_MIN __LDBL_MIN__
#  elif CPPTEST_HAS_LONG_DOUBLE
#    define CPPTEST_FLOAT_H_NEEDED
#  endif
#endif

#if defined(CPPTEST_FLOAT_H_NEEDED)

#  include CPPTEST_float

#  ifdef CPPTEST_FLT_MAX
#    undef CPPTEST_FLT_MAX
#  endif
#  ifdef CPPTEST_FLT_MIN
#    undef CPPTEST_FLT_MIN
#  endif
#  ifdef CPPTEST_DBL_MAX
#    undef CPPTEST_DBL_MAX
#  endif
#  ifdef CPPTEST_DBL_MIN
#    undef CPPTEST_DBL_MIN
#  endif
#  ifdef CPPTEST_LDBL_MAX
#    undef CPPTEST_LDBL_MAX
#  endif
#  ifdef CPPTEST_LDBL_MIN
#    undef CPPTEST_LDBL_MIN
#  endif

#  define CPPTEST_FLT_MAX FLT_MAX
#  define CPPTEST_FLT_MIN FLT_MIN
#  define CPPTEST_DBL_MAX DBL_MAX
#  define CPPTEST_DBL_MIN DBL_MIN
#  define CPPTEST_LDBL_MAX LDBL_MAX
#  define CPPTEST_LDBL_MIN LDBL_MIN

#endif /* defined(CPPTEST_FLOAT_H_NEEDED) */

#endif /* __CppTest_Float_h__ */ 
