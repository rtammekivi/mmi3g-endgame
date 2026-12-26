#ifndef CHBCRITICALSECTION_HPP
#define CHBCRITICALSECTION_HPP

#include <pthread.h>
#include "framework/core/oswrapper/HBMutexAccess.hpp"

class CHBCriticalSection
{
public:
    typedef pthread_mutex_t MTXHANDLE;

private:
    MTXHANDLE mMutex;

public:
    CHBCriticalSection();
    ~CHBCriticalSection();
    void lock();
    void unlock();

private:
    CHBCriticalSection(CHBCriticalSection const&);
    CHBCriticalSection& operator=(CHBCriticalSection const&);
};

inline void CHBCriticalSection::lock()
{
    HBMutexAccess::lock(mMutex);
}

inline void CHBCriticalSection::unlock()
{
    HBMutexAccess::unlock(mMutex);
}

#endif
