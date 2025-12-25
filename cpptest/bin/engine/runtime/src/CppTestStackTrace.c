/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */
#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_runtime.h"

#include "CppTestInternal.h"

/* SYNCHRONIZED: start */
    /* Access to following variables should be synchronized on stackTraceLock variable */
    CPPTEST_LOCK_DECLARE(static, stackTraceLock)
    /* Last func call id */
    static unsigned int _funcCallId = 0U;
/* SYNCHRONIZED: end */

static unsigned int _maxAllowedStackTraceDepth = 0U;

static CppTestStackTraceElement* getNewStackTraceElement(CppTestThreadData* data)
{
    CppTestStackTraceData* sData = &data->stackTraceData; 
    CppTestStackTraceElement* element = 0;

    if (sData->numberOfElements < CPPTEST_STACKTRACE_BLOCK_SIZE) {
        element = &sData->elements[sData->numberOfElements];
        ++sData->numberOfElements;
    } else {
        /* Send buffor */
        cpptestSendStackTraceTable(sData, data->threadId);
        element = &sData->elements[0];
        sData->numberOfElements = 1U;
    }

    return element;
}

static void popStackTraceElement(unsigned int funcCallId)
{
    CppTestStackTraceData* sData = localCurrentStackTraceData();
    CppTestStackTraceElement* element = 0;

    CPPTEST_LOCK(sData->stackTraceLock);
    if (sData->numberOfElements > 0U) {
        element = &sData->elements[sData->numberOfElements - 1U];
        if (element->funcCallId == funcCallId) {
            --sData->numberOfElements;
        } else if (element->funcCallId != 0U) {
            --sData->numberOfElements;
            --element;
            while (sData->numberOfElements > 0U) {
                if (element->funcCallId == 0U) {
                    break;
                } else if (element->funcCallId == funcCallId) {
                    --sData->numberOfElements;
                    break;
                }
                --sData->numberOfElements;
                --element;
            }
        }
    }
    if (sData->numberOfElements == 0U) {
        element = &sData->elements[0];
        sData->numberOfElements = 1U;
        element->tuId = 0U;
        element->stmtId = 0U;
        element->funcCallId = funcCallId;
        element->flags = CPPTEST_STACKTRACE_POP_ELEMENT_FLAG;
    }
    if (sData->depth) {
        --sData->depth;
    }
    CPPTEST_UNLOCK(sData->stackTraceLock);
}

/*--------------------------------------------------------------------------------------------
 * Internal runtime API (function used in other runtime source files, local*)
 *------------------------------------------------------------------------------------------*/

void localInitializeStackTrace(void)
{
    _maxAllowedStackTraceDepth = (unsigned int)cpptestGetUIntPropertyEx("test.max_st_depth", CPPTEST_MAX_ALLOWED_STACK_TRACE_DEPTH);

    CPPTEST_LOCK_INIT(stackTraceLock)
}

void localFinalizeStackTrace(void)
{
}

void localStackTraceDataConstructor(CppTestStackTraceData* sData)
{
    /* thread initializes itself, no synchronization needed */
    sData->numberOfElements = 0U;
    sData->numberOfSentElements = 0U;
    sData->depth = 0U;
    CPPTEST_LOCK_INIT(sData->stackTraceLock)
} 

void localStackTraceDataDestructor(CppTestStackTraceData* sData, unsigned int threadId)
{
    /* Thread does not exists anymore, main thread is cleaning, no synchronization needed */ 

    if (sData->numberOfSentElements) {
        CppTestStackTraceElement* element = 0;

        CPPTEST_LOCK(sData->stackTraceLock);
        element = &sData->elements[0];
        sData->numberOfElements = 1U;
        element->tuId = 0U;
        element->stmtId = 0U;
        element->funcCallId = 0U;
        element->flags = CPPTEST_STACKTRACE_DESTROY_FLAG;
        cpptestSendStackTraceTable(sData, threadId);
        CPPTEST_UNLOCK(sData->stackTraceLock);
    }
    sData->numberOfElements = 0U;
    sData->numberOfSentElements = 0U;
    sData->depth = 0U;
    CPPTEST_LOCK_DESTROY(sData->stackTraceLock)
}
 

static void sendStackTraceTable(CppTestThreadData* data, void* parameter)
{
    CppTestStackTraceData* sData = &data->stackTraceData;

    CPPTEST_LOCK(sData->stackTraceLock);
    if (
#if CPPTEST_THREADS_ENABLED
        !localThreadFinished(&data->thread) && 
#endif
        !CPPTEST_IS_IGNORED_THREAD(data) &&
        (sData->numberOfElements > 0U))
    {
        cpptestSendStackTraceTable(sData, data->threadId);
    }
    CPPTEST_UNLOCK(sData->stackTraceLock);
}

void localSendAllStackTraces(void)
{
    localForEachThread(&sendStackTraceTable, (void*)0);
}

void localSendCurrentThreadStackTrace(void)
{
    CppTestThreadData* data = localCurrentData();
    CppTestStackTraceData* sData = &data->stackTraceData;

    CPPTEST_LOCK(sData->stackTraceLock);
    if (sData->numberOfElements > 0U) {
        cpptestSendStackTraceTable(sData, data->threadId);
    }
    CPPTEST_UNLOCK(sData->stackTraceLock);
}

void localStackTraceTestCaseStart(void)
{
}

void localStackTraceTestCaseEnd(void)
{
    CppTestStackTraceData* sData = localCurrentStackTraceData();

    CPPTEST_LOCK(sData->stackTraceLock);
    sData->numberOfElements = 0U;
    sData->depth = 0U;
    CPPTEST_UNLOCK(sData->stackTraceLock);
}

