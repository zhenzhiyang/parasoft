
#include <pthread.h>

#ifndef CPPTEST_WEAK_THREADS_ENABLED
#  define CPPTEST_WEAK_THREADS_ENABLED 0
#endif

#if CPPTEST_WEAK_THREADS_ENABLED
#pragma weak pthread_key_create
#pragma weak pthread_key_delete
#pragma weak pthread_getspecific
#pragma weak pthread_setspecific
#endif

/****************************************************************************
 *
 * Mutex data
 *
 ****************************************************************************/

static pthread_mutex_t _mutex = PTHREAD_MUTEX_INITIALIZER;
static int _locked = 0;
static pthread_t _threadId;


static int threadsSupported(void)
{
#if CPPTEST_WEAK_THREADS_ENABLED == 0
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

static int useThreads = -1;

static int threadsInUse(void)
{
    if (useThreads == -1) {
        if (!threadsSupported()) {
            CPPTEST_FATAL("Threads are not supported by runtime.");     
            useThreads = 0;
        } else {
            useThreads = 1;
        }   
    }
    return useThreads;  
}

/****************************************************************************
 *
 * Lock
 *
 ****************************************************************************/

int cpptestLock(void)
{
    if (threadsInUse()) {
        pthread_t threadId = pthread_self(); 
        if (_locked && pthread_equal(threadId, _threadId)) {
            /* Recusrive call */
            return 0;
        }
        if (pthread_mutex_lock(&_mutex) == 0) {
            _threadId = threadId;
            _locked = 1;
            return 1;
        }
        return 0;
    } else {
        if (_locked) {
            return 0;
        }
        _locked = 1;
        return 1;
    }
}

/****************************************************************************
 *
 * Unlock
 *
 ****************************************************************************/

int cpptestUnlock(void)
{
    if (threadsInUse()) {
        pthread_mutex_unlock(&_mutex);
    }
    _locked = 0;
    return 1;
}
