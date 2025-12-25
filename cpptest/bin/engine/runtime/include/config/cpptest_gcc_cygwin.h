/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_GCC 1
#define CPPTEST_GCC_CYGWIN 1

#ifndef CPPTEST_EXPORT
#  define CPPTEST_EXPORT
#endif

#ifndef CPPTEST_IMPORT
#  define CPPTEST_IMPORT
#endif

#ifndef CDECL_CALL
#    define CDECL_CALL __cdecl
#endif

#ifndef CPPTEST_TIME_MODE
#  define CPPTEST_TIME_MODE CPPTEST_TIME_GETTIMEOFDAY
#endif

#ifndef CPPTEST_THREADS_IMPLEMENTATION
#  define CPPTEST_THREADS_IMPLEMENTATION CPPTEST_THREADS_POSIX
#endif

#ifndef CPPTEST_USE_ANSI_SETJMP
#  if !__STRICT_ANSI__
#    define CPPTEST_USE_ANSI_SETJMP 0
#  endif
#endif

#define CPPTEST_FLOAT double
#define CPPTEST_PRINTF_FLOAT CPPTEST_FLOAT
#define CPPTEST_PRINTF_FLOAT_FMT "%e"
#define CPPTEST_SCANF_FLOAT CPPTEST_FLOAT
#define CPPTEST_SCANF_FLOAT_FMT "%e"

#ifndef CPPTEST_HAS_STRTOD
#  define CPPTEST_HAS_STRTOD 1
#endif

#ifndef CPPTEST_HAS_GCC_ATOMIC_FETCH_ADD
#  ifdef __ATOMIC_SEQ_CST
#    define CPPTEST_HAS_GCC_ATOMIC_FETCH_ADD 1
#  endif
#endif

#ifndef CPPTEST_HAS_SYNC_FETCH_AND_ADD
#  if (__GNUC__ * 1000 + __GNUC_MINOR__ >= 4006)
#    define CPPTEST_HAS_SYNC_FETCH_AND_ADD 1
#  endif
#endif

#ifndef CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING
#  define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 0
#endif

#ifndef CPPTEST_USE_SET_TERMINATE
#  define CPPTEST_USE_SET_TERMINATE 1
#endif
