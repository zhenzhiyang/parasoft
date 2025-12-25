/*
 * (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
 * The use of this source code is governed by the general Parasoft License Agreement.
 * Redistribution strictly prohibited.
 */
#define CPPTEST_RUNTIME_IMPLEMENTATION

#include "cpptest_portinfo.h"

#if CPPTEST_THREADS_ENABLED

# include "cpptest_runtime.h"
# include "cpptest_message.h"
# include "cpptest_transport.h"
# include "cpptest_common.h"

# include "CppTestInternal.h"

# if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
#define SAVE_LAST_ERROR() \
    DWORD savedLastError = GetLastError()
#define RESTORE_LAST_ERROR() \
    SetLastError(savedLastError)
#endif

#if CPPTEST_WEAK_THREADS_ENABLED
#pragma weak pthread_key_create
#pragma weak pthread_key_delete
#pragma weak pthread_getspecific
#pragma weak pthread_setspecific
#endif

#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KWORD
/* TLS realized using __thread keyword */
#define TLS_DATA_SIZE 3
#define TLS_KEY_UNINITIALIZED 0
#define TLS_KEY_INITIALIZED 1
static unsigned int tlsKeys[TLS_DATA_SIZE];
static __thread void* tlsData[TLS_DATA_SIZE];
#endif

#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KERNEL

/* Task local storage data */
#define TLS_DATA_SIZE 3
#define TLS_KEY_UNINITIALIZED 0
#define TLS_KEY_INITIALIZED 1
typedef void* TlsDataType[TLS_DATA_SIZE];
static TlsDataType* tlsData;
static unsigned int tlsKeys[TLS_DATA_SIZE];

/* Handler for tls data deallocation */
int removeTlsData()
{
    if (taskVarGet(taskIdSelf(), (int *)&tlsData) == OK) {
        localInternalFree(tlsData);
    }
    return 0;
}

SEM_ID getMutex(CppTestThreadMutex * mutex)
{
    if (mutex->initialized == 0) {
        taskLock(); /* Prevent concurrent mutex initializing */
        if (mutex->initialized == 0) {
            mutex->mutex = semMCreate(0);
            mutex->initialized = 1;
        }
        taskUnlock();
    }
    return mutex->mutex;
}

#elif CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_RTP

SEM_ID getMutex(CppTestThreadMutex * mutex)
{
    if (mutex->initialized == 0) {
        taskRtpLock(); /* Prevent concurrent mutex initializing */
        if (mutex->initialized == 0) {
            mutex->mutex = semMCreate(0);
            mutex->initialized = 1;
        }
        taskRtpUnlock();
    }
    return mutex->mutex;
}

#elif (CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_SMP) || \
    (CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KWORD)

#include <vxAtomicLib.h>

#if ((_WRS_VXWORKS_MAJOR == 6) && (_WRS_VXWORKS_MINOR > 8)) || (_WRS_VXWORKS_MAJOR > 6)
#define VX_CAS vxAtomicCas
#else
#define VX_CAS vxCas
#endif

static SEM_ID getMutex(CppTestThreadMutex * mutex)
{
    if (mutex->mutex == 0) {
        const SEM_ID tmpMutex = semMCreate(0);

        if (tmpMutex == NULL) {
            CPPTEST_FATAL("Cannot create mutex!");
            /* TODO: handle error */
        }

        if (!VX_CAS((atomic_t*) &(mutex->mutex), (atomicVal_t) 0, (atomicVal_t) tmpMutex)) {
            /* destroy unneeded mutex */
            semDelete(tmpMutex);
        }

        /* TODO: no more neded? mutex->initialized = 1; */
    }

    return mutex->mutex;
}

#elif CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS

static HANDLE getEvent(CppTestThreadMutex* mutex)
{
    SAVE_LAST_ERROR();
    if (InterlockedCompareExchangePointer(&mutex->event, 0, 0) == 0) {

        HANDLE event = CreateEvent(NULL, 0, 0, NULL);
        if (!event)
        {
            CPPTEST_FATAL("Cannot create event");
            /* TODO error */
        }

        if (InterlockedCompareExchangePointer(&mutex->event, event, 0)) {
            CloseHandle(event);
        }
    }
    RESTORE_LAST_ERROR();
    return mutex->event;
}

#endif /* CPPTEST_THREADS_IMPLEMENTATION */

static void threadFinishedCallback(void* thread)
{
    CPPTEST_LOG_FMT(CPPTEST_FMT_1("Thread marked as finished: %p", thread));
    ((CppTestThread*)thread)->finished = 1;
}

/*--------------------------------------------------------------------------------------------
 * Internal runtime API (function used in other runtime source files, local*)
 *------------------------------------------------------------------------------------------*/

