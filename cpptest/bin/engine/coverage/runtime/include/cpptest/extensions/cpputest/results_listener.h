/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_extensions_cpputest_results_listener_h__
#define __cpptest_extensions_cpputest_results_listener_h__

/* parasoft-instrumentation off */

#include <fstream>
#include <iostream>

#include "cpptest/extensions/common/utlog_builder.h"

#include "CppUTest/TestFailure.h"
#include "CppUTest/TestPlugin.h"
#include "CppUTest/TestResult.h"
#include "CppUTest/Utest.h"

class CppTest_CppUtestResultsListener : public TestPlugin
{
public:

    CppTest_CppUtestResultsListener(const char * path = CPPTEST_UT_LOG_FILE) : TestPlugin(getName())
    {
        resultsStream.open(path, std::ofstream::out | std::ofstream::app);
        if (!resultsStream) {
            std::cerr << "Error opening results file: " << path << std::endl;
            resultsStream.close();
        }
    }

    static const char* getName()
    {
        return "Cpptest Results Listener";
    }

    virtual ~CppTest_CppUtestResultsListener()
    {
        resultsStream.close();
    }

    virtual void preTestAction(UtestShell& test, TestResult& result)
    {
        UTLogBuilder::testStart(resultsStream, test.getFormattedName().asCharString());
    }

    virtual void postTestAction(UtestShell& test, TestResult& result)
    {
        UTLogBuilder::testEnd(resultsStream, test.getFormattedName().asCharString());
    }

    void addFailure(const TestFailure& failure)
    {
        UTLogBuilder::testStatus(
            resultsStream,
            failure.getFileName().asCharString(),
            failure.getTestLineNumber(),
            failure.getMessage().asCharString(),
            UTLogBuilder::FAILED
            );
    }

private:
    std::ofstream resultsStream;
};

#endif /* __cpptest_extensions_cpputest_results_listener_h__ */
