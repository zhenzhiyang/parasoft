/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_MSVC 1
#define CPPTEST_EVC 1


#ifndef CPPTEST_EXPORT
#  define CPPTEST_EXPORT
#endif

#ifndef CPPTEST_IMPORT
#  define CPPTEST_IMPORT
#endif

#ifndef CDECL_CALL
#  define CDECL_CALL __cdecl
#endif

#ifndef CPPTEST_TIME_MODE
#  define CPPTEST_TIME_MODE CPPTEST_TIME_NOTIME
#endif

#ifndef CPPTEST_HAS_LONG_LONG
#  if _MSC_VER < 1300
#    define CPPTEST_HAS_LONG_LONG 0
#  endif
#endif

#ifndef CPPTEST_HAS_LONG_DOUBLE
#  define CPPTEST_HAS_LONG_DOUBLE 0
#endif

#define CPPTEST_FLOAT double
#define CPPTEST_PRINTF_FLOAT CPPTEST_FLOAT
#define CPPTEST_PRINTF_FLOAT_FMT "%e"
#define CPPTEST_SCANF_FLOAT CPPTEST_FLOAT
#define CPPTEST_SCANF_FLOAT_FMT "%e"

#ifndef CPPTEST_HAS_STRTOD
#  define CPPTEST_HAS_STRTOD 1
#endif

#ifndef CPPTEST_HAS_GETENV
#  define CPPTEST_HAS_GETENV 0
#endif

#ifndef CPPTEST_HAS_IO_HEADER
#  define CPPTEST_HAS_IO_HEADER 0
#endif

#ifndef CPPTEST_HAS_ASSERT_HEADER
#  if _WIN32_WCE <= 300
#    define CPPTEST_HAS_ASSERT_HEADER 0
#  endif
#endif

#ifndef CPPTEST_HAS_SIGNAL_HEADER
#  define CPPTEST_HAS_SIGNAL_HEADER 0
#endif

#ifndef CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING
#  if _MSC_VER < 1300
#    define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 0
#  else
#    define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 1
#  endif
#endif

#ifndef _CPPTEST_ENTRY_POINT_TYPE_DEFINED
#  if defined(_WINDOWS)
#    define CPPTEST_EPT_wWinMain
#  elif defined(_CONSOLE)
#    ifdef _UNICODE
#      define CPPTEST_EPT_wmain
#    else
#      define CPPTEST_EPT_main
#    endif
#  else
#    define CPPTEST_EPT_wWinMain
#    ifdef _UNICODE
#      define CPPTEST_EPT_wmain
#    else
#      define CPPTEST_EPT_main
#    endif
#  endif
#  define _CPPTEST_ENTRY_POINT_TYPE_DEFINED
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

/* End features. */

