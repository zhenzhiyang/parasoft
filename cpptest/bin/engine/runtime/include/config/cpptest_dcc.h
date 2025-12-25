/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_DCC 1

#ifndef CPPTEST_EXPORT
#  define CPPTEST_EXPORT
#endif

#ifndef CPPTEST_IMPORT
#  define CPPTEST_IMPORT
#endif

#ifndef CDECL_CALL
#  define CDECL_CALL
#endif

#ifndef CPPTEST_HAS_SYS_UIO_HEADER
#  define CPPTEST_HAS_SYS_UIO_HEADER 0
#endif

#ifndef CPPTEST_TIME_MODE
#  define CPPTEST_TIME_MODE CPPTEST_TIME_ANSI
#endif

#ifndef CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING
#  define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 1
#endif


#ifdef CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION
#  if defined(__arm)
#    define CPPTEST_FDX_ARM 1
#  elif defined(__ppc)
#    define CPPTEST_FDX_PPC 1
#  endif
#endif

#ifndef CPPTEST_RS232_SAFE_MODE
#  define CPPTEST_RS232_SAFE_MODE 0
#endif

#ifndef CPPTEST_HAS_LONG_LONG
#  define CPPTEST_HAS_LONG_LONG 0
#endif

#ifndef CPPTEST_HAS_LONG_DOUBLE
#  define CPPTEST_HAS_LONG_DOUBLE 0
#endif

#define CPPTEST_FLOAT double
#define CPPTEST_PRINTF_FLOAT CPPTEST_FLOAT
#define CPPTEST_PRINTF_FLOAT_FMT "%e"
#define CPPTEST_SCANF_FLOAT CPPTEST_FLOAT
#define CPPTEST_SCANF_FLOAT_FMT "%e"

/* Features turned off by default. */

#ifndef CPPTEST_C_STREAMS_REDIRECT_ENABLED
#  define CPPTEST_C_STREAMS_REDIRECT_ENABLED 0
#endif

#ifndef CPPTEST_CPP_STREAMS_REDIRECT_ENABLED
#  define CPPTEST_CPP_STREAMS_REDIRECT_ENABLED 0
#endif

#ifndef CPPTEST_EXTERNAL_ASSERTS_AND_POST_CONDITIONS_ENABLED
#  define CPPTEST_EXTERNAL_ASSERTS_AND_POST_CONDITIONS_ENABLED 0
#endif

#ifndef CPPTEST_THREADS_ENABLED
#  define CPPTEST_THREADS_ENABLED 0
#endif

#ifndef CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED
#  define CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED 0
#endif

#if __VERSION_NUMBER__ >= 5900 && __VERSION_NUMBER__ < 6000
# ifndef CPPTEST_TRIGGER_ENABLED
#   define CPPTEST_TRIGGER_ENABLED 0
# endif
#endif

/* End features. */


