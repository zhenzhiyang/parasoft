/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_extensions_cpputest_test_output_h__
#define __cpptest_extensions_cpputest_test_output_h__

/* parasoft-instrumentation off */

#include "CppUTest/TestFailure.h"
#include "CppUTest/TestOutput.h"
#include "CppUTest/TestRegistry.h"

class CppTest_CppUtestTestOutput : public TestOutput
{
public:
    virtual void printBuffer(const char*)
    {
        // Do nothing
    }
    virtual void flush()
    {
        // Do nothing
    }
    virtual void print(const TestFailure& failure)
    {
        handleFailure(failure);
    }
    virtual void printFailure(const TestFailure& failure)
    {
        handleFailure(failure);
    }
private:
    void handleFailure(const TestFailure& failure)
    {
        CppTest_CppUtestResultsListener* listener = 
            (CppTest_CppUtestResultsListener*) 
                TestRegistry::getCurrentRegistry()->getPluginByName(
                    CppTest_CppUtestResultsListener::getName());
        if (listener) {
            listener->addFailure(failure);
        }
    }
};

#endif /* __cpptest_extensions_cpputest_test_output */
