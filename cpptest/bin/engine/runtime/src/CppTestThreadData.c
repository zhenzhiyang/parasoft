/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */
#define CPPTEST_RUNTIME_IMPLEMENTATION


#include "cpptest_runtime.h"

#include "CppTestInternal.h"


/* SYNCHRONIZED: start */
    /* Access to following variables should be synchronized */
    CPPTEST_LOCK_DECLARE(static, threadDataListLock)
    /* Main thread data */
    CppTestThreadData mainThreadData;
    /* Last thread data */
    static CppTestThreadData* lastThreadData = 0;
    /* Thread counter */
    static unsigned int threadId = 0U;
/* SYNCHRONIZED: end */

#if CPPTEST_THREADS_ENABLED
static int useThreads = -1;
#endif /* CPPTEST_THREADS_ENABLED */
static CppTestThreadInitCallback threadInitCallback = 0;

#if CPPTEST_THREADS_ENABLED
/* SYNCHRONIZED: start */
    /* Access to following variables should be synchronized */
    CPPTEST_LOCK_DECLARE(static, threadKeyInitializedLock)
    static int threadKeyInitialized = 0;
/* SYNCHRONIZED: end */

static CppTestThreadKey getThreadKey(void)
{
    static CppTestThreadKey threadKey; /* parasoft-suppress CODSTA-04 "no sense at all" */
    if (threadKeyInitialized == 0) {
        CPPTEST_LOCK(threadKeyInitializedLock);
        /* Check it again, in case other thread initialized it */
        if (threadKeyInitialized == 0) {
            /** TODO: error handling */
            localThreadKeyCreate(&threadKey);
            threadKeyInitialized = 1;
        }
        CPPTEST_UNLOCK(threadKeyInitializedLock);
    }
    return threadKey;
}

static void threadDataDestroy(CppTestThreadData* data)
{
    localStackTraceDataDestructor(&data->stackTraceData, data->threadId);
 
    if (!CPPTEST_IS_MAIN_THREAD(data)) {
        localInternalFree(data);
    }
}
#endif

static CppTestThreadData* threadDataAlloc(void)
{
    CppTestThreadData* data = 0;

    CPPTEST_LOCK(threadDataListLock);

    if (threadId == 0U) {
        data = &mainThreadData;
        data->flags = CPPTEST_MAIN_THREAD_FLAG;
    } else {
        data = (CppTestThreadData*)localInternalAlloc(sizeof(CppTestThreadData));
        data->flags = 0U;
    }

    localStackTraceDataConstructor(&data->stackTraceData);

    localRuntimeThreadInit();

#if CPPTEST_THREADS_ENABLED
    if (localAreThreadsInUse()) {
        localThreadInit(&data->thread);
    }
#endif

    data->threadId = ++threadId;
    CPPTEST_WARN_FMT(CPPTEST_FMT_2("Thead info created: %d (%d)", data->threadId, (int)data));

    data->prev = lastThreadData;
    lastThreadData = data;

    CPPTEST_UNLOCK(threadDataListLock);

    return data;
}

static CppTestThreadData* getData(void)
{
    static CppTestThreadData* threadData = 0; /* parasoft-suppress CODSTA-04 "no sense at all" */

#if CPPTEST_THREADS_ENABLED
    if (localAreThreadsInUse()) {
        CppTestThreadKey cppTestThreadKey = getThreadKey();

        void* localThreadData = localThreadGetSpecific(cppTestThreadKey);
        if (!localThreadData) {
            localThreadData = threadDataAlloc();
            threadData = (CppTestThreadData*)localThreadData;
            localThreadSetSpecific(cppTestThreadKey, localThreadData);
 
            /* This should be done after we set tread data. threadInitCallback
               may use (directly on indirectly) instrumented source code. It
               will cause infinite recursion if we won't find thread specific data */
            if (threadInitCallback) {
                threadInitCallback();
            }
        }

        if (CPPTEST_IS_SELF_DESTRUCT_THREAD((CppTestThreadData*)localThreadData)) {
            localThreadExit();
        }

        return (CppTestThreadData*)localThreadData;
    }
#endif    

    if (threadData == 0) {
        threadData = threadDataAlloc();
        if (threadInitCallback) {
            threadInitCallback();
        }
    }
    return threadData;
}

/*--------------------------------------------------------------------------------------------
 * Internal runtime API (function used in other runtime source files, local*)
 *------------------------------------------------------------------------------------------*/

void localForEachThread(CppTestThreadDataCallBack callback, void* parameter)
{
    if (callback && threadId > 0U) {
        CppTestThreadData* data = lastThreadData;

        CPPTEST_LOCK(threadDataListLock);

        while (data) {
            callback(data, parameter);
            data = data->prev;
        };

        CPPTEST_UNLOCK(threadDataListLock);
    }
}

CppTestStackTraceData* localCurrentStackTraceData(void)
{
    return &(getData()->stackTraceData);
}

CppTestThreadData* localCurrentData(void)
{
    return getData();
}

unsigned int localThreadCurrentId(void)
{
    return getData()->threadId;
}

void localThreadTestCaseStart(void)
{
    /* Dont use threadInitCallback for main thread. */
#if CPPTEST_THREADS_ENABLED    
    if (lastThreadData && localAreThreadsInUse()) {

        CppTestThreadData* data = lastThreadData;
        CppTestThreadData** nextPrev = 0;

        CPPTEST_LOCK(threadDataListLock);

        do {
            CppTestThreadData* prev = data->prev;
            if (localThreadFinished(&data->thread)) {
                CPPTEST_LOG_FMT(CPPTEST_FMT_1("Thead info destroyed: %d", data->threadId));
                /* first remove from list ... */
                if (nextPrev) {
                    *nextPrev = data->prev;
                } else {
                    lastThreadData = prev;
                }
                /* then delete it (synchronization) */
                threadDataDestroy(data);
            } else {
                nextPrev = &data->prev;
            }
            data = prev;
        } while (data);

        CPPTEST_UNLOCK(threadDataListLock);        
    }
#endif /* CPPTEST_THREADS_ENABLED */
}

int localAreThreadsInUse(void)
{
#if CPPTEST_THREADS_ENABLED
    if (useThreads == -1) {
        int threadsEnabled = cpptestGetBoolProperty("threads.enabled");
        
        if (threadsEnabled && !localThreadsSupported()) {
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_POSIX
            CPPTEST_FATAL("Threads are not supported by runtime. (Missing -lpthread in linker command line perhaps?)");
#else
            CPPTEST_FATAL("Threads are not supported by runtime.");
#endif        
            useThreads = 0;
        } else {
            useThreads = threadsEnabled;
        }   
    }
    return useThreads;
#else
    return 0;
#endif /* CPPTEST_THREADS_ENABLED */    
}

/*--------------------------------------------------------------------------------------------
 * Functions from runtime API (cpptest*)
 *------------------------------------------------------------------------------------------*/

void CDECL_CALL cpptestSetThreadInitCallback(CppTestThreadInitCallback callback)
{
    threadInitCallback = callback;
}

/*--------------------------------------------------------------------------------------------
 * Functions from C++Test Runtime API (CppTest_*)
 *------------------------------------------------------------------------------------------*/
