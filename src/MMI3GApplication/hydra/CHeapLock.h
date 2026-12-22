#ifndef CHEAPLOCK_H
#define CHEAPLOCK_H

#pragma interface

#include "CMutex.h"

class CHeapLock {
public:
    CHeapLock(CMutex &mutex);
    ~CHeapLock();
    void lock(CMutex *mutex)
    {
        m_mutex = mutex;
        if (mutex)
            mutex->lock();
        m_count++;
    }
    void unlock()
    {
        m_count--;
        if (m_mutex)
            m_mutex->unlock();
    }

    CMutex *m_mutex;
    int m_count;
};

#endif
