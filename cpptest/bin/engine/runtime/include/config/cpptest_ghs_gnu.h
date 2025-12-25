/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef CPPTEST_TIME_MODE
#  define CPPTEST_TIME_MODE CPPTEST_TIME_GETTIMEOFDAY
#endif

#ifndef CPPTEST_USE_ANSI_SETJMP
#  define CPPTEST_USE_ANSI_SETJMP 0
#endif

#ifndef CPPTEST_THREADS_IMPLEMENTATION
#  ifdef _WIN32
#    define CPPTEST_THREADS_ENABLED 0
#    define CPPTEST_THREADS_IMPLEMENTATION CPPTEST_NO_THREADS
#    define CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED 0
#  else
#    define CPPTEST_THREADS_IMPLEMENTATION CPPTEST_THREADS_POSIX
#  endif
#endif

#ifdef CPPTEST_SOLARIS
#  ifndef CPPTEST_HAS_LONG_DOUBLE
#    define CPPTEST_HAS_LONG_DOUBLE 0
#  endif
#  define CPPTEST_FLOAT double
#  define CPPTEST_PRINTF_FLOAT CPPTEST_FLOAT
#  define CPPTEST_PRINTF_FLOAT_FMT "%e"
#  define CPPTEST_SCANF_FLOAT CPPTEST_FLOAT
#  define CPPTEST_SCANF_FLOAT_FMT "%e"
#else
#  define CPPTEST_FLOAT long double
#  define CPPTEST_PRINTF_FLOAT CPPTEST_FLOAT
#  define CPPTEST_PRINTF_FLOAT_FMT "%le"
#  define CPPTEST_SCANF_FLOAT CPPTEST_FLOAT
#  define CPPTEST_SCANF_FLOAT_FMT "%le"
#endif

#ifdef CPPTEST_SOLARIS
#  ifndef CPPTEST_HAS_STRTOD
#    define CPPTEST_HAS_STRTOD 1
#  endif
#else
#  if (defined(_XOPEN_SOURCE) && _XOPEN_SOURCE >= 600) || defined(_STDC_99)
#    ifndef CPPTEST_HAS_STRTOLD
#      define CPPTEST_HAS_STRTOLD 1
#    endif
#  endif
#endif

#ifndef CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING
#  define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 1
#endif

#ifndef CPPTEST_EXCEPTIONS_ENABLED
#  if !defined(__EXCEPTIONS)
#    define CPPTEST_EXCEPTIONS_ENABLED 0
#  endif
#endif
