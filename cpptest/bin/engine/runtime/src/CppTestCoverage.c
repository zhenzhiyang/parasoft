/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */

#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_runtime_i.h"
#include "cpptest_coverage.h"
#include "cpptest_transport.h"
#include "cpptest_common.h"

#include "CppTestInternal.h"

#if CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED
# if !defined(CPPTEST_WIN32) || defined(CPPTEST_CYGWIN)
#  include "unistd.h"
# endif     
#endif

/* 2(tag) + 2(recLen) + 4(PID) */
#define CHUNK_HEADER_SIZE 8U

static int _processId = 0;

static int _collectCoverage = CPPTEST_APPLICATION_MODE;

#define HAS_FAST_COVERAGE(INFO) ((INFO->flags & CPPTEST_COVERAGE_FAST_COVERAGE_FLAG) != 0)
#define DETECT_CORRUPTION(INFO) ((INFO->flags & CPPTEST_COVERAGE_DETECT_CORRUPTION_FLAG) != 0)
#define INITIALIZE_BUFFERS(INFO) ((INFO->flags & CPPTEST_COVERAGE_INITIALIZE_BUFFERS_FLAG) != 0)

/* SYNCHRONIZED: start */
    /* Access to following variables should be synchronized on formattedDataLock variable */
    CPPTEST_LOCK_DECLARE(static, infoListLock) /* parasoft-suppress OPT-11 "ok" */
    /* List of function coverage infos */
    /* List of function coverage infos */
    static CppTestCoverageInfo* _lastCoverageInfo = 0;
    /* Last coverage info Id */
    static unsigned int _lastCoverageInfoId = 0U;
/* SYNCHRONIZED: end */
/* SYNCHRONIZED: start */
    /* Access to following variables should be synchronized on coverageLock variable */
    CPPTEST_LOCK_DECLARE(static, coverageLock) /* parasoft-suppress OPT-11 "ok" */
    /* Last func call id */
    static unsigned int _lastFuncCallId = 1U;
/* SYNCHRONIZED: end */

static const short int _TAG_HEADER = 0x3000;
static const short int _TAG_FUNCTION = 0x3010;
static const short int _TAG_BLOCK = 0x3020;
static const short int _TAG_STATEMENT = 0x3030;
static const short int _TAG_DECISION = 0x3050;
static const short int _TAG_FUNCTION_CALL = 0x3070;
static const short int _TAG_TEST_CASE_BEGIN = 0x3080;
static const short int _TAG_FAST_COV = 0x3090;
static const short int _TAG_BRANCH = 0x30A0;
static const short int _TAG_CONDITION = 0x30B0;
static const short int _TAG_CALL = 0x30C0;
static const short int _TAG_COV_FILE_ID = 0x30D0;


static char* marshallHeader(char* buf, CppTest_SizeType dataLen, int tag)
{
    buf = cpptestMarshallWord((CPPTEST_INT16)tag, buf);
    buf = cpptestMarshallWord((CPPTEST_INT16)dataLen, buf);
    buf = cpptestMarshallDWord(_processId, buf);

    return buf;
}

#define GET_SET_BIT_SHIFT 3U
#define GET_SET_BIT_MASK  7U

#define CPPTEST_GET_BIT(DATA, ID) ((DATA)[(ID) >> GET_SET_BIT_SHIFT] & (1U << ((ID) & GET_SET_BIT_MASK)))
#define CPPTEST_SET_BIT(DATA, ID) ((DATA)[(ID) >> GET_SET_BIT_SHIFT] |= (1U << ((ID) & GET_SET_BIT_MASK)))

static void sendCoverageData(const char *data, CppTest_SizeType len)
{
    CppTestStream* stream = cpptestGetCoverageLogStream();
    cpptestSendData(stream, data, (unsigned int)len);
    cpptestFlushData(stream);
}

static void sendCoverageInfoId(CppTestCoverageInfo* info)
{
    char buffer[CHUNK_HEADER_SIZE + 10U];
    char* buf = marshallHeader(buffer, 10U, _TAG_COV_FILE_ID);
    buf = cpptestMarshallWord((CPPTEST_INT16)info->id, buf);
    *buf++ = info->externalId[0];
    *buf++ = info->externalId[1];
    *buf++ = info->externalId[2];
    *buf++ = info->externalId[3];
    *buf++ = info->externalId[4];
    *buf++ = info->externalId[5];
    *buf++ = info->externalId[6];
    *buf++ = info->externalId[7];
    sendCoverageData(buffer, buf - buffer);
}

