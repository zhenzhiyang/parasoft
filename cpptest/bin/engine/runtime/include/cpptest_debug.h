/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Debug_h__
#define __CppTest_Debug_h__

#include "cpptest_portinfo.h"

#ifdef CPPTEST_DEBUG_IMPLEMENTATION
#   define CPPTEST_DEBUG_API EXTERN_C_LINKAGE CPPTEST_EXPORT
#else
#   define CPPTEST_DEBUG_API EXTERN_C_LINKAGE CPPTEST_IMPORT
#endif

#if _MSC_VER == 1200
#define CPPTEST_SUFFIX1 vc60
#define CPPTEST_SUFFIX2 vc
#elif _MSC_VER == 1300
#define CPPTEST_SUFFIX1 vc70
#define CPPTEST_SUFFIX2 vc
#elif _MSC_VER == 1310
# if _MSC_FULL_VER >= 13106030
#define CPPTEST_SUFFIX1 vc71_sp1
# else
#define CPPTEST_SUFFIX1 vc71
# endif
#define CPPTEST_SUFFIX2 vc
#elif _MSC_VER == 1400
#define CPPTEST_SUFFIX1 vc80
#define CPPTEST_SUFFIX2 vc
#elif _MSC_VER == 1500
#define CPPTEST_SUFFIX1 vc90
#define CPPTEST_SUFFIX2 vc
#elif _MSC_VER == 1600
#define CPPTEST_SUFFIX1 vc100
#define CPPTEST_SUFFIX2 vc
#elif _MSC_VER == 1700
#define CPPTEST_SUFFIX1 vc110
#define CPPTEST_SUFFIX2 vc
#elif _MSC_VER == 1800
#define CPPTEST_SUFFIX1 vc120
#define CPPTEST_SUFFIX2 vc
#elif _MSC_VER == 1900
#define CPPTEST_SUFFIX1 vc140
#define CPPTEST_SUFFIX2 vc
#elif _MSC_VER >= 1910 && _MSC_VER < 1920
#define CPPTEST_SUFFIX1 vc150
#define CPPTEST_SUFFIX2 vc
#elif _MSC_VER >= 1920 && _MSC_VER < 1930
#define CPPTEST_SUFFIX1 vc160
#define CPPTEST_SUFFIX2 vc
#elif _MSC_VER >= 1930 && _MSC_VER < 1940
#define CPPTEST_SUFFIX1 vc170
#define CPPTEST_SUFFIX2 vc
#elif defined (__GNUC__)
#define CPPTEST_SUFFIX1 gcc
#define CPPTEST_SUFFIX2 gcc
#elif defined (__sun)
#define CPPTEST_SUFFIX1 sunc
#define CPPTEST_SUFFIX2 sunc
#elif defined(__IBMCPP__) || defined(__IBMC__)
#define CPPTEST_SUFFIX1 ibmDbx
#define CPPTEST_SUFFIX2 ibmDbx
#else
#define CPPTEST_SUFFIX1 empty
#define CPPTEST_SUFFIX2 empty
#endif

#define JOIN_NAMES_SLAVE(a,b) a ## b
#define JOIN_NAMES(a,b) JOIN_NAMES_SLAVE(a, b)

#define CppTest_initDebugger   JOIN_NAMES(CppTest_initDebugger_,   CPPTEST_SUFFIX1)
#define CppTest_addBreakpoint  JOIN_NAMES(CppTest_addBreakpoint_,  CPPTEST_SUFFIX2)
#define CppTest_attachDebugger JOIN_NAMES(CppTest_attachDebugger_, CPPTEST_SUFFIX2)

CPPTEST_DEBUG_API void CDECL_CALL CppTest_initDebugger(const char* execName, const char* debuggerCmdLineTemplate);
CPPTEST_DEBUG_API void CDECL_CALL CppTest_addBreakpoint(const char * file, int line);
CPPTEST_DEBUG_API void CDECL_CALL CppTest_attachDebugger(void);

#define CppTest_initDebugger_empty(execName, debuggerCmdLineTemplate)
#define CppTest_addBreakpoint_empty(file, line)
#define CppTest_attachDebugger_empty()


#endif
