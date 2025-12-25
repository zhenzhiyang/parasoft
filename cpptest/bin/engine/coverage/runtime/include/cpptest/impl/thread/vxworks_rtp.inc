
#include <taskLib.h>
#include <semLib.h>
#include <tlsLib.h>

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

static SEM_ID getMutex(void)
{
    if (!_initialized) {
        taskRtpLock(); /* Prevent concurrent mutex initializing */
        if (!_initialized) {
            _mutex = semMCreate(0);
            _initialized = 1;
        }
        taskRtpUnlock();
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
