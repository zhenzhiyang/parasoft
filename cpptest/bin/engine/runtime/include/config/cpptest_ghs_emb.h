/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#if __GHS_VERSION_NUMBER <= 200 
#  ifdef GHS_STRINGIZE_PROBLEM_SPECIAL_HANDLING
#    define CPT_TO_STRING(X) CPT_STRINGIZE X CPT_STRINGIZE
#  endif
#endif 

#ifndef CPPTEST_TIME_MODE
#  if __GHS_VERSION_NUMBER <= 200 
#    define CPPTEST_TIME_MODE CPPTEST_TIME_NOTIME
#  else
#    define CPPTEST_TIME_MODE CPPTEST_TIME_ANSI
#  endif
#endif

#ifndef CPPTEST_SETJMP_ENABLED
#  if __GHS_VERSION_NUMBER <= 200 
#    define CPPTEST_SETJMP_ENABLED 0
#  endif
#endif

#ifdef CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION
#  if defined(__ppc__)
#    define CPPTEST_FDX_PPC 1
#  endif
#endif

#ifndef CPPTEST_RS232_SAFE_MODE
#  define CPPTEST_RS232_SAFE_MODE 0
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
#  define CPPTEST_PRINTF_FLOAT_FMT "%Le"
#  define CPPTEST_SCANF_FLOAT CPPTEST_FLOAT
#  define CPPTEST_SCANF_FLOAT_FMT "%Le"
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

#ifndef CPPTEST_THREADS_ENABLED
#  define CPPTEST_THREADS_ENABLED 0
#endif

#ifndef CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED
#  define CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED 0
#endif

#ifndef CPPTEST_DISABLE_STREAMS_REDIRECTION
#  define CPPTEST_DISABLE_STREAMS_REDIRECTION 1
#endif

#ifndef CPPTEST_HAS_ASSERT_HEADER
#  define CPPTEST_HAS_ASSERT_HEADER 1
#endif

#ifndef CPPTEST_HAS_SIGNAL_HEADER
#  if defined(CPPTEST_GHS_ARM) || defined(CPPTEST_GHS_ARM64) || defined(CPPTEST_GHS_V800)
#    define CPPTEST_HAS_SIGNAL_HEADER 0
#  endif
#endif
