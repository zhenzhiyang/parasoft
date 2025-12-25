/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#ifndef __CppTest_Coverage_h__
#define __CppTest_Coverage_h__

#include "cpptest_portinfo.h"

#define CPPTEST_COVERAGE_FAST_COVERAGE_FLAG (1 << 6)
#define CPPTEST_COVERAGE_DETECT_CORRUPTION_FLAG (1 << 7)
#define CPPTEST_COVERAGE_INITIALIZE_BUFFERS_FLAG (1 << 8)

typedef struct CppTestCoverageInfoStruct
{
    unsigned int id;
    unsigned char externalId[8];
    int idAssociationWasSent;
    struct CppTestCoverageInfoStruct* prev;
    unsigned int covDataUnitSize;
    unsigned char* data;
    unsigned int size;
    unsigned int funcDataOffset;
    unsigned int flags;
} CppTestCoverageInfo;

/**
 * Initialize CppTestCoverageInfo struct.
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestInitializeCoverageInfo(CppTestCoverageInfo* info);

/**
 * Returns 1 if coverage is enabled or 0 in other case.
 * This function is called at the very beginning of the instrumented
 * function.
 *
 * @param info coverage info struct
 * @param funcId function id
 *
 * @return 1 if coverage is enabled or 0 in other case
 */
CPPTEST_RUNTIME_API
unsigned CDECL_CALL cpptestCoverageFunction(CppTestCoverageInfo* info, unsigned int funcId);

/**
 * Returns function call identifier which is unique in a program execution.
 * This function is called at the very beginning of the instrumented
 * function. Each time it is called, it should return different value.
 *
 * @param info coverage info struct
 * @param funcId function id
 *
 * @return function call identifier
 */
CPPTEST_RUNTIME_API
unsigned CDECL_CALL cpptestCoverageFunctionCall(CppTestCoverageInfo* info, unsigned int funcId);


/**
 * Statement coverage event.
 * Stores information about statement being executed.
 * If this is the first event in the application, header event
 * is generated and stores first.
 *
 * @param id statement identifier
 * @param offset offset of data in coverage info struct
 * @param info coverage info struct
 * @param funcId function id
 *
 * @see _insure_cov_functop
 */
CPPTEST_RUNTIME_API
unsigned int CDECL_CALL cpptestCoverageStmt(unsigned int id, int offset, CppTestCoverageInfo* info,
                                            unsigned int funcId);

/**
 * Block coverage event.
 * Stores information about entering new block.
 * If this is the first event in the application, header event
 * is generated and stores first.
 *
 * @param id block identifier
 * @param offset offset of data in coverage info struct
 * @param info coverage info struct
 * @param funcCallId function call identifier
 * @param funcId function id
 *
 * @see _insure_cov_functop
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestCoverageBlock(int id, int offset, CppTestCoverageInfo* info,
                                    unsigned int funcCallId, unsigned int funcId);

/**
 * Branch coverage event.
 * Stores information about entering given branch.
 * If this is the first event in the application, header event
 * is generated and stores first.
 *
 * @param val condition value
 * @param id branch id
 * @param offset offset of data in coverage info struct
 * @param info coverage info struct
 * @param funcId function id
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestCoverageBranch(int val, unsigned int id, int offset, CppTestCoverageInfo* info, 
                                     unsigned int funcId);

/**
 * Condition coverage event.
 * Stores information about evaluted condition.
 * If this is the first event in the application, header event
 * is generated and stores first.
 *
 * @param val condition value
 * @param id condition identifier
 * @param falseOffset offset of data in coverage info struct for false value
 * @param trueOffset offset of data in coverage info struct for true value
 * @param info coverage info struct
 * @param funcCallId function call identifier
 * @param funcId function id
 *
 * @return condition value
 *
 * @see _insure_cov_functop
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestCoverageCond(int val, int id, int falseOffset, int trueOffset, CppTestCoverageInfo* info,
                                   unsigned funcCallId, unsigned int funcId);

/**
 * Decision coverage event.
 * Stores information about evaluated decision.
 * If this is the first event in the application, header event
 * is generated and stores first.
 *
 * @param val decision value
 * @param id decision identifier
 * @param info coverage info struct
 * @param funcCallId function call identifier
 * @param funcId function id
 *
 * @return decision value
 *
 * @see _insure_cov_functop
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestCoverageDec(int val, int id, CppTestCoverageInfo* info, unsigned int funcCallId, unsigned int funcId);

/**
 * Call coverage event.
 * Stores information about call being executed.
 * If this is the first event in the application, header event
 * is generated and stores first.
 *
 * @param id call identifier
 * @param offset offset of data in coverage info struct
 * @param info coverage info struct
 * @param funcId function id
 *
 * @see _insure_cov_functop
 */
CPPTEST_RUNTIME_API
int CDECL_CALL cpptestCoverageCall(unsigned int id, int offset, CppTestCoverageInfo* info, unsigned int funcId);

/**
 * Stores information about coverage
 *
 * @return void
 */
CPPTEST_RUNTIME_API
void CDECL_CALL cpptestSendFastCoverage(void);


#endif
