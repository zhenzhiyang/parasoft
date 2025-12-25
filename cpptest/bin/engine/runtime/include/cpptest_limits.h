/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Limits_h__
#define __CppTest_Limits_h__

#include "cpptest_portinfo.h"

#ifndef CPPTEST_LIMITS_H_NEEDED
#  if defined(__SCHAR_MAX__)
#    define CPPTEST_SCHAR_MAX __SCHAR_MAX__
#  else
#    define CPPTEST_LIMITS_H_NEEDED
#  endif
#endif

#ifndef CPPTEST_LIMITS_H_NEEDED
#  if defined(__SHRT_MAX__)
#    define CPPTEST_SHRT_MAX __SHRT_MAX__
#  else
#    define CPPTEST_LIMITS_H_NEEDED
#  endif
#endif

#ifndef CPPTEST_LIMITS_H_NEEDED
#  if defined(__INT_MAX__)
#    define CPPTEST_INT_MAX __INT_MAX__
#  else
#    define CPPTEST_LIMITS_H_NEEDED
#  endif
#endif

#ifndef CPPTEST_LIMITS_H_NEEDED
#  if defined(__LONG_MAX__)
#    define CPPTEST_LONG_MAX __LONG_MAX__
#  else
#    define CPPTEST_LIMITS_H_NEEDED
#  endif
#endif

#ifndef CPPTEST_LIMITS_H_NEEDED
#  if defined(__LONG_LONG_MAX__)
#    define CPPTEST_LLONG_MAX __LONG_LONG_MAX__
#  elif CPPTEST_HAS_LONG_LONG
#    define CPPTEST_LIMITS_H_NEEDED
#  endif
#endif

#ifndef CPPTEST_LIMITS_H_NEEDED
#  if defined(__CHAR_UNSIGNED__)
#    define CPPTEST_CHAR_UNSIGNED
#  elif !defined(__GNUC__)
#    define CPPTEST_LIMITS_H_NEEDED
#  endif
#endif

#if !defined(CPPTEST_LIMITS_H_NEEDED)

#  define CPPTEST_SCHAR_MIN (-CPPTEST_SCHAR_MAX - 1)
#  define CPPTEST_SHRT_MIN (-CPPTEST_SHRT_MAX - 1)
#  define CPPTEST_INT_MIN (-CPPTEST_INT_MAX - 1)
#  define CPPTEST_LONG_MIN (-CPPTEST_LONG_MAX - 1L)

#  if defined(CPPTEST_LLONG_MAX)
#    define CPPTEST_LLONG_MIN (-CPPTEST_LLONG_MAX - 1LL)
#  endif

#  if CPPTEST_SCHAR_MAX == CPPTEST_INT_MAX
#    define CPPTEST_UCHAR_MAX (CPPTEST_SCHAR_MAX * 2U + 1U) 
#  else
#    define CPPTEST_UCHAR_MAX (CPPTEST_SCHAR_MAX * 2 + 1) 
#  endif

#  if CPPTEST_SHRT_MAX == CPPTEST_INT_MAX
#    define CPPTEST_USHRT_MAX (CPPTEST_SHRT_MAX * 2U + 1U) 
#  else
#    define CPPTEST_USHRT_MAX (CPPTEST_SHRT_MAX * 2 + 1) 
#  endif

#  define CPPTEST_UINT_MAX (CPPTEST_INT_MAX * 2U + 1U) 
#  define CPPTEST_ULONG_MAX (CPPTEST_LONG_MAX * 2UL + 1UL) 

#  if defined(CPPTEST_LLONG_MAX)
#    define CPPTEST_ULLONG_MAX (CPPTEST_LLONG_MAX * 2ULL + 1ULL) 
#  endif

#  if defined(CPPTEST_CHAR_UNSIGNED)
#    if CPPTEST_SCHAR_MAX == CPPTEST_INT_MAX
#      define CPPTEST_CHAR_MIN 0U
#    else
#      define CPPTEST_CHAR_MIN 0
#    endif
#      define CPPTEST_CHAR_MAX CPPTEST_UCHAR_MAX
#  else
#    define CPPTEST_CHAR_MIN CPPTEST_SCHAR_MIN
#    define CPPTEST_CHAR_MAX CPPTEST_SCHAR_MAX
#  endif 

#else /* defined(CPPTEST_LIMITS_H_NEEDED) */

#  include CPPTEST_limits

#  ifdef CPPTEST_SCHAR_MAX
#    undef CPPTEST_SCHAR_MAX
#  endif
#  ifdef CPPTEST_SHRT_MAX
#    undef CPPTEST_SHRT_MAX
#  endif
#  ifdef CPPTEST_INT_MAX
#    undef CPPTEST_INT_MAX
#  endif
#  ifdef CPPTEST_LONG_MAX
#    undef CPPTEST_LONG_MAX
#  endif
#  ifdef CPPTEST_LONG_MAX
#    undef CPPTEST_LONG_MAX
#  endif
#  ifdef CPPTEST_LLONG_MAX
#    undef CPPTEST_LLONG_MAX
#  endif
#  ifdef CPPTEST_CHAR_UNSIGNED
#    undef CPPTEST_CHAR_UNSIGNED
#  endif


#  define CPPTEST_SCHAR_MAX SCHAR_MAX
#  define CPPTEST_SCHAR_MIN SCHAR_MIN

#  define CPPTEST_SHRT_MAX SHRT_MAX
#  define CPPTEST_SHRT_MIN SHRT_MIN

#  define CPPTEST_INT_MAX INT_MAX
#  define CPPTEST_INT_MIN INT_MIN

#  define CPPTEST_LONG_MAX LONG_MAX
#  define CPPTEST_LONG_MIN LONG_MIN

#  define CPPTEST_LLONG_MAX LLONG_MAX
#  define CPPTEST_LLONG_MIN LLONG_MIN

#  define CPPTEST_CHAR_MAX CHAR_MAX
#  define CPPTEST_CHAR_MIN CHAR_MIN

#  define CPPTEST_UCHAR_MAX UCHAR_MAX
#  define CPPTEST_USHRT_MAX USHRT_MAX
#  define CPPTEST_UINT_MAX UINT_MAX
#  define CPPTEST_ULONG_MAX ULONG_MAX
#  define CPPTEST_ULLONG_MAX ULLONG_MAX

#  if CPPTEST_CHAR_MIN == 0
#    define CPPTEST_CHAR_UNSIGNED
#  endif

#endif /* defined(CPPTEST_LIMITS_H_NEEDED) */


#endif /* __CppTest_Limits_h__ */ 
