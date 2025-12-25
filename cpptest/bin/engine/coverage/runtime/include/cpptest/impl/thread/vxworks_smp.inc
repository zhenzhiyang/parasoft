
#include <taskLib.h>
#include <semLib.h>
#include <tlsLib.h>
#include <vxAtomicLib.h>

/****************************************************************************
 *
 * Mutex data
 *
 ****************************************************************************/

static SEM_ID _mutex = 0;
static int _locked = 0;
static int _threadId = 0;

/****************************************************************************
 *
 * Lock
 *
 ****************************************************************************/

#if ((_WRS_VXWORKS_MAJOR == 6) && (_WRS_VXWORKS_MINOR > 8)) || (_WRS_VXWORKS_MAJOR > 6)
#define VX_CAS vxAtomicCas
#else
#define VX_CAS vxCas
#endif

static SEM_ID getMutex(void)
{
    if (_mutex == 0) {
        const SEM_ID tmpMutex = semMCreate(0);

        if (tmpMutex == NULL) {
            CPPTEST_FATAL("Cannot create mutex!");
            /* TODO: handle error */
        }

        if (!VX_CAS((atomic_t*) &_mutex, (atomicVal_t) 0, (atomicVal_t) tmpMutex)) {
            /* destroy unneeded mutex */
            semDelete(tmpMutex);
        }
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