static int enterCoverageModule(CppTestCoverageInfo* info)
{
    INITIALIZED_RUNTIME_REQUIRED(0)

    if (!_collectCoverage) {
        return 0;
    }
    if (CPPTEST_IS_IGNORED_CURR_THREAD()) {
        return 0;
    }

    if (info->id == 0U) {
        cpptestInitializeCoverageInfo(info);
    }

    INITIALIZED_COMMUNICATION_REQUIRED()

    if (!info->idAssociationWasSent) {
        sendCoverageInfoId(info);
        info->idAssociationWasSent = 1;
    }

    return 1;
}

static void coverageTestCaseBegin(void)
{
    const char* testSuiteName = localGetCurrentTestCaseIsCpp() ? cpptestGetCurrentTestSuiteName() : 0;
    const char* testCaseName = cpptestGetCurrentTestCaseName();
    
    unsigned int tcLen = cpptestStrLen(testCaseName);
    unsigned int sLen = 0U;

    char* localBuffer = 0;
    char* buf = 0;

#if CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE
    const char* parameters = cpptestGetCurrentTestCaseParameters();
#endif

    if (testSuiteName) {
        sLen += cpptestStrLen(testSuiteName) + 2U;
    }
    sLen += tcLen;
#if CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE
    if (parameters) {
        sLen += cpptestStrLen(parameters) + 1U;
    }
#endif
    sLen += 1U; 
    
    localBuffer = (char*)localInternalMalloc(CHUNK_HEADER_SIZE + 4U + sLen);

    buf = marshallHeader(localBuffer, 4U + sLen, _TAG_TEST_CASE_BEGIN);
    buf = cpptestMarshallDWord(localGetCurrentTestCaseIteration(), buf);

    if (testSuiteName) {
        unsigned int tsLen = cpptestStrLen(testSuiteName);
        cpptestMemCpy(buf, testSuiteName, tsLen);
        buf += tsLen;
        *buf++ = ':';
        *buf++ = ':';
    }
    cpptestMemCpy(buf, testCaseName, tcLen);
    buf += tcLen;
#if CPPTEST_USE_EXTENDED_DATA_SOURCE_ROW_SIGNATURE
    if (parameters) {
        unsigned int pLen = cpptestStrLen(parameters);
        *buf++ = ';';
        cpptestMemCpy(buf, parameters, pLen);
        buf += pLen;
    }
#endif
    *buf++ = 0;

    sendCoverageData(localBuffer, buf - localBuffer);
    localInternalFree(localBuffer);
}

static int isBigEndian(void)
{
    union {
        char c[4];
        int i;
    } u;

    u.i = 34;
    return (u.c[0] == 34) ? 0 : 1;
}

static int hasAnyBitSetInCoverageBuffer(CppTestCoverageInfo* info)
{
    unsigned int i = 0U;

    for (; i < info->size; ++i) {
        if (info->data[i]) {
            return 1;
        }
    }
    return 0;
}

/*--------------------------------------------------------------------------------------------
 * Internal runtime API (function used in other runtime source files, local*)
 *------------------------------------------------------------------------------------------*/

void localInitializeCoverage()
{
#if CPPTEST_MULTI_PROCESSES_COVERAGE_ENABLED
#  if defined(CPPTEST_WIN32) && !defined(CPPTEST_CYGWIN)
    _processId = (int)GetCurrentProcessId(); /* parasoft-suppress PORT-06 "accepted" */
#  else
    _processId = (int)getpid();
#  endif     
#endif
}

void localFinalizeCoverage()
{
    _collectCoverage = 0;
}

void localSendCoverageLogHeader(void)
{
    char buffer[CHUNK_HEADER_SIZE + 2U];
    char* buf = 0;
    
    buf = marshallHeader(buffer, 2U, _TAG_HEADER);
    buf = cpptestMarshallWord((CPPTEST_INT16)isBigEndian(), buf);
    sendCoverageData(buffer, buf - buffer);
}

void localCoverageTestCaseStart(void)
{
    if (cpptestIsCoverageLogEnabled()) {
        CppTestCoverageInfo* info = _lastCoverageInfo;
        while (info) {
            unsigned int i = 0U;
            for (; i < info->size; ++i) {
                info->data[i] = 0U;
            }
            info = info->prev;
        }
        _collectCoverage = 1;
        coverageTestCaseBegin();
    }
}

void localCoverageTestCaseEnd(void)
{
    if (cpptestIsCoverageLogEnabled()) {
        _collectCoverage = 0;
    }
}

/*--------------------------------------------------------------------------------------------
 * Functions from runtime API (cpptest*)
 *------------------------------------------------------------------------------------------*/

