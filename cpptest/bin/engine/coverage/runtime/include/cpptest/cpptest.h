/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_cpptest_h__
#define __cpptest_cpptest_h__

#include "cpptest/common.h"

/**
 * Initialize C++test runtime
 */
CPPTEST_RUNTIME_API
void CDECL_CALL CppTest_InitializeRuntime(void);

/**
 * Finalize C++test runtime
 */
CPPTEST_RUNTIME_API
void CDECL_CALL CppTest_FinalizeRuntime(void);

/**
 * Start test. 
 */
CPPTEST_RUNTIME_API
void CDECL_CALL CppTest_TestStart(const char* testName);

/**
 * Stop test.
 */
CPPTEST_RUNTIME_API
void CDECL_CALL CppTest_TestStop(void);

/**
 * Send coverage buffers
 */
CPPTEST_RUNTIME_API
void CDECL_CALL CppTest_SendCoverage(void);

#endif /* __cpptest_cpptest_h__ */
