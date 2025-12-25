/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_ICC430 1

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
#  define CPPTEST_TIME_MODE CPPTEST_TIME_ANSI
#endif

#ifndef CPPTEST_USE_STD_NS
#  define CPPTEST_USE_STD_NS 0
#endif

#ifndef CPPTEST_NAMESPACES_ALLOWED
#  if defined(__embedded_cplusplus) && !defined(__iar_extended_embedded_cplusplus)
#    define CPPTEST_NAMESPACES_ALLOWED 0
#  endif
#endif

#ifndef CPPTEST_HAS_LONG_LONG
#  define CPPTEST_HAS_LONG_LONG 0
#endif

#define CPPTEST_FLOAT long double
#define CPPTEST_PRINTF_FLOAT CPPTEST_FLOAT
#define CPPTEST_PRINTF_FLOAT_FMT "%Le"
#define CPPTEST_SCANF_FLOAT CPPTEST_FLOAT
#define CPPTEST_SCANF_FLOAT_FMT "%Le"

#ifndef CPPTEST_MAX_MESSAGE_SIZE
#  define CPPTEST_MAX_MESSAGE_SIZE 1024U
#endif

/* This IAR RTLib & exec system doesn't support arguments to 'main' */
#ifndef _CPPTEST_ENTRY_POINT_TYPE_DEFINED
#  define _CPPTEST_ENTRY_POINT_TYPE_DEFINED
#  define CPPTEST_EPT_main_no_args
#endif

/* Features turned off by default. */

#ifndef CPPTEST_EXCEPTIONS_ENABLED
#  define CPPTEST_EXCEPTIONS_ENABLED 0
#endif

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

/* End features. */
