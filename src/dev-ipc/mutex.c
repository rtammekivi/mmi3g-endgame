#include <stdlib.h>
#include "trace.h"
#include "mutex.h"

pthread_mutex_t *mutexCreate(void)
{
    pthread_mutexattr_t attr;
    pthread_mutex_t *mutex = calloc(1, sizeof(*mutex));
    int err;

    if (mutex != NULL) {
        pthread_mutexattr_init(&attr);
        pthread_mutexattr_setrecursive(&attr, PTHREAD_RECURSIVE_ENABLE);
        err = pthread_mutex_init(mutex, &attr);
        if (err != EOK)
            TRACE_ERROR("Mutex: Unable to initialize ('%s')", strerror(err));
        pthread_mutexattr_destroy(&attr);
    }
    return mutex;
}

void mutexDestroy(pthread_mutex_t *mutex)
{
    int err;

    if (mutex != NULL) {
        err = pthread_mutex_destroy(mutex);
        if (err != EOK)
            TRACE_ERROR("Mutex: Unable to destroy ('%s')", strerror(err));
        free(mutex);
    }
}

void mutexLock(pthread_mutex_t *mutex)
{
    int err;

    if (mutex != NULL) {
        err = pthread_mutex_lock(mutex);
        if (err != EOK)
            TRACE_ERROR("Mutex: Unable to lock ('%s')", strerror(err));
    }
}

void mutexUnlock(pthread_mutex_t *mutex)
{
    int err;

    if (mutex != NULL) {
        err = pthread_mutex_unlock(mutex);
        if (err != EOK)
            TRACE_ERROR("Mutex: Unable to unlock ('%s')", strerror(err));
    }
}
