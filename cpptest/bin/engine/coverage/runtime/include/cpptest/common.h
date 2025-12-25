/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_common_h__
#define __cpptest_common_h__

/* Used system. */
#if !defined(CPPTEST_SOLARIS) && !defined(CPPTEST_LINUX) && !defined(CPPTEST_VXWORKS) && \
    !defined(CPPTEST_CYGWIN) && !defined(CPPTEST_WIN32) && !defined(CPPTEST_QNX) && !defined(CPPTEST_NOSYSTEM)
#  if (defined(edg_sun) || defined(__sun)) && !defined(__ARMCC_VERSION)
#    define CPPTEST_SOLARIS
#  elif (defined(edg_linux) || defined(linux) || defined(__linux__)) && !defined(__ARMCC_VERSION)
#    define CPPTEST_LINUX
#  elif defined(__VXWORKS) || defined(__VXWORKS__)
#    define CPPTEST_VXWORKS
#  elif defined(__CYGWIN__)
#    define CPPTEST_CYGWIN
#    define CPPTEST_WIN32
#  elif defined(_WIN32_WCE)
#    define CPPTEST_WIN32_CE
#    define CPPTEST_WIN32
#  elif defined(_WIN32) || defined(__WIN32) || defined(WIN32) || defined(__WIN32__) || \
        defined(__WIN16) || defined(WIN16) || defined(_WIN16)
#    define CPPTEST_WIN32
#  elif defined(_AIX)
#    define CPPTEST_AIX
#  elif defined(__QNX__)
#    define CPPTEST_QNX
#  else
#    define CPPTEST_NOSYSTEM
#  endif
#endif

#ifdef __cplusplus
#  define EXTERN_C_LINKAGE extern "C"
#  define EXTERN_C extern "C"
#  define EXTERN_C_LINKAGE_START extern "C" {
#  define EXTERN_C_LINKAGE_END }
#else
#  define EXTERN_C_LINKAGE 
#  define EXTERN_C extern
#  define EXTERN_C_LINKAGE_START
#  define EXTERN_C_LINKAGE_END
#endif

#ifndef CPPTEST_EXPORT
#  if defined(SHARED) && defined(_MSC_VER)
#    define CPPTEST_EXPORT __declspec(dllexport)
#  else
#    define CPPTEST_EXPORT
#  endif
#endif

#ifndef CPPTEST_IMPORT
#  if defined(SHARED) && defined(_MSC_VER)
#    define CPPTEST_IMPORT __declspec(dllimport)
#  else
#    define CPPTEST_IMPORT
#  endif
#endif

#ifndef CDECL_CALL
#  if defined(_MSC_VER)
#    define CDECL_CALL __cdecl
#  else
#    define CDECL_CALL
#  endif
#endif

#ifndef CPPTEST_RUNTIME_API
#  ifdef CPPTEST_RUNTIME_IMPLEMENTATION
#    define CPPTEST_RUNTIME_API EXTERN_C CPPTEST_EXPORT
#  else
#    define CPPTEST_RUNTIME_API EXTERN_C CPPTEST_IMPORT
#  endif
#endif

#if defined(CPPTEST_USE_CPP_HEADERS) && defined(__cplusplus)

#define CPPTEST_errno  <cerrno>
#define CPPTEST_math   <cmath>
#define CPPTEST_stdio  <cstdio>
#define CPPTEST_stdlib <cstdlib>
#define CPPTEST_string <cstring>
#define CPPTEST_limits <climits>
#define CPPTEST_using_namespace_std using namespace std;

#else /* !(defined(CPPTEST_USE_CPP_HEADERS) && defined(__cplusplus)) */

#define CPPTEST_errno  <errno.h>
#define CPPTEST_math   <math.h>
#define CPPTEST_stdio  <stdio.h>
#define CPPTEST_stdlib <stdlib.h>
#define CPPTEST_string <string.h>
#define CPPTEST_limits <limits.h>
#define CPPTEST_using_namespace_std

#endif /* defined(CPPTEST_USE_CPP_HEADERS) && defined(__cplusplus) */

#ifndef CPPTEST_MAX_ALLOWED_PATH_LENGTH
#  define CPPTEST_MAX_ALLOWED_PATH_LENGTH 260
#endif

#endif  /* __cpptest_common_h__ */
