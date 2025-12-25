
#include <windows.h>

#define SAVE_LAST_ERROR() \
    DWORD savedLastError = GetLastError()
#define RESTORE_LAST_ERROR() \
    SetLastError(savedLastError)


/****************************************************************************
 *
 * Mutex data
 *
 ****************************************************************************/

static HANDLE _mutexEvent = 0;
static LONG _counter = 0;
static DWORD _threadId = 0;


/****************************************************************************
 *
 * Lock
 *
 ****************************************************************************/

static HANDLE getEvent(void)
{
    SAVE_LAST_ERROR();
    if (InterlockedCompareExchangePointer(&_mutexEvent, 0, 0) == 0) {
        HANDLE event = CreateEvent(NULL, 0, 0, NULL);
        if (!event) {
            CPPTEST_FATAL_FMT(CPPTEST_FMT_1("Cannot create event (%d)", GetCurrentThreadId()));
            /* TODO error */
        }

        if (InterlockedCompareExchangePointer(&_mutexEvent, event, 0)) {
            CloseHandle(event);
        }
    }
    RESTORE_LAST_ERROR();
    return _mutexEvent;
}

int cpptestLock(void)
{
    SAVE_LAST_ERROR();
    DWORD threadId = GetCurrentThreadId(); 

    CPPTEST_TRACE_FMT(CPPTEST_FMT_1("Mutex try-lock (%d)", threadId));
    if (threadId == _threadId) { 
        /* Recusrive call */
        CPPTEST_TRACE(CPPTEST_FMT_1("Mutex recursive call (%d)", threadId));
        RESTORE_LAST_ERROR();
        return 0;
    }

    if (InterlockedIncrement(&_counter) != 1) {
        CPPTEST_TRACE_FMT(CPPTEST_FMT_1("Mutex waiting (%d)", threadId));
        WaitForSingleObject(getEvent(), INFINITE);
    }
    _threadId = threadId;
    CPPTEST_TRACE_FMT(CPPTEST_FMT_1("Mutex locked (%d)", threadId));

    RESTORE_LAST_ERROR();
    return 1;
}

/****************************************************************************
 *
 * Unlock
 *
 ****************************************************************************/

int cpptestUnlock(void)
{
    SAVE_LAST_ERROR();
    CPPTEST_TRACE_FMT(CPPTEST_FMT_1("Mutex unlocking (%d)", GetCurrentThreadId()));
    _threadId = 0;
    if (InterlockedDecrement(&_counter)) {
        CPPTEST_TRACE_FMT(CPPTEST_FMT_1("Mutex signaled (%d)", GetCurrentThreadId()));
        SetEvent(_mutexEvent);
    }
    RESTORE_LAST_ERROR();
    return 1;
}