void localThreadInit(CppTestThread* thread)
{
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
    SAVE_LAST_ERROR();
    DuplicateHandle(
            /* hSourceProcessHandle */ GetCurrentProcess(),
            /* hSourceHandle */ GetCurrentThread(),
            /* hTargetProcessHandle */ GetCurrentProcess(),
            /* lpTargetHandle */ &thread->thread,
            /* dwDesiredAccess */ 0U,
            /* bInheritHandle */ 0,
            /* dwOptions */ (DWORD)DUPLICATE_SAME_ACCESS);

    thread->finished = 0;
    RESTORE_LAST_ERROR();
#elif CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KERNEL
    static int taskDeleteHookInstalled = 0;
    /* Initialize tls */
    if (taskVarAdd(taskIdSelf(), (int *)&tlsData) != OK)
    {
        /* Error handling code */
    }
    tlsData = localInternalAlloc(sizeof(TlsDataType));
    if (taskDeleteHookInstalled == 0) {
        /* install task delete hook - to deallocate task data mem buffer*/
        taskDeleteHookAdd(removeTlsData);
        taskDeleteHookInstalled = 1;
    }
    thread->thread = taskIdSelf();
    thread->finished = 0;
#elif CPPTEST_THREADS_VXWORKS_RTPORSMP || \
    (CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KWORD)
    thread->thread = taskIdSelf();
    thread->finished = 0;
#else
    static CppTestThreadKey threadKey;
    static int initialized = 0;
    if (initialized == 0) {
        /** TODO: error handling */
        pthread_key_create(&threadKey, &threadFinishedCallback);
        initialized = 1;
    }
    localThreadSetSpecific(threadKey, thread);
    thread->thread = pthread_self();
    thread->finished = 0;
#endif
}

void localThreadDestroy(CppTestThread* thread)
{
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
    SAVE_LAST_ERROR();
    CloseHandle(thread->thread);
    RESTORE_LAST_ERROR();
#else
    /* TODO */
#endif
}

int localThreadKeyCreate(CppTestThreadKey* key)
{
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
    SAVE_LAST_ERROR();
    *key = TlsAlloc();
    RESTORE_LAST_ERROR();
    return *key == TLS_OUT_OF_INDEXES;
#elif CPPTEST_THREADS_VXWORKS_KERNELORKWORD
    unsigned int i = 0;
    for (i = 0; i < TLS_DATA_SIZE; i++) {
        /* initialize a key */
        if (tlsKeys[i] == TLS_KEY_UNINITIALIZED) {
            tlsKeys[i] = TLS_KEY_INITIALIZED;
            *key = i;
            return 0;
        }
    }
    /* Could not initialize the key */
    CPPTEST_WARN("Insufficient number of keys");
    return 1;
#elif CPPTEST_THREADS_VXWORKS_RTPORSMP
    TLS_KEY newKey = 0;
    if ((newKey = tlsKeyCreate()) != ERROR) {
        *key = newKey;
        return 0;
    }
    CPPTEST_WARN("Could not create the key");
    return 1;
#else
    return pthread_key_create(key, 0);
#endif
}

int localThreadKeyDelete(CppTestThreadKey key)
{
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
    int result = 0;
    SAVE_LAST_ERROR();
    result = (TlsFree(key) == 0);
    RESTORE_LAST_ERROR();
    return result;
#elif CPPTEST_THREADS_VXWORKS_KERNELORKWORD
    tlsKeys[key] = TLS_KEY_UNINITIALIZED;
    return 0;
#elif CPPTEST_THREADS_VXWORKS_RTPORSMP
    return 0;
#else
    return pthread_key_delete(key);
#endif
}

void* localThreadGetSpecific(CppTestThreadKey key)
{
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
    void* result = 0;
    SAVE_LAST_ERROR();
    result = TlsGetValue(key);
    RESTORE_LAST_ERROR();
    return result;
#elif CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KERNEL
    if (!tlsData) {
        return 0;
    }
    return (*tlsData)[key];
#elif CPPTEST_THREADS_VXWORKS_RTPORSMP
    return tlsValueGet(key);
#elif CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KWORD
	return tlsData[key];
#else
    return pthread_getspecific(key);
#endif
}

int localThreadSetSpecific(CppTestThreadKey key, void* value)
{
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
    int result = 0;
    SAVE_LAST_ERROR();
    result = (TlsSetValue(key, value) == 0);
    RESTORE_LAST_ERROR();
    return result;
#elif CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KERNEL
    if (!tlsData) {
        return 0;
    }
    (*tlsData)[key] = value;
    return 0;
#elif CPPTEST_THREADS_VXWORKS_RTPORSMP
    if(tlsValueSet(key, value) == OK) {
        return 0;
    }
    return 1;
#elif CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_VXWORKS_KWORD
	tlsData[key] = value;
	return 0;
#else
    return pthread_setspecific(key, value);
#endif
}

