/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_extensions_common_utlog_builder_h__
#define __cpptest_extensions_common_utlog_builder_h__

/* parasoft-instrumentation off */

#define TAG_TEST_SUITE_START "TestSuiteStart:"
#define TAG_TEST_SUITE_END   "TestSuiteEnd:"

#define TAG_TEST_START       "TestStart:"
#define TAG_TEST_END         "TestEnd:"

#define TAG_TEST_TYPE        "Test_type:"
#define TAG_TEST_FILE        "Test_file:"
#define TAG_TEST_DETAILS     "Test_details:"
#define TAG_TEST_ATTRIBUTE   "Test_attribute:"

#define VAL_TEST_PASS        "Pass"
#define VAL_TEST_INCOMPLETE  "Incomplete"
#define VAL_TEST_FAILED      "Failed"
#define VAL_TEST_UNKNOWN     "Unknown"

#ifndef CPPTEST_UT_LOG_FILE 
#  define CPPTEST_UT_LOG_FILE "cpptest_results.utlog"
#endif

class UTLogBuilder
{
public:

    typedef enum {PASSED, FAILED, INCOMPLETE} TestStatus;

    static void testStart(std::ostream & resultsStream, std::string testName)
    {
        resultsStream << TAG_TEST_START << testName << std::endl;
    }

    static void testEnd(std::ostream & resultsStream, std::string testName)
    {
        resultsStream << TAG_TEST_END << testName << std::endl;
    }

    static void testStatus(std::ostream & resultsStream, std::string file, int line, 
                           std::string message, TestStatus status)
    {
        resultsStream << TAG_TEST_FILE    << file << ":" << line << std::endl;
        resultsStream << TAG_TEST_TYPE    << toString(status) << std::endl;
        resultsStream << TAG_TEST_DETAILS << message << std::endl;
    }

    static void testAttribute(std::ostream & resultsStream, std::string message)
    {
        resultsStream << TAG_TEST_ATTRIBUTE << " " << message << std::endl;
    }

private:

    static std::string toString(TestStatus status) 
    {
        std::string val;
        switch (status) {
          case PASSED:
            val = VAL_TEST_PASS;
            break;
          case FAILED:
            val = VAL_TEST_FAILED;
            break;
          case INCOMPLETE:
            val = VAL_TEST_INCOMPLETE;
            break;
          default:
            val = VAL_TEST_UNKNOWN;
            break;
        }
        return val;
    }
};

#endif /* __cpptest_extensions_common_utlog_builder_h__ */
