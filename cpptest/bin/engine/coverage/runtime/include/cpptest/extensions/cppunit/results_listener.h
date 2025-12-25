/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_extensions_cppunit_results_listener_h__
#define __cpptest_extensions_cppunit_results_listener_h__

/* parasoft-instrumentation off */

#include "cpptest/cpptest.h"
#include "cpptest/extensions/common/utlog_builder.h"

#include "cppunit/Exception.h"
#include "cppunit/SourceLine.h"
#include "cppunit/SourceLine.h"
#include "cppunit/Test.h"
#include "cppunit/TestListener.h"
#include "cppunit/TestResult.h"
#include "cppunit/TestFailure.h"

#include <fstream>

#ifndef CPPUNIT_NS
#  define CPPUNIT_NS CppUnit
#endif

class CppTest_CppUnitResultsListener : public CPPUNIT_NS::TestListener
{
public:

    CppTest_CppUnitResultsListener(const char * path = CPPTEST_UT_LOG_FILE)
    {
        resultsStream.open(path, std::ofstream::out | std::ofstream::app);
        if (!resultsStream) {
            std::cerr << "Error opening results file: " << path << std::endl;
            resultsStream.close();
        }
    }

    virtual ~CppTest_CppUnitResultsListener()
    {
        resultsStream.close();
    }

    virtual void startTest(CPPUNIT_NS::Test * test)
    {
        UTLogBuilder::testStart(resultsStream, test->getName());
    }

    virtual void addFailure(const CPPUNIT_NS::TestFailure & failure)
    {
        CPPUNIT_NS::SourceLine sourceLine = failure.sourceLine();

        std::string failureDetails = failure.thrownException() != NULL ?
            failure.thrownException()->what() :
            VAL_TEST_UNKNOWN;

        UTLogBuilder::testStatus(
            resultsStream,
            sourceLine.isValid() ? sourceLine.fileName(): VAL_TEST_UNKNOWN,
            sourceLine.isValid() ? sourceLine.lineNumber(): -1,
            failureDetails,
            failure.isError() ? UTLogBuilder::INCOMPLETE : UTLogBuilder::FAILED
            );
    }

    virtual void endTest(CPPUNIT_NS::Test * test)
    {
        UTLogBuilder::testEnd(resultsStream, test->getName());
    }

    virtual void startSuite(CPPUNIT_NS::Test * suite)
    {
    }

    virtual void endSuite(CPPUNIT_NS::Test * suite)
    {
    }

    virtual void startTestRun(CPPUNIT_NS::Test * test, CPPUNIT_NS::TestResult * eventManager)
    {
    }

    virtual void endTestRun(CPPUNIT_NS::Test * test, CPPUNIT_NS::TestResult * eventManager)
    {
    }

private:
    std::ofstream resultsStream;
};

#endif /* __cpptest_extensions_cppunit_results_listener_h__ */
