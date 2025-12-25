
#include "cpptest/instrumentation.h"

#define OPTIMIZE_FUNCTIONS(INFO) ((INFO->flags & CPPTEST_COVERAGE_OPTIMIZE_FUNCTIONS_FLAG) != 0)
#define OPTIMIZE_STATEMENTS(INFO) ((INFO->flags & CPPTEST_COVERAGE_OPTIMIZE_STATEMENTS_FLAG) != 0)
#define TRACE_FUNCTION_CALLS(INFO) ((INFO->flags & CPPTEST_COVERAGE_TRACE_FUNCTION_CALLS_FLAG) != 0)
#define HAS_FAST_COVERAGE(INFO) ((INFO->flags & CPPTEST_COVERAGE_FAST_COVERAGE_FLAG) != 0)
#define DETECT_CORRUPTION(INFO) ((INFO->flags & CPPTEST_COVERAGE_DETECT_CORRUPTION_FLAG) != 0)
#define INITIALIZE_BUFFERS(INFO) ((INFO->flags & CPPTEST_COVERAGE_INITIALIZE_BUFFERS_FLAG) != 0)

#define _TAG_HEADER         0x3000
#define _TAG_FUNCTION       0x3010
#define _TAG_BLOCK          0x3020
#define _TAG_STATEMENT      0x3030
#define _TAG_DECISION       0x3050
#define _TAG_FUNCTION_CALL  0x3070
#define _TAG_FAST_COV       0x3090
#define _TAG_BRANCH         0x30A0
#define _TAG_CONDITION      0x30B0
#define _TAG_CALL           0x30C0
#define _TAG_COV_FILE_ID    0x30D0

#define GET_SET_BIT_SHIFT 3U
#define GET_SET_BIT_MASK  7U

#define CPPTEST_GET_BIT(DATA, ID) ((DATA)[(ID) >> GET_SET_BIT_SHIFT] & (1U << ((ID) & GET_SET_BIT_MASK)))
#define CPPTEST_SET_BIT(DATA, ID) ((DATA)[(ID) >> GET_SET_BIT_SHIFT] = \
       (unsigned char)((DATA)[(ID) >> GET_SET_BIT_SHIFT] | (1U << ((ID) & GET_SET_BIT_MASK))))

CPPTEST_using_namespace_std

/* TRUE if coverage log header was sent */
static int _coverageLogHeaderWasSent = 0;
/* List of function coverage infos */
static CppTestCoverageInfo* _lastCoverageInfo = 0;
/* Last coverage info Id */
static unsigned int _lastCoverageInfoId = 0U;
/* Last func call id */
static unsigned int _lastFuncCallId = 1U;


static int isBigEndian(void)
{
    union {
        char c[4];
        int i;
    } u;

    u.i = 34;
    return (u.c[0] == 34) ? 0 : 1;
}

static void sendCoverageLogHeader(void)
{
    char buffer[CHUNK_HEADER_SIZE + 2U];
    char* buf = marshallHeader(buffer, 2U, _TAG_HEADER);

    marshallWord((CPPTEST_INT16)isBigEndian(), buf);
    sendData(buffer, CHUNK_HEADER_SIZE + 2U);
}

static void sendCoverageData(const char* ptr, unsigned int size)
{
    if (!_coverageLogHeaderWasSent) {
        sendCoverageLogHeader();
        _coverageLogHeaderWasSent = 1;
    }

    sendData(ptr, size);
}

