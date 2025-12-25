/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_IBMXL 1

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
#  define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 1
#endif

#ifndef CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED
#  define CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED 0
#endif
