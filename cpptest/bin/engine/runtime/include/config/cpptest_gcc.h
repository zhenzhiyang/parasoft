/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_GCC 1

#ifndef CPPTEST_EXPORT
#  define CPPTEST_EXPORT
#endif

#ifndef CPPTEST_IMPORT
#  define CPPTEST_IMPORT
#endif

#ifndef CDECL_CALL
#  define CDECL_CALL
#endif

#ifndef CPPTEST_TIME_MODE
#  define CPPTEST_TIME_MODE CPPTEST_TIME_GETTIMEOFDAY
#endif

#ifndef CPPTEST_THREADS_IMPLEMENTATION
#  define CPPTEST_THREADS_IMPLEMENTATION CPPTEST_THREADS_POSIX
#endif

#ifndef CPPTEST_USE_ANSI_SETJMP
#  define CPPTEST_USE_ANSI_SETJMP 0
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

#define CPPTEST_FLOAT long double
#define CPPTEST_PRINTF_FLOAT CPPTEST_FLOAT
#define CPPTEST_PRINTF_FLOAT_FMT "%Le"
#define CPPTEST_SCANF_FLOAT CPPTEST_FLOAT
#define CPPTEST_SCANF_FLOAT_FMT "%Le"

#if (defined(_XOPEN_SOURCE) && _XOPEN_SOURCE >= 600) || defined(_STDC_99)
#  ifndef CPPTEST_HAS_STRTOLD
#    define CPPTEST_HAS_STRTOLD 1
#  endif
#endif

#ifndef CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING
#  if __GNUC__ < 3 && defined(CPPTEST_THREADS)
#    define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 0
#    ifndef CPPTEST_USE_SET_TERMINATE
#      define CPPTEST_USE_SET_TERMINATE 1
#    endif
#  else
#    define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 1
#  endif
#endif

#ifndef CPPTEST_HAS_UNCAUGHT_EXCEPTION_PROBLEM_IN_EXCEPTION_HANDLER_IF_RETHROW
#  if __GNUC__ == 3 && !defined(CPPTEST_WIN32)
#    define CPPTEST_HAS_UNCAUGHT_EXCEPTION_PROBLEM_IN_EXCEPTION_HANDLER_IF_RETHROW 1
#  endif
#endif