int CDECL_CALL cpptestInitializeCoverageInfo(CppTestCoverageInfo* info)
{
    INITIALIZED_RUNTIME_REQUIRED(0)

    CPPTEST_LOCK(infoListLock);   
    if (info->id == 0U) {
        if (INITIALIZE_BUFFERS(info)) {
            unsigned int i = 0U;

            for (; i < info->size; ++i) {
                info->data[i] = 0U;
            }
        }
        info->prev = _lastCoverageInfo;
        _lastCoverageInfo = info;

        /* At the very end, it will mark this entry as initialized (for multi
           threaded environment) */
        info->id = ++_lastCoverageInfoId;
    }
    CPPTEST_UNLOCK(infoListLock);
    return 1;
}


unsigned CDECL_CALL cpptestCoverageFunction(CppTestCoverageInfo* info, unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        /* Doesn't really need synchronization */
        if (CPPTEST_GET_BIT(info->data, info->funcDataOffset + funcId - 1) == 0U) {
            /* First initialization */
            char buffer[CHUNK_HEADER_SIZE + 4U];
            char* buf = marshallHeader(buffer, 4U, _TAG_FUNCTION);
            buf = cpptestMarshallWord((CPPTEST_INT16)info->id, buf);
            buf = cpptestMarshallWord((CPPTEST_INT16)funcId, buf);
            sendCoverageData(buffer, buf - buffer);
            CPPTEST_SET_BIT(info->data, info->funcDataOffset + funcId - 1);
        }
        return 1U;
    }
    return 0U;
}

unsigned CDECL_CALL cpptestCoverageFunctionCall(CppTestCoverageInfo* info, unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        char buffer[CHUNK_HEADER_SIZE + 8U];
        unsigned int funcCallId = 0U;
        char* buf = 0;
            
        CPPTEST_LOCK(coverageLock);
        funcCallId = ++_lastFuncCallId;
        CPPTEST_UNLOCK(coverageLock);

        buf = marshallHeader(buffer, 8U, _TAG_FUNCTION_CALL);
        buf = cpptestMarshallWord((CPPTEST_INT16)info->id, buf);
        buf = cpptestMarshallWord((CPPTEST_INT16)funcId, buf);
        buf = cpptestMarshallDWord(funcCallId, buf);
        sendCoverageData(buffer, buf - buffer);
        
        return funcCallId;
    } else {
        return 0U;
    }
}

unsigned int CDECL_CALL cpptestCoverageStmt(unsigned int id, int offset, CppTestCoverageInfo* info, 
                                            unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        if (offset < 0 || CPPTEST_GET_BIT(info->data, offset + id - 1) == 0U) {
            char buffer[CHUNK_HEADER_SIZE + 8U];
            char* buf = 0;

            if (offset >= 0) {
                CPPTEST_SET_BIT(info->data, offset + id - 1);
            }

            buf = marshallHeader(buffer, 8U, _TAG_STATEMENT);
            buf = cpptestMarshallWord((CPPTEST_INT16)info->id, buf);
            buf = cpptestMarshallWord((CPPTEST_INT16)funcId, buf);
            buf = cpptestMarshallDWord(id, buf);
            sendCoverageData(buffer, buf - buffer);
        }
    }

    return id;
}

int CDECL_CALL cpptestCoverageBlock(int id, int offset, CppTestCoverageInfo* info, 
                                    unsigned int funcCallId, unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        if (offset < 0 || CPPTEST_GET_BIT(info->data, offset + id - 1) == 0U) {
            char buffer[CHUNK_HEADER_SIZE + 12U];
            char* buf = 0;

            if (offset >= 0) {
                CPPTEST_SET_BIT(info->data, offset + id - 1);
            }

            buf = marshallHeader(buffer, 12U, _TAG_BLOCK);
            buf = cpptestMarshallWord((CPPTEST_INT16)info->id, buf);
            buf = cpptestMarshallWord((CPPTEST_INT16)funcId, buf);
            buf = cpptestMarshallDWord(funcCallId, buf);
            buf = cpptestMarshallDWord(id, buf);
            sendCoverageData(buffer, buf - buffer);
        }
    }

    return id;
}

int CDECL_CALL cpptestCoverageBranch(int val, unsigned int id, int offset, CppTestCoverageInfo* info, 
                                     unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        if (!val) {
            ++id;
        }
        if (offset < 0 || CPPTEST_GET_BIT(info->data, offset + id - 1) == 0U) {
            char buffer[CHUNK_HEADER_SIZE + 8U];
            char* buf = 0;

            if (offset >= 0) {
                CPPTEST_SET_BIT(info->data, offset + id - 1);
            }
            buf = marshallHeader(buffer, 8U, _TAG_BRANCH);
            buf = cpptestMarshallWord((CPPTEST_INT16)info->id, buf);
            buf = cpptestMarshallWord((CPPTEST_INT16)funcId, buf);
            buf = cpptestMarshallDWord(id, buf);
            sendCoverageData(buffer, buf - buffer);
        }
    }

    return val;
}

