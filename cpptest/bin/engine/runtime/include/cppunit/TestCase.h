/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef CPPUNIT_TESTCASE_H
#define CPPUNIT_TESTCASE_H

#include "cpptest.h"

#if !defined(CPPTEST_CPPUNIT_NAMESPACE)
#define CPPUNIT_NS CppTest_CppUnit_Namespace
#define CPPTEST_CPPUNIT_NAMESPACE
#endif

namespace CPPUNIT_NS {
    typedef CppTest_TestSuite TestCase;
}

#endif
