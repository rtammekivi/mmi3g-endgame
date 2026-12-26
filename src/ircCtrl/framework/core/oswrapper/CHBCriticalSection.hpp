#ifndef CHBCRITICALSECTION_HPP
#define CHBCRITICALSECTION_HPP

#include <pthread.h>
#include <sys/neutrino.h>
#include "framework/core/oswrapper/THBLock.hpp"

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

typedef THBLock<CHBCriticalSection> CHBCriticalSectionLock;

inline void CHBCriticalSection::lock()
{
    _mutex_lock(&mMutex);
}

inline void CHBCriticalSection::unlock()
{
    _mutex_unlock(&mMutex);
}

#endif