int CDECL_CALL cpptestCoverageDec(int val, int id, CppTestCoverageInfo* info, 
                                  unsigned int funcCallId, unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        char buffer[CHUNK_HEADER_SIZE + 13U];
        char* buf = marshallHeader(buffer, 13U, _TAG_DECISION);
        buf = cpptestMarshallWord((CPPTEST_INT16)info->id, buf);
        buf = cpptestMarshallWord((CPPTEST_INT16)funcId, buf);
        buf = cpptestMarshallDWord(funcCallId, buf);
        buf = cpptestMarshallDWord(id, buf);
        *buf++ = (val ? 1 : 0);
        sendCoverageData(buffer, buf - buffer);
    }
    return val;
}

int CDECL_CALL cpptestCoverageCond(int val, int id, int falseOffset, int trueOffset, CppTestCoverageInfo* info, 
                                   unsigned int funcCallId, unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        int sendEvent = 1;
        if (val) {
            if (trueOffset == -2) {
                sendEvent = 0;
            } else if (trueOffset >= 0) {
                if (CPPTEST_GET_BIT(info->data, trueOffset) == 0U) {
                    CPPTEST_SET_BIT(info->data, trueOffset);
                } else {
                    sendEvent = 0;
                }
            }
        } else {
            if (falseOffset == -2) {
                sendEvent = 0;
            } else if (falseOffset >= 0) {
                if (CPPTEST_GET_BIT(info->data, falseOffset) == 0U) {
                    CPPTEST_SET_BIT(info->data, falseOffset);
                } else {
                    sendEvent = 0;
                }
            }
        }

        if (sendEvent) {
            char buffer[CHUNK_HEADER_SIZE + 13U];
            char* buf =0;

            buf = marshallHeader(buffer, 13U, _TAG_CONDITION);
            buf = cpptestMarshallWord((CPPTEST_INT16)info->id, buf);
            buf = cpptestMarshallWord((CPPTEST_INT16)funcId, buf);
            buf = cpptestMarshallDWord(funcCallId, buf);
            buf = cpptestMarshallDWord(id, buf);
            *buf++ = (val ? 1 : 0);
            sendCoverageData(buffer, buf - buffer);
        }
    }
    return val;
}

int CDECL_CALL cpptestCoverageCall(unsigned int id, int offset, CppTestCoverageInfo* info, 
                                   unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        if (offset < 0 || CPPTEST_GET_BIT(info->data, offset + id - 1) == 0U) {
            char buffer[CHUNK_HEADER_SIZE + 8U];
            char* buf = 0;

            if (offset >= 0) {
                CPPTEST_SET_BIT(info->data, offset + id - 1);
            }
            buf = marshallHeader(buffer, 8U, _TAG_CALL);
            buf = cpptestMarshallWord((CPPTEST_INT16)info->id, buf);
            buf = cpptestMarshallWord((CPPTEST_INT16)funcId, buf);
            buf = cpptestMarshallDWord(id, buf);
            sendCoverageData(buffer, buf - buffer);
        }
    }
    return 0;
}

void CDECL_CALL cpptestSendFastCoverage(void) /* parasoft-suppress METRICS-18 "accepted" */
{
    CppTestCoverageInfo* info = _lastCoverageInfo;

    INITIALIZED_COMMUNICATION_REQUIRED()

    for (; info; info = info->prev) {
        if (HAS_FAST_COVERAGE(info) && 
            (info->id != 0U) && 
            hasAnyBitSetInCoverageBuffer(info) && 
            enterCoverageModule(info))
        {
            /* Buffer */
            char buffer[CHUNK_HEADER_SIZE + 4U];
            /* buffer iterator */
            char* buf = 0;
            
            /* add record header */
            buf = marshallHeader(buffer, 4U + info->size, _TAG_FAST_COV);
            /* add translation unit id */
            buf = cpptestMarshallWord((CPPTEST_INT16)info->id, buf);
            /* add size of coverage data unit: 0 -> bit, 1+ -> number of bytes */
            *buf++ = (char)(info->covDataUnitSize);
            /* add the fastCovErrorCheckEnabled flag */
            *buf++ = DETECT_CORRUPTION(info) ? 1 : 0;
            /* send back the header */
            sendCoverageData(buffer, (unsigned int)(buf - buffer)); 
            /* just send the data back */
            sendCoverageData((const char*)info->data, info->size);
        }
    }
}


/*--------------------------------------------------------------------------------------------
 * Functions from C++Test Runtime API (CppTest_*)
 *------------------------------------------------------------------------------------------*/