int localThreadMutexInit(CppTestThreadMutex* mutex)
{
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
    mutex->event = 0;
    mutex->flag = 0L;
    return 0;
#elif CPPTEST_THREADS_VXWORKS
    mutex->mutex = 0;
    mutex->initialized = 0;
    return 0;
#else
    return pthread_mutex_init(mutex, 0);
#endif
}

int localThreadMutexDestroy(CppTestThreadMutex* mutex)
{
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
    int result = 0;
    SAVE_LAST_ERROR();
    result = (CloseHandle(mutex->event) == 0);
    RESTORE_LAST_ERROR();
    return result;
#elif CPPTEST_THREADS_VXWORKS
    if (mutex->mutex != 0) {
        if (semDelete(mutex->mutex) == OK) {
            mutex->mutex = 0;
            mutex->initialized = 0;
            return 0;
        }
    }
    return 1;
#else
    return pthread_mutex_destroy(mutex);
#endif
}

int localThreadMutexLock(CppTestThreadMutex* mutex)
{
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
    SAVE_LAST_ERROR();
    CPPTEST_TRACE_FMT(CPPTEST_FMT_1("Mutex try-lock (%p)", mutex));
    if (InterlockedIncrement(&mutex->flag) != 1) {
        CPPTEST_TRACE_FMT(CPPTEST_FMT_1("Mutex waiting (%p)", mutex));
        WaitForSingleObject(getEvent(mutex), INFINITE);
    }
    CPPTEST_TRACE_FMT(CPPTEST_FMT_1("Mutex locked (%p)", mutex));
    RESTORE_LAST_ERROR();
    return 0;
#elif CPPTEST_THREADS_VXWORKS
    if (semTake(getMutex(mutex), WAIT_FOREVER) == OK) {
        return 0;
    }
    return 1;
#else
    return pthread_mutex_lock(mutex);
#endif
}

int localThreadMutexUnlock(CppTestThreadMutex* mutex)
{
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
    SAVE_LAST_ERROR();
    CPPTEST_TRACE_FMT(CPPTEST_FMT_1("Mutex unlocking (%p)", mutex));
    if (InterlockedDecrement(&mutex->flag)) {
        CPPTEST_TRACE_FMT(CPPTEST_FMT_1("Mutex signaled (%p)", mutex));
        SetEvent(getEvent(mutex));
    }
    RESTORE_LAST_ERROR();
    return 0;
#elif CPPTEST_THREADS_VXWORKS
    if(semGive(getMutex(mutex)) == OK) {
        return 0;
    }
    return 1;
#else
    return pthread_mutex_unlock(mutex);
#endif
}

void localThreadExit(void)
{
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
    SAVE_LAST_ERROR();
    ExitThread(0U);
    RESTORE_LAST_ERROR();
#elif CPPTEST_THREADS_VXWORKS
    /* TODO: Implement task exit */
#else
    localCurrentData()->thread.finished = 1;
    pthread_exit(0);
#endif
}

int localThreadFinished(CppTestThread* thread)
{
    if (localAreThreadsInUse()) {
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS
        int result = 0;
        SAVE_LAST_ERROR();
        result = (WaitForSingleObject(thread->thread, 0U) == (DWORD)WAIT_OBJECT_0); /* parasoft-suppress MISRA2004-10_1_a "violation in macroh WAIT_OBJECT_O macro - suppress it" */
        RESTORE_LAST_ERROR();
        return result;
#elif CPPTEST_THREADS_VXWORKS
        if (taskIdVerify(thread->thread) == ERROR) {
            /* Taks has finished */
            return 1;
        }
        /* Task is still alive */
        return 0;
#else
        return thread->finished != 0;
#endif
    }
    return 0;
}

int localThreadsSupported(void)
{
#if CPPTEST_THREADS_IMPLEMENTATION == CPPTEST_THREADS_WINDOWS || \
    CPPTEST_WEAK_THREADS_ENABLED == 0 || CPPTEST_THREADS_VXWORKS
    return 1;
#else
    static int ret = -1;

    if (ret == -1) {
        ret = (pthread_key_create != 0) && (pthread_key_delete != 0) &&
            (pthread_getspecific != 0) && (pthread_setspecific != 0);
    }

    return ret;
#endif
}

/*--------------------------------------------------------------------------------------------
 * Functions from runtime API (cpptest*)
 *------------------------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------------------------
 * Functions from C++Test Runtime API (CppTest_*)
 *------------------------------------------------------------------------------------------*/

#else /* !CPPTEST_THREADS_ENABLED */

/* External declaration to avoid compilation warnings */

void  CppTestThread_ExternalDeclaration(void);

#endif /* CPPTEST_THREADS_ENABLED */
