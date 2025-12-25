/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_extensions_cppunit_coverage_annotator_h__
#define __cpptest_extensions_cppunit_coverage_annotator_h__

/* parasoft-instrumentation off */

#include "cpptest/cpptest.h"

#include "cppunit/Test.h"
#include "cppunit/TestListener.h"
#include "cppunit/TestResult.h"


#ifndef CPPUNIT_NS
#  define CPPUNIT_NS CppUnit
#endif

class CppTest_CppUnitCoverageAnnotator : public CPPUNIT_NS::TestListener
{
public:

    virtual void startTest(CPPUNIT_NS::Test * test) 
    {
        CppTest_TestStart(test->getName().c_str());
    }

    virtual void addFailure(const CPPUNIT_NS::TestFailure & failure) 
    {
    }

    virtual void endTest(CPPUNIT_NS::Test * test) 
    { 
        CppTest_TestStop();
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
};

#endif /* __cpptest_extensions_cppunit_coverage_annotator_h__ */
