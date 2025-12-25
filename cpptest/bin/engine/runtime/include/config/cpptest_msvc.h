/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_MSVC 1

#ifndef CPPTEST_EXPORT
#  if CPPTEST_SHARED
#    define CPPTEST_EXPORT __declspec(dllexport)
#  else
#    define CPPTEST_EXPORT
#  endif
#endif

#ifndef CPPTEST_IMPORT
#  if CPPTEST_SHARED
#    define CPPTEST_IMPORT __declspec(dllimport)
#  else
#    define CPPTEST_IMPORT
#  endif
#endif

#ifndef CDECL_CALL
#  define CDECL_CALL __cdecl
#endif

#ifndef CPPTEST_TIME_MODE
#  define CPPTEST_TIME_MODE CPPTEST_TIME_TIMEB
#endif

#ifndef CPPTEST_THREADS_IMPLEMENTATION
#  define CPPTEST_THREADS_IMPLEMENTATION CPPTEST_THREADS_WINDOWS
#endif

#define CPPTEST_FLOAT double
#define CPPTEST_PRINTF_FLOAT double
#define CPPTEST_PRINTF_FLOAT_FMT "%e"
#define CPPTEST_SCANF_FLOAT double
#define CPPTEST_SCANF_FLOAT_FMT "%e"

#ifndef CPPTEST_HAS_STRTOD
#  define CPPTEST_HAS_STRTOD 1
#endif

#ifndef CPPTEST_HAS_INTERLOCKED_INCREMENT
#  define CPPTEST_HAS_INTERLOCKED_INCREMENT 1
#endif

#ifndef CPPTEST_HAS_SNPRINTF
#  define CPPTEST_HAS_SNPRINTF 0
#endif

#ifndef CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING
#  define CPPTEST_USE_UNCAUGHT_EXCEPTION_CHECKING 1
#endif

#ifndef _CPPTEST_ENTRY_POINT_TYPE_DEFINED
#  if defined(_WINDOWS)
#    ifdef _UNICODE
#      define CPPTEST_EPT_wWinMain
#    else
#      define CPPTEST_EPT_WinMain
#    endif
#  elif defined(_CONSOLE)
#    ifdef _UNICODE
#      define CPPTEST_EPT_wmain
#    else
#      define CPPTEST_EPT_main
#    endif
#  else
#    ifdef _UNICODE
#      define CPPTEST_EPT_wWinMain
#      define CPPTEST_EPT_wmain
#    else
#      define CPPTEST_EPT_WinMain
#      define CPPTEST_EPT_main
#    endif
#  endif
#  define _CPPTEST_ENTRY_POINT_TYPE_DEFINED
#endif
