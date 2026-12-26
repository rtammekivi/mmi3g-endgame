#include "framework/core/base/HBError.hpp"
#include "framework/core/oswrapper/HBMutexAccess.hpp"

namespace HBMutexAccess
{
void create(MTXHANDLE& mtxHandle, bool isAvailable, bool const isProcessShareable)
{
    pthread_mutexattr_t mtxAttr;
    pthread_mutexattr_init(&mtxAttr);
    pthread_mutexattr_setrecursive(&mtxAttr, PTHREAD_RECURSIVE_ENABLE);
    pthread_mutexattr_setpshared(&mtxAttr, isProcessShareable ? PTHREAD_PROCESS_SHARED : PTHREAD_PROCESS_PRIVATE);
    bool const success = pthread_mutex_init(&mtxHandle, &mtxAttr) == 0;
#line 51
    HB_CHEAP_ASSERT(success)
    {
    }
    if (!isAvailable)
    {
        pthread_mutex_lock(&mtxHandle);
    }
    pthread_mutexattr_destroy(&mtxAttr);
}

void destroy(MTXHANDLE& mtxHandle)
{
    bool const success = pthread_mutex_destroy(&mtxHandle) == 0;
#line 68
    HB_CHEAP_ASSERT(success)
    {
    }
}
}
