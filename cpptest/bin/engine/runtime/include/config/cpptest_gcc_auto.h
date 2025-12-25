/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef PARASOFT_CPPTEST_GCC_AUTO_CONFIG
#error "This configuration is for the gcc auto configuration only"
#endif 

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
#  define CPPTEST_TIME_MODE CPPTEST_TIME_NOTIME
#endif

#ifndef CPPTEST_HAS_IO_HEADER
#  define CPPTEST_HAS_IO_HEADER 0
#endif

#ifndef CPPTEST_THREADS_IMPLEMENTATION
#  define CPPTEST_THREADS_IMPLEMENTATION CPPTEST_NO_THREADS
#endif

#ifndef CPPTEST_SETJMP_ENABLED
#  define CPPTEST_SETJMP_ENABLED 0
#endif

#ifndef CPPTEST_WCHAR_ENABLED
#  define CPPTEST_WCHAR_ENABLED 0
#endif

#define CPPTEST_FLOAT long double
#define CPPTEST_PRINTF_FLOAT CPPTEST_FLOAT
#define CPPTEST_PRINTF_FLOAT_FMT "%Le"
#define CPPTEST_SCANF_FLOAT CPPTEST_FLOAT
#define CPPTEST_SCANF_FLOAT_FMT "%Le"

/* Features turned off by default. */

#if (defined(_XOPEN_SOURCE) && _XOPEN_SOURCE >= 600) || defined(_STDC_99)
#  ifndef CPPTEST_HAS_STRTOLD
#    define CPPTEST_HAS_STRTOLD 0
#  endif
#endif

#ifndef CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING
#    define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 0
#endif


#ifndef CPPTEST_THREADS_ENABLED
#  define CPPTEST_THREADS_ENABLED 0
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

#ifndef CPPTEST_CSV_DATA_SOURCE_ENABLED
#  define CPPTEST_CSV_DATA_SOURCE_ENABLED 0
#endif

/* End features. */
