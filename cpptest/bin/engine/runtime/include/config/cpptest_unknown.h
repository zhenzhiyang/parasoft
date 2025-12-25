/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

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

#ifndef CPPTEST_WCHAR_ENABLED
#  define CPPTEST_WCHAR_ENABLED 0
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


#ifndef CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING
#  define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 1
#endif

/* Turn off all features */
#ifndef CPPTEST_FEATURES_ALLOWED
#  define CPPTEST_FEATURES_ALLOWED 0
#endif
