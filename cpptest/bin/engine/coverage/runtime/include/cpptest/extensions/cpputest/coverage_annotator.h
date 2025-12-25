/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_extensions_cpputest_coverage_annotator_h__
#define __cpptest_extensions_cpputest_coverage_annotator_h__

/* parasoft-instrumentation off */

#include "cpptest/cpptest.h"
#include "CppUTest/TestPlugin.h"

class CppTest_CppUtestCoverageAnnotator : public TestPlugin
{
public:

    CppTest_CppUtestCoverageAnnotator() : TestPlugin(getName())
    {
    }

    static const char* getName()
    {
        return "Cpptest Coverage Annotator";
    }

    virtual void preTestAction(UtestShell& test, TestResult& result)
    {
        CppTest_TestStart(test.getFormattedName().asCharString());
    }

    virtual void postTestAction(UtestShell& test, TestResult& result)
    {
        CppTest_TestStop();
    }
};

#endif /* __cpptest_extensions_cpputest_coverage_annotator_h__ */