static void sendCoverageInfoId(CppTestCoverageInfo* info)
{
    char buffer[CHUNK_HEADER_SIZE + 10U];
    char* buf = marshallHeader(buffer, 10U, _TAG_COV_FILE_ID);
    buf = marshallWord((CPPTEST_INT16)info->id, buf);
    *buf++ = (char)info->externalId[0];
    *buf++ = (char)info->externalId[1];
    *buf++ = (char)info->externalId[2];
    *buf++ = (char)info->externalId[3];
    *buf++ = (char)info->externalId[4];
    *buf++ = (char)info->externalId[5];
    *buf++ = (char)info->externalId[6];
    *buf++ = (char)info->externalId[7];
    sendCoverageData(buffer, CHUNK_HEADER_SIZE + 10U);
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


#define FAST_COVERAGE_HEADER_SIZE 2U + 4U + 4U + 1U + 1U
static void sendFastCoverage(void)
{
    CppTestCoverageInfo* info = _lastCoverageInfo;

    for (; info; info = info->prev) {
        if (HAS_FAST_COVERAGE(info) && 
            (info->id != 0U) && 
            hasAnyBitSetInCoverageBuffer(info))
        {
            /* Buffer */
            char buffer[CHUNK_HEADER_SIZE + 4U];
            /* buffer iterator */
            char* buf = 0;
            
            if (!info->idAssociationWasSent) {
                sendCoverageInfoId(info);
                info->idAssociationWasSent = 1;
            }

            /* add record header */
            buf = marshallHeader(buffer, 4U + info->size, _TAG_FAST_COV);
            /* add translation unit id */
            buf = marshallWord((CPPTEST_INT16)info->id, buf);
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
    cpptestFlushData();
}

static void clearCoverageBuffer(CppTestCoverageInfo* info)
{
    unsigned int i = 0U;

    for (; i < info->size; ++i) {
        info->data[i] = 0U;
    }
}

static void coverageOnTestStartStop(void)
{
    /* 1. Send fast coverage if any */
    sendFastCoverage();

    /* 2. Clear fast coverage buffers and function tabs */
    {
        CppTestCoverageInfo* info = _lastCoverageInfo;
        for (; info; info = info->prev) {
            clearCoverageBuffer(info);
        }
    }
}

static CppTestHandler finalizeRuntimeCoverageHandler = {0, &sendFastCoverage};
static CppTestHandler testStartCoverageHandler = {0, &coverageOnTestStartStop};
static CppTestHandler testStopCoverageHandler = {0, &coverageOnTestStartStop};

static void initializeCoverageInfo(CppTestCoverageInfo* info)
{
    if (_lastCoverageInfoId == 0) {
        addFinalizeRuntimeHandler(&finalizeRuntimeCoverageHandler);
        addTestStartHandler(&testStartCoverageHandler);
        addTestStopHandler(&testStopCoverageHandler);
    }

    if (INITIALIZE_BUFFERS(info)) {
        clearCoverageBuffer(info);
    }

    info->prev = _lastCoverageInfo;
    _lastCoverageInfo = info;

    info->id = ++_lastCoverageInfoId;
    info->idAssociationWasSent = 0;
}

static int enterCoverageModule(CppTestCoverageInfo* info)
{
    if (enterRuntime(CPPTEST_AUTO_INITIALIZE_FLAG)) {
        if (info) {
            if (info->id == 0U) {
                initializeCoverageInfo(info);
            }     
            if (!info->idAssociationWasSent) {
                sendCoverageInfoId(info);
                info->idAssociationWasSent = 1;
            }
        }
        return 1;
    }
    return 0;
}

static void exitCoverageModule(void)
{
    exitRuntime();
}

int CDECL_CALL cpptestInitializeCoverageInfo(CppTestCoverageInfo* info)
{
    if (enterRuntime(CPPTEST_AUTO_INITIALIZE_FLAG)) {
        if (info->id == 0U) {
            initializeCoverageInfo(info);
        }
        exitRuntime();
        return 1;
    } else {
        return 0;
    }
}

unsigned int CDECL_CALL cpptestCoverageFunction(CppTestCoverageInfo* info, unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        /* Doesn't really need synchronization */
        if (CPPTEST_GET_BIT(info->data, info->funcDataOffset + funcId - 1) == 0U) {
            /* First initialization */
            char buffer[CHUNK_HEADER_SIZE + 4U];
            char* buf = marshallHeader(buffer, 4U, _TAG_FUNCTION);
            buf = marshallWord((CPPTEST_INT16)info->id, buf);
            buf = marshallWord((CPPTEST_INT16)funcId, buf);
            sendCoverageData(buffer, (unsigned int)(buf - buffer));
            CPPTEST_SET_BIT(info->data, info->funcDataOffset + funcId - 1);
        }
        exitCoverageModule();
        return 1U;
    } else {
        return 0U;
    }
}

unsigned CDECL_CALL cpptestCoverageFunctionCall(CppTestCoverageInfo* info, unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        char buffer[CHUNK_HEADER_SIZE + 8U];
        unsigned int funcCallId = ++_lastFuncCallId;
        char* buf = 0;
            
        buf = marshallHeader(buffer, 8U, _TAG_FUNCTION_CALL);
        buf = marshallWord((CPPTEST_INT16)info->id, buf);
        buf = marshallWord((CPPTEST_INT16)funcId, buf);
        buf = marshallDWord((CPPTEST_INT32)funcCallId, buf);
        sendCoverageData(buffer, (unsigned int)(buf - buffer));
        exitCoverageModule();
        return funcCallId;
    } else {
        return 0U;
    }
}

unsigned int CDECL_CALL cpptestCoverageStmt(unsigned int id, int offset, CppTestCoverageInfo* info, 
                                            unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        if (offset < 0
            || CPPTEST_GET_BIT(info->data, (unsigned int)offset + id - 1) == 0U)
        {
            char buffer[CHUNK_HEADER_SIZE + 8U];
            char* buf = 0;

            if (offset >= 0) {
                CPPTEST_SET_BIT(info->data, (unsigned int)offset + id - 1);
            }

            buf = marshallHeader(buffer, 8U, _TAG_STATEMENT);
            buf = marshallWord((CPPTEST_INT16)info->id, buf);
            buf = marshallWord((CPPTEST_INT16)funcId, buf);
            buf = marshallDWord((CPPTEST_INT32)id, buf);
            sendCoverageData(buffer, (unsigned int)(buf - buffer));
        }
        exitCoverageModule();
    }

    return id;
}

