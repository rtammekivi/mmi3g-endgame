#ifndef HBMUTEXACCESS_HPP
#define HBMUTEXACCESS_HPP

#include <pthread.h>
#include "framework/core/base/HBTypes.h"

namespace HBMutexAccess
{
typedef pthread_mutex_t MTXHANDLE;

void create(MTXHANDLE& mtxHandle, bool isAvailable, bool isProcessShareable);
void destroy(MTXHANDLE& mtxHandle);

inline void unlock(MTXHANDLE& mtxHandle)
{
    pthread_mutex_unlock(&mtxHandle);
}

inline bool lock(MTXHANDLE& mtxHandle)
{
    return pthread_mutex_lock(&mtxHandle) == 0;
}
}

#endif
