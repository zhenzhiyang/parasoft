
#include "cpptest/instrumentation.h"

#define _TAG_TEST_START     0x2010
#define _TAG_TEST_STOP      0x2020

typedef struct CppTestHandlerStruct CppTestHandler;
struct CppTestHandlerStruct
{
    CppTestHandler* prev;
    void (*handler)(void);
};


enum CppTestRuntimeStateEnum
{
    RUNTIME_NOT_INITIALIZED,
    RUNTIME_INITIALIZED, 
    RUNTIME_FINALIZED
};
typedef enum CppTestRuntimeStateEnum CppTestRuntimeState;

static volatile CppTestRuntimeState _runtimeState = RUNTIME_NOT_INITIALIZED;

static int _autoFinalizersCounter = 0;
static CppTestHandler* _lastFinalizeRuntimeHandler = 0;
static CppTestHandler* _lastTestStartHandler = 0;
static CppTestHandler* _lastTestStopHandler = 0;

static void addFinalizeRuntimeHandler(CppTestHandler* finalizeRuntimeHandler)
{
    finalizeRuntimeHandler->prev = _lastFinalizeRuntimeHandler;
    _lastFinalizeRuntimeHandler = finalizeRuntimeHandler;
}

static void addTestStartHandler(CppTestHandler* testStartHandler)
{
    testStartHandler->prev = _lastTestStartHandler;
    _lastTestStartHandler = testStartHandler;
}

static void addTestStopHandler(CppTestHandler* testStopHandler)
{
    testStopHandler->prev = _lastTestStopHandler;
    _lastTestStopHandler = testStopHandler;
}

static void initializeRuntime(void)
{
    CppTest_CustomInitialize();
    initializeCommunication();

    _runtimeState = RUNTIME_INITIALIZED;
}

static void finalizeRuntime(void)
{
    CppTestHandler* finalizeRuntimeHandler = _lastFinalizeRuntimeHandler;
    while (finalizeRuntimeHandler) {
        finalizeRuntimeHandler->handler();
        finalizeRuntimeHandler = finalizeRuntimeHandler->prev;
    }

    finalizeCommunication();
    CppTest_CustomFinalize();

    _runtimeState = RUNTIME_FINALIZED;
}

#define CPPTEST_NO_FLAG 0u
#define CPPTEST_FORCE_INITIALIZE_FLAG 1u
#define CPPTEST_AUTO_INITIALIZE_FLAG 2u

static int canEnterRuntime(unsigned flags)
{
    switch (_runtimeState) {
        case RUNTIME_INITIALIZED:
            return 1;
        
        case RUNTIME_NOT_INITIALIZED:
            if ((flags & CPPTEST_FORCE_INITIALIZE_FLAG) != 0) {
                /* Runtime not initialized, force initialization enabled - can enter after initialization */
                return 1;
            } else if (CPPTEST_AUTO_INITIALIZATION && ((flags & CPPTEST_AUTO_INITIALIZE_FLAG) != 0)) {
                /* Runtime not initialized, auto intialization enabled - can enter after initialization */
                return 1;
            } else {
                /* Runtime not initialized, force initialization disabled, auto intialization disabled - cannot enter */
                return 0;
            } 
            
        case RUNTIME_FINALIZED:
            if ((flags & CPPTEST_FORCE_INITIALIZE_FLAG) != 0) {
                /* Runtime finalized, force initialization enabled - can enter after initialization */
                return 1;
            } else {
                /* Runtime finalized, force initialization disabled - cannot enter */
                return 0;
            }
        
        default:
            /* Unknown state */
            return 0;
    }
}

static int enterRuntime(unsigned flags)
{
    if (canEnterRuntime(flags) && cpptestLock()) {
        if (!canEnterRuntime(flags)) {
            cpptestUnlock();
            return 0;
        }
        if (_runtimeState != RUNTIME_INITIALIZED) {
            initializeRuntime();
        }
        return 1;
    }
    return 0;
}

static void exitRuntime(void)
{
    cpptestUnlock();
}

void CDECL_CALL cpptestAutoInitializeRuntime(void)
{
    if (enterRuntime(CPPTEST_AUTO_INITIALIZE_FLAG)) {
        exitRuntime();
    }
}

void CDECL_CALL cpptestAutoFinalizerConstructor(void)
{
    ++_autoFinalizersCounter;
}

void CDECL_CALL cpptestAutoFinalizerDestructor(void)
{
    if (--_autoFinalizersCounter <= 0 && enterRuntime(CPPTEST_NO_FLAG)) {
        finalizeRuntime();
        exitRuntime();
    }
}

void CDECL_CALL cpptestAutoFinalizeRuntime(void)
{
    /* Do nothing if there are auto finalizers */
    if (_autoFinalizersCounter <= 0 && enterRuntime(CPPTEST_NO_FLAG)) {
        finalizeRuntime();
        exitRuntime();
    }
}

void CDECL_CALL CppTest_TestStart(const char* testName)
{
    if (enterRuntime(CPPTEST_FORCE_INITIALIZE_FLAG)) {
        
        /* 1. Call handlers */
        {
            CppTestHandler* testStartHandler = _lastTestStartHandler;
        
            while (testStartHandler) {
                testStartHandler->handler();
                testStartHandler = testStartHandler->prev;
            }
        }

        /* 2. Send test start event */
        {
            char buffer[CHUNK_HEADER_SIZE];
            unsigned int testNameLength = strLen(testName);
        
            marshallHeader(buffer, testNameLength, _TAG_TEST_START);
            sendData(buffer, CHUNK_HEADER_SIZE);
            sendData(testName, testNameLength);
        }

        exitRuntime();
    }
}

void CDECL_CALL CppTest_TestStop(void)
{
    if (enterRuntime(CPPTEST_NO_FLAG)) {

        /* 1. Call handlers */
        {
            CppTestHandler* testStopHandler = _lastTestStopHandler;

            while (testStopHandler) {
                testStopHandler->handler();
                testStopHandler = testStopHandler->prev;
            }
        }

        /* 2. Send test stop event */
        {
            char buffer[CHUNK_HEADER_SIZE];
            
            marshallHeader(buffer, 0U, _TAG_TEST_STOP);
            sendData(buffer, CHUNK_HEADER_SIZE);
        }

        exitRuntime();
    }
}

void CDECL_CALL CppTest_InitializeRuntime(void)
{
    if (enterRuntime(CPPTEST_FORCE_INITIALIZE_FLAG)) {
        exitRuntime();
    }
}

void CDECL_CALL CppTest_FinalizeRuntime(void)
{
    if (enterRuntime(CPPTEST_NO_FLAG)) {
        finalizeRuntime();
        exitRuntime();
    }
}

