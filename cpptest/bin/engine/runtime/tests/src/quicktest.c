/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

/*
    This is a quick test of runtime libraries - use it to confirm they
     work well and you can safely start testing with C++test.
    Use it also when you experience any problems with running
     test-executable or obtaining execution results.

    Tested functionality:
     - file communication: initialization, transfer, finalization
     - post-condition macros (and underlying routines) usage
     - supported data-types: "long long" or "long" only,
                             "long double" or "double" only

    After execution the "cpptest_results.tlog" file is created and filled with
     example results.

    When result contains one well formed "--- TestMessage ---" group
     for each CPPTEST_POST_CONDITION macro, then exececution performed
     successfully and you can pretty safely assume that runtime libraries
     are well built.
*/

#include <stdlib.h>

#include "cpptest.h"

#ifndef CPPTEST_MAIN
#  define CPPTEST_MAIN main
#endif


int CPPTEST_MAIN(int argc, char* argv[])
{
    cpptestInitializeRuntime(0, 0, 0, 0, 0);

    CPPTEST_POST_CONDITION_BOOL("bool test:", 0)
    CPPTEST_POST_CONDITION_BOOL("bool test:", 1)
    CPPTEST_POST_CONDITION_INTEGER("signed integer value test:", -120)
    CPPTEST_POST_CONDITION_UINTEGER("unsigned integer value test:", 130)
    CPPTEST_POST_CONDITION_FLOAT("float test:", 1.797693)
    CPPTEST_POST_CONDITION_CSTR("string test:", "abc")
    CPPTEST_POST_CONDITION_CSTR_N("string test:", "abc", 2)

    cpptestFinalizeRuntime();

    return 0;
}
