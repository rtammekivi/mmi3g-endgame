#ifndef CHBMUTEX_HPP
#define CHBMUTEX_HPP

#include <pthread.h>
#include "framework/core/base/HBTypes.h"
#include "framework/core/oswrapper/HBMutexAccess.hpp"

class CHBMutex
{
public:
    typedef pthread_mutex_t MTXHANDLE;
private:
    MTXHANDLE mMtxHandle;
public:
    CHBMutex(bool isAvailable, bool isProcessShareable);
    ~CHBMutex();
    void lock();
    bool lock(bool);
    void unlock();
private:
    CHBMutex(CHBMutex const&);
    CHBMutex& operator=(CHBMutex const&);
};

inline void CHBMutex::lock()
{
    HBMutexAccess::lock(mMtxHandle);
}

inline void CHBMutex::unlock()
{
    HBMutexAccess::unlock(mMtxHandle);
}

#endif
