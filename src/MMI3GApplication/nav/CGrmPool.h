#ifndef CGRMPOOL_H
#define CGRMPOOL_H

#include "CNavSemaphore.h"

template <class T, int Size>
class CGrmPool {
public:
    CGrmPool();
    ~CGrmPool();
    void releaseFinished();

private:
    struct SEntry {
        SEntry();

        T m_object;
        int m_used;
    };

    SEntry m_entries[Size];
    CNavSemaphore m_semaphore;
};

template <class T, int Size>
CGrmPool<T, Size>::CGrmPool()
{
}

template <class T, int Size>
CGrmPool<T, Size>::~CGrmPool()
{
}

template <class T, int Size>
void CGrmPool<T, Size>::releaseFinished()
{
    if (m_semaphore.enter()) {
        for (int i = 0; i < Size; i++) {
            if (m_entries[i].m_used && m_entries[i].m_object.isFinished())
                m_entries[i].m_used = 0;
        }
        m_semaphore.leave();
    }
}

#endif
