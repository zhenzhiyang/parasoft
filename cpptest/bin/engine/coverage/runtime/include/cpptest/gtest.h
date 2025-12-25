/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_gtest_h__
#define __cpptest_gtest_h__

#include "cpptest/cpptest.h"
#include "gtest/gtest.h"


class CppTest_GoogleTestListener : public ::testing::EmptyTestEventListener
{
public:
    virtual void OnTestStart(const ::testing::TestInfo& test_info)
    {
        std::string testFullName = std::string(test_info.test_case_name()) + "::" + test_info.name();
        CppTest_TestStart(testFullName.c_str());
    }

    virtual void OnTestEnd(const ::testing::TestInfo& test_info)
    {
        CppTest_TestStop();
    }

    static void Append()
    {
        ::testing::TestEventListeners& listeners = ::testing::UnitTest::GetInstance()->listeners();
        listeners.Append(new CppTest_GoogleTestListener());
    }
};



#endif /* __cpptest_gtest_h__ */
