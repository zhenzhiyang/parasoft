/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef CPPUNIT_EXTENSIONS_HELPERMACROS_H
#define CPPUNIT_EXTENSIONS_HELPERMACROS_H

#include "cpptest.h"

#include "cppunit/TestAssert.h"
#include "cppunit/TestFixture.h"
#include "cppunit/TestCase.h"

#define CPPUNIT_TEST_SUITE(ATestFixtureType) \
    CPPTEST_TEST_SUITE(ATestFixtureType)

// TODO
#define CPPUNIT_TEST_SUB_SUITE(ATestFixtureType, ASuperClass)

#define CPPUNIT_TEST_SUITE_END() \
    CPPTEST_TEST_SUITE_END()

// TODO
#define CPPUNIT_TEST_SUITE_END_ABSTRACT()

// TODO
#define CPPUNIT_TEST_SUITE_ADD_TEST(test)

#define CPPUNIT_TEST(testMethod) \
    CPPTEST_TEST(testMethod)

#define CPPUNIT_TEST_EXCEPTION(testMethod, ExceptionType) \
    CPPTEST_TEST_EXCEPTION(testMethod, ExceptionType)

#define CPPUNIT_TEST_FAIL(testMethod) \
    CPPTEST_TEST_FAIL(testMethod)

// TODO
#define CPPUNIT_TEST_SUITE_ADD_CUSTOM_TESTS(testAdderMethod)

// TODO
#define CPPUNIT_TEST_SUITE_PROPERTY(APropertyKey, APropertyValue)

#define CPPUNIT_TEST_SUITE_REGISTRATION(ATestFixtureType) \
    CPPTEST_TEST_SUITE_REGISTRATION(ATestFixtureType)

#define CPPUNIT_TEST_SUITE_NAMED_REGISTRATION(ATestFixtureType, suiteName) \
    CPPTEST_TEST_SUITE_REGISTRATION(ATestFixtureType)

// TODO
#define CPPUNIT_REGISTRY_ADD(which, to)

// TODO
#define CPPUNIT_REGISTRY_ADD_TO_DEFAULT(which)


#if CPPUNIT_ENABLE_CU_TEST_MACROS

#define CU_TEST_SUITE(tc) CPPUNIT_TEST_SUITE(tc)
#define CU_TEST_SUB_SUITE(tc,sc) CPPUNIT_TEST_SUB_SUITE(tc,sc)
#define CU_TEST(tm) CPPUNIT_TEST(tm)
#define CU_TEST_SUITE_END() CPPUNIT_TEST_SUITE_END()
#define CU_TEST_SUITE_REGISTRATION(tc) CPPUNIT_TEST_SUITE_REGISTRATION(tc)

#endif

#endif  // CPPUNIT_EXTENSIONS_HELPERMACROS_H
