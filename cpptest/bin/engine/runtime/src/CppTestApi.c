/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_runtime.h"

#include "CppTestInternal.h"


int CDECL_CALL CppTest_IsCurrentTestCase(const char * id)
{
    const char *currTestCaseName = cpptestGetCurrentTestCaseName();

    return (id && currTestCaseName && (0 == cpptestStrCmp(currTestCaseName, id)));
}

const char* CDECL_CALL CppTest_GetCurrentTestCaseName()
{
    return cpptestGetCurrentTestCaseName();
}

const char* CDECL_CALL CppTest_GetCurrentTestSuiteName()
{
    return cpptestGetCurrentTestSuiteName();
}
