#ifndef CHBMUTEX_HPP
#define CHBMUTEX_HPP

#include <pthread.h>
#include "framework/core/base/HBTypes.h"

class CHBMutex
{
public:
    typedef pthread_mutex_t MTXHANDLE;
private:
    MTXHANDLE mMtxHandle;
public:
    CHBMutex(bool, bool);
    ~CHBMutex();
    void lock();
    bool lock(bool);
    void unlock();
private:
    CHBMutex(CHBMutex const&);
    CHBMutex& operator=(CHBMutex const&);
};

#endif
