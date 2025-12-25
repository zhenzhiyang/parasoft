/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_extensions_gtest_results_listener_h__
#define __cpptest_extensions_gtest_results_listener_h__

/* parasoft-instrumentation off */

#include "cpptest/extensions/common/utlog_builder.h"
#include "cpptest/cpptest.h"

#include "gtest/gtest.h"

#include <fstream>

class CppTest_GoogleTestResultsListener : public ::testing::EmptyTestEventListener
{
public:
    CppTest_GoogleTestResultsListener(const char * path = CPPTEST_UT_LOG_FILE)
    {
        resultsStream.open(path, std::ofstream::out | std::ofstream::app);
        if (!resultsStream) {
            std::cerr << "Error opening results file: " << path << std::endl;
            resultsStream.close();
        }
    }

    virtual ~CppTest_GoogleTestResultsListener()
    {
        resultsStream.close();
    }

    virtual void OnTestStart(const ::testing::TestInfo& test_info)
    {
        UTLogBuilder::testStart(resultsStream, fullTestName(test_info));
    }

    virtual void OnTestEnd(const ::testing::TestInfo& test_info)
    {
        // Record test attributes
        for (int i = 0; i < test_info.result()->test_property_count(); i++) {
            const char* key = test_info.result()->GetTestProperty(i).key();
            if (strcmp(key, "Test_attribute") == 0) {
                const char* value = test_info.result()->GetTestProperty(i).value();
                UTLogBuilder::testAttribute(resultsStream, value);
            }
        }

        UTLogBuilder::testEnd(resultsStream, fullTestName(test_info));
    }

    virtual void OnTestPartResult(const ::testing::TestPartResult& test_part_result)
    {
        if (test_part_result.passed()) {
            return;
        }

        UTLogBuilder::testStatus(
            resultsStream,
            test_part_result.file_name() ?  test_part_result.file_name() : VAL_TEST_UNKNOWN,
            test_part_result.line_number(),
            std::string(test_part_result.summary()),
            UTLogBuilder::FAILED
            );
    }

    static void Append()
    {
        ::testing::TestEventListeners& listeners = ::testing::UnitTest::GetInstance()->listeners();
        listeners.Append(new CppTest_GoogleTestResultsListener());
    }

private:

    std::string fullTestName(const ::testing::TestInfo& test_info) 
    {
        return std::string(test_info.test_case_name()) + "::" + test_info.name(); 
    }

    std::ofstream resultsStream;
};

#endif /* __cpptest_extensions_gtest_results_listener_h__ */
