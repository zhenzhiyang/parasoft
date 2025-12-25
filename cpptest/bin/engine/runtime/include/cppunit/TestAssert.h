/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef CPPUNIT_TESTASSERT_H
#define CPPUNIT_TESTASSERT_H

#define CPPUNIT_ASSERT(condition) \
        CPPTEST_ASSERT(condition)

#define CPPUNIT_ASSERT_MESSAGE(message, condition) \
        CPPTEST_ASSERT_MESSAGE(message, condition)

#define CPPUNIT_FAIL(message) \
        CPPTEST_FAIL(message)

#define CPPUNIT_ASSERT_EQUAL(expected, actual) \
        CPPTEST_ASSERT_EQUAL(expected, actual)
    
#define CPPUNIT_ASSERT_EQUAL_MESSAGE(message, expected, actual) \
        CPPTEST_ASSERT_EQUAL_MESSAGE(message, expected, actual)
    
#define CPPUNIT_ASSERT_DOUBLES_EQUAL(expected, actual, delta) \
        CPPTEST_ASSERT_DOUBLES_EQUAL(expected, actual, delta)
    
#define CPPUNIT_ASSERT_THROW(expression, ExceptionType) \
        CPPTEST_ASSERT_THROW(expression, ExceptionType)
    
#define CPPUNIT_ASSERT_NO_THROW(expression) \
        CPPTEST_ASSERT_NO_THROW(expression)

//TODO
#define CPPUNIT_ASSERT_ASSERTION_FAIL(assertion)

//TODO
#define CPPUNIT_ASSERT_ASSERTION_PASS(assertion)

#if CPPUNIT_ENABLE_NAKED_ASSERT
#undef assert
#define assert(c)                 CPPUNIT_ASSERT(c)
#define assertEqual(e,a)          CPPUNIT_ASSERT_EQUAL(e,a)
#define assertDoublesEqual(e,a,d) CPPUNIT_ASSERT_DOUBLES_EQUAL(e,a,d)
#define assertLongsEqual(e,a)     CPPUNIT_ASSERT_EQUAL(e,a)
#endif

#endif  // CPPUNIT_TESTASSERT_H