int unsigned CDECL_CALL cpptestCoverageBlock(unsigned int id,
                                             int offset,
                                             CppTestCoverageInfo* info,
                                             unsigned int funcCallId,
                                             unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        if (offset < 0
            || CPPTEST_GET_BIT(info->data, (unsigned int)offset + id - 1) == 0U)
        {
            char buffer[CHUNK_HEADER_SIZE + 12U];
            char* buf = 0;

            if (offset >= 0) {
                CPPTEST_SET_BIT(info->data, (unsigned int)offset + id - 1);
            }

            buf = marshallHeader(buffer, 12U, _TAG_BLOCK);
            buf = marshallWord((CPPTEST_INT16)info->id, buf);
            buf = marshallWord((CPPTEST_INT16)funcId, buf);
            buf = marshallDWord((CPPTEST_INT32)funcCallId, buf);
            buf = marshallDWord((CPPTEST_INT32)id, buf);
            sendCoverageData(buffer, (unsigned int)(buf - buffer));
        }
        exitCoverageModule();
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
        if (offset < 0
            || CPPTEST_GET_BIT(info->data, (unsigned int)offset + id - 1) == 0U)
        {
            char buffer[CHUNK_HEADER_SIZE + 8U];
            char* buf = 0;

            if (offset >= 0) {
                CPPTEST_SET_BIT(info->data, (unsigned int)offset + id - 1);
            }
            buf = marshallHeader(buffer, 8U, _TAG_BRANCH);
            buf = marshallWord((CPPTEST_INT16)info->id, buf);
            buf = marshallWord((CPPTEST_INT16)funcId, buf);
            buf = marshallDWord((CPPTEST_INT32)id, buf);
            sendCoverageData(buffer, (unsigned int)(buf - buffer));
        }
        exitCoverageModule();
    }

    return val;
}

int CDECL_CALL cpptestCoverageDec(int val, int id, CppTestCoverageInfo* info, 
                                  unsigned int funcCallId, unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        char buffer[CHUNK_HEADER_SIZE + 13U];
        char* buf = marshallHeader(buffer, 13U, _TAG_DECISION);
        buf = marshallWord((CPPTEST_INT16)info->id, buf);
        buf = marshallWord((CPPTEST_INT16)funcId, buf);
        buf = marshallDWord((CPPTEST_INT32)funcCallId, buf);
        buf = marshallDWord(id, buf);
        *buf++ = (val ? 1 : 0);
        sendCoverageData(buffer, (unsigned int)(buf - buffer));
        exitCoverageModule();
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
                if (CPPTEST_GET_BIT(info->data, (unsigned int)trueOffset) == 0U) {
                    CPPTEST_SET_BIT(info->data, (unsigned int)trueOffset);
                } else {
                    sendEvent = 0;
                }
            }
        } else {
            if (falseOffset == -2) {
                sendEvent = 0;
            } else if (falseOffset >= 0) {
                if (CPPTEST_GET_BIT(info->data, (unsigned int)falseOffset) == 0U) {
                    CPPTEST_SET_BIT(info->data, (unsigned int)falseOffset);
                } else {
                    sendEvent = 0;
                }
            }
        }

        if (sendEvent) {
            char buffer[CHUNK_HEADER_SIZE + 13U];
            char* buf =0;

            buf = marshallHeader(buffer, 13U, _TAG_CONDITION);
            buf = marshallWord((CPPTEST_INT16)info->id, buf);
            buf = marshallWord((CPPTEST_INT16)funcId, buf);
            buf = marshallDWord((CPPTEST_INT32)funcCallId, buf);
            buf = marshallDWord(id, buf);
            *buf++ = (val ? 1 : 0);
            sendCoverageData(buffer, (unsigned int)(buf - buffer));
        }
        exitCoverageModule();
    }
    return val;
}

int CDECL_CALL cpptestCoverageCall(unsigned int id, int offset, CppTestCoverageInfo* info, 
                                   unsigned int funcId)
{
    if (enterCoverageModule(info)) {
        if (offset < 0
            || CPPTEST_GET_BIT(info->data, (unsigned int)offset + id - 1) == 0U)
        {
            char buffer[CHUNK_HEADER_SIZE + 8U];
            char* buf = 0;

            if (offset >= 0) {
                CPPTEST_SET_BIT(info->data, (unsigned int)offset + id - 1);
            }
            buf = marshallHeader(buffer, 8U, _TAG_CALL);
            buf = marshallWord((CPPTEST_INT16)info->id, buf);
            buf = marshallWord((CPPTEST_INT16)funcId, buf);
            buf = marshallDWord((CPPTEST_INT32)id, buf);
            sendCoverageData(buffer, (unsigned int)(buf - buffer));
        }
        exitCoverageModule();
    }
    return 0;
}


void CDECL_CALL CppTest_SendCoverage(void)
{
    if (enterRuntime(CPPTEST_FORCE_INITIALIZE_FLAG)) {
        sendFastCoverage();
        exitRuntime();
    }
}
