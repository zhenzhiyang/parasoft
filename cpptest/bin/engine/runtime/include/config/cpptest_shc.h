/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */
 
#define CPPTEST_HEW 1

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
#  define CPPTEST_TIME_MODE CPPTEST_TIME_NOTIME
#endif

#ifndef CPPTEST_WCHAR_ENABLED
#  define CPPTEST_WCHAR_ENABLED 0
#endif

#if !defined(USE_CUSTOM_COMMUNICATION_CHANNEL) && \
    !defined(CPPTEST_USE_TEMPLATE_COMMUNICATION) && \
    !defined(CPPTEST_USE_HEW_SIMIO_COMMUNICATION)
#define CPPTEST_USE_HEW_SIMIO_COMMUNICATION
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
#define CPPTEST_SCANF_FLOAT_FMT "%le"

#ifndef CPPTEST_HAS_STRTOD
#  define CPPTEST_HAS_STRTOD 1
#endif

#ifndef CPPTEST_MAX_MESSAGE_SIZE
#    define CPPTEST_MAX_MESSAGE_SIZE 1024U
#endif

#ifndef CPPTEST_HAS_GETENV
#  define CPPTEST_HAS_GETENV 0
#endif

#ifndef CPPTEST_HAS_SNPRINTF
#  define CPPTEST_HAS_SNPRINTF 0
#endif

#ifndef CPPTEST_HAS_IO_HEADER
#  define CPPTEST_HAS_IO_HEADER 0
#endif

#ifndef CPPTEST_HAS_SIGNAL_HEADER
#  define CPPTEST_HAS_SIGNAL_HEADER 0
#endif

#  ifndef _CPPTEST_ENTRY_POINT_TYPE_DEFINED
#    define CPPTEST_EPT_void_main_no_args
#    define _CPPTEST_ENTRY_POINT_TYPE_DEFINED
#    define EXIT_STATEMENT _builtin_sleep()
#  endif

#ifndef CPPTEST_EXIT
#  ifdef __cplusplus
#    define CPPTEST_EXIT_DECL EXTERN_C_LINKAGE void abort(void);
#    define CPPTEST_EXIT(code) abort()
#  else
#    define CPPTEST_EXIT_DECL  void builtin_sleep(void);
#    define CPPTEST_EXIT(code) _builtin_sleep()
#  endif
#endif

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

#ifndef CPPTEST_SPECIAL_STD_EXCEPTIONS_HANDLING_ENABLED
#  define CPPTEST_SPECIAL_STD_EXCEPTIONS_HANDLING_ENABLED 0
#endif

#ifndef CPPTEST_CSV_DATA_SOURCE_ENABLED
#  define CPPTEST_CSV_DATA_SOURCE_ENABLED 0
#endif

#ifndef CPPTEST_THREADS_ENABLED
#  define CPPTEST_THREADS_ENABLED 0
#endif

#ifndef CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED
#  define CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED 0
#endif

#ifndef CPPTEST_EXCEPTIONS_ENABLED
#  if !defined(__EXCEPTIONS)
#    define CPPTEST_EXCEPTIONS_ENABLED 0
#  endif
#endif

/* End features. */
