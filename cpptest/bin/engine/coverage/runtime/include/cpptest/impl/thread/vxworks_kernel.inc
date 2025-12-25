
#include <taskLib.h>
#include <taskVarLib.h>
#include <taskHookLib.h>
#include <semLib.h>

/****************************************************************************
 *
 * Mutex data
 *
 ****************************************************************************/

static SEM_ID _mutex = 0;
static int _initialized = 0;
static int _locked = 0;
static int _threadId = 0;

/****************************************************************************
 *
 * Lock
 *
 ****************************************************************************/

static SEM_ID getMutex(CppTestThreadMutex * mutex)
{
    if (!_initialized) {
        taskLock(); /* Prevent concurrent mutex initializing */
        if (!_initialized) {
            _mutex = semMCreate(0);
            _initialized = 1;
        }
        taskUnlock();
    }
    return _mutex;
}

int cpptestLock(void)
{
    int threadId = taskIdSelf(); 
    if (_locked && threadId == _threadId) {
        /* Recusrive call */
        return 0;
    }

    if (semTake(getMutex(), WAIT_FOREVER) == OK) {
        _threadId = threadId;
        _locked = 1;
        return 1;
    }
    return 0;
}

/****************************************************************************
 *
 * Unlock
 *
 ****************************************************************************/

int cpptestUnlock(void)
{
    if(semGive(_mutex) == OK) {
        _locked = 0;
        return 1;
    }
    return 0;
}
