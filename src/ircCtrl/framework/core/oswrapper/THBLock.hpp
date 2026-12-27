#ifndef THBLOCK_HPP
#define THBLOCK_HPP

#include "framework/core/oswrapper/CHBMutex.hpp"

template <class T>
class THBLock
{
private:
    T* mpLockable;
public:
    explicit THBLock(T& theObj)
        : mpLockable(&theObj)
    {
        mpLockable->lock();
    }
    ~THBLock()
    {
        mpLockable->unlock();
    }
private:
    THBLock(THBLock const&);
    THBLock& operator=(THBLock const&);
};

typedef THBLock<CHBMutex> CHBMutexLock;

#endif
