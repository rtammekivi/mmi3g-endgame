#include "swdl/CSwdlLock.hpp"

CSwdlLock::CSwdlLock(CHBMutex& mutex)
    : mMutex(mutex)
{
    mMutex.lock(true);
}

CSwdlLock::~CSwdlLock()
{
    mMutex.unlock();
}

bool CHBMutex::lock(bool wait)
{
    if (wait)
    {
        return pthread_mutex_lock(&mMtxHandle) == 0;
    }
    return pthread_mutex_trylock(&mMtxHandle) == 0;
}
