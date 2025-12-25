/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_GCCTRICORE 1

#ifndef CPPTEST_USE_STD_NS
#  define CPPTEST_USE_STD_NS 0
#endif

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

#ifndef CPPTEST_THREADS_ENABLED
#  define CPPTEST_THREADS_ENABLED 0
#endif

#ifndef CPPTEST_DISABLE_STREAMS_REDIRECTION
#  define CPPTEST_DISABLE_STREAMS_REDIRECTION 1
#endif

#ifdef CPPTEST_USE_LAUTERBACH_FDX_COMMUNICATION
#  define CPPTEST_FDX_TC 1
#endif

#ifndef CPPTEST_RS232_SAFE_MODE
#  define CPPTEST_RS232_SAFE_MODE 0
#endif

#if defined(__cplusplus)
#  define CPPTEST_WCHAR_TYPE signed short int
#endif

#ifndef CPPTEST_const_wchar_t_ptr_CAST
/* CPPTEST_C_std defined later in cppptest_portinfo.h */
#  define CPPTEST_const_wchar_t_ptr_CAST (const CppTest_wchar_t*)
#endif

#define CPPTEST_FLOAT long double
#define CPPTEST_PRINTF_FLOAT CPPTEST_FLOAT
#define CPPTEST_PRINTF_FLOAT_FMT "%Le"
#define CPPTEST_SCANF_FLOAT CPPTEST_FLOAT
#define CPPTEST_SCANF_FLOAT_FMT "%Le"

#ifndef CPPTEST_HAS_STRTOLD
#  define CPPTEST_HAS_STRTOLD 1
#endif

#ifndef CPPTEST_EXCEPTIONS_ENABLED
#  if !defined(__EXCEPTIONS)
#    define CPPTEST_EXCEPTIONS_ENABLED 0
#  endif
#endif

#ifndef CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING
#  define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 0
#endif

#ifndef CPPTEST_SPECIAL_STD_EXCEPTIONS_HANDLING_ENABLED
#  if defined(__EXCEPTIONS)
#    define CPPTEST_SPECIAL_STD_EXCEPTIONS_HANDLING_ENABLED 1
#  else
#    define CPPTEST_SPECIAL_STD_EXCEPTIONS_HANDLING_ENABLED 0
#  endif
#endif

#ifndef CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED
#  define CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED 0
#endif
