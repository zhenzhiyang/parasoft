/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __cpptest_extensions_cpputest_test_runner_h__
#define __cpptest_extensions_cpputest_test_runner_h__

/* parasoft-instrumentation off */

#include "CppUTest/CommandLineTestRunner.h"
#include "CppUTest/MemoryLeakWarningPlugin.h"
#include "CppUTest/TestRegistry.h"
#include "cpptest/extensions/cpputest/test_output.h"

class CppTest_CppUtestTestRunner : public CommandLineTestRunner
{
public:
    static int RunAllTests(int ac, char** av) 
    {
        return RunAllTests(ac, (const char**) av);
    }

    static int RunAllTests(int ac, const char** av) 
    {
        int result = 0;
        ConsoleTestOutput backupOutput;
    
        MemoryLeakWarningPlugin memLeakWarn(DEF_PLUGIN_MEM_LEAK);
        memLeakWarn.destroyGlobalDetectorAndTurnOffMemoryLeakDetectionInDestructor(true);
        TestRegistry::getCurrentRegistry()->installPlugin(&memLeakWarn);
    
        {   
            CppTest_CppUtestTestRunner runner(ac, av, TestRegistry::getCurrentRegistry());
            result = runner.runAllTestsMain();
        }   
    
        if (result == 0) {
            backupOutput << memLeakWarn.FinalReport(0);
        }   
        TestRegistry::getCurrentRegistry()->removePluginByName(DEF_PLUGIN_MEM_LEAK);
        return result;
    }

    CppTest_CppUtestTestRunner(int ac, const char** av, TestRegistry* registry) : 
        CommandLineTestRunner(ac, av, registry)
    {
    }

protected:
    TestOutput* createConsoleOutput()
    {
        return createCompositeOutput(CommandLineTestRunner::createConsoleOutput(),
            new CppTest_CppUtestTestOutput());
    }
};

#endif /* __cpptest_extensions_cpputest_test_runner_h__ */