/*--------------------------------------------------------------------------------------------
 * Functions from runtime API (cpptest*)
 *------------------------------------------------------------------------------------------*/

void CDECL_CALL cpptestIgnoreCurrStackElement(void)
{
    /* no synchronization needed, minor change from current thread  */
    CppTestStackTraceData* sData = 0;

    INITIALIZED_RUNTIME_REQUIRED(NO_RETURN_VALUE)

    sData = localCurrentStackTraceData();
    if (sData->numberOfElements) {
        sData->elements[sData->numberOfElements - 1U].flags |= CPPTEST_STACKTRACE_IGNORED_FLAG;
    }
}

unsigned int CDECL_CALL cpptestStackTraceFuncStartInfo(CppTestTranslationUnitInfo* tui) /* parasoft-suppress METRICS-18 "accepted" */
{
    CppTestThreadData* data = 0;

    INITIALIZED_RUNTIME_REQUIRED(0U)

    if (localIsInsideRuntime()) {
        /* Ignore stack trace events caused by calls from C++test runtime. 
           This may corrupt a test log. */
        return 0U;
    }
    if (tui->id == 0U) {
        localInitializeTranslationUnit(tui);
    }

    data = localCurrentData();
    if (!CPPTEST_IS_IGNORED_THREAD(data)) {
        unsigned int id = 0U;
        CppTestStackTraceData* sData = &data->stackTraceData;
        CppTestStackTraceElement* element = 0;

        CPPTEST_TRACE_FMT(CPPTEST_FMT_4("Function enter (%d): %d:%d:%d", localThreadCurrentId(), tui->id, fileId, line));
        
        if (_maxAllowedStackTraceDepth && sData->depth >= _maxAllowedStackTraceDepth) {
            cpptestTooLargeStackTrace(_maxAllowedStackTraceDepth);
        }

        CPPTEST_LOCK(stackTraceLock);
        id = ++_funcCallId;
        CPPTEST_UNLOCK(stackTraceLock);
        CPPTEST_LOCK(sData->stackTraceLock);
        element = getNewStackTraceElement(data);
        element->tuId = tui->id;
        element->stmtId = 0U;
        element->funcCallId = id;
        element->flags = 0U;
        CPPTEST_UNLOCK(sData->stackTraceLock);
       
        CPPTEST_TRACE_FMT(CPPTEST_FMT_4("Function enter end (%d): %d:%d:%d", localThreadCurrentId(), tui->id, fileId, line));

        ++sData->depth;
        return id;
    }
    return 0U;
}

int CDECL_CALL cpptestStackTraceStmtInfo( /* parasoft-suppress METRICS-18 "accepted" */ 
        unsigned int stmtId, unsigned int funcCallId)
{

    INITIALIZED_RUNTIME_REQUIRED(0)

    /* stmtId should not be a part of stack trace for timeout. Just use current stack trace. */
    cpptestCheckTimeout();

    if (funcCallId != 0U) {
        CppTestStackTraceElement* element = 0;
        CppTestStackTraceData* sData = localCurrentStackTraceData();
        unsigned int numberOfElements = sData->numberOfElements;
       
        
        CPPTEST_LOCK(sData->stackTraceLock);
        CPPTEST_TRACE_FMT(CPPTEST_FMT_3("StackTrace statement (%d): %d:%d", localThreadCurrentId(), stmtId, funcCallId));

        if (numberOfElements) {
            element = &sData->elements[numberOfElements - 1U];
            if (element->funcCallId > funcCallId) {
                do {
                    --element;
                    --numberOfElements;
                } while (numberOfElements && (element->funcCallId > funcCallId));
                sData->numberOfElements = numberOfElements;
            }
        }
        if (numberOfElements) {
            if (element->funcCallId == funcCallId) {
                element->stmtId = stmtId;
            }
        } else {
            element = &sData->elements[0];
            ++sData->numberOfElements;
            element->funcCallId = funcCallId;
            element->tuId = 0U;
            element->stmtId = stmtId;
            element->flags = 0U;
        }
        CPPTEST_TRACE_FMT(CPPTEST_FMT_3("StackTrace statement (%d) finish: %d:%d", localThreadCurrentId(), stmtId, funcCallId));
        CPPTEST_UNLOCK(sData->stackTraceLock);
    }

    return 0;
}

void CDECL_CALL cpptestStackTraceExitCppRoutine(unsigned int funcCallId, int uncaughtException)
{    
    if (funcCallId) {
        INITIALIZED_RUNTIME_REQUIRED(NO_RETURN_VALUE)

        if (!uncaughtException) {
            popStackTraceElement(funcCallId);
        } else {
            CppTestStackTraceData* sData =  localCurrentStackTraceData();
            if (sData->depth) {
                --sData->depth;
            }
        }
    }
}

void CDECL_CALL cpptestStackTraceExitRoutine(unsigned int funcCallId)
{
    if (funcCallId) {
        INITIALIZED_RUNTIME_REQUIRED(NO_RETURN_VALUE)
    
        popStackTraceElement(funcCallId);
    }
}

unsigned int CDECL_CALL cpptestStackTraceExceptionHandlerStartInfo(CppTestTranslationUnitInfo* tui)
{
    return cpptestStackTraceFuncStartInfo(tui);
}

void CDECL_CALL cpptestStackTraceExitExceptionHandler(unsigned int funcCallId, int uncaughtException)
{
    cpptestStackTraceExitCppRoutine(funcCallId, uncaughtException);
}


/*--------------------------------------------------------------------------------------------
 * Functions from C++Test Runtime API (CppTest_*)
 *------------------------------------------------------------------------------------------*/
