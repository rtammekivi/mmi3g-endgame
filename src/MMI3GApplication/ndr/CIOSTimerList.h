#ifndef CIOSTIMERLIST_H
#define CIOSTIMERLIST_H

#include "CIOSObject.h"
#include "CNdrMutex.h"

struct CIOSTimer {
    CIOSTimer(int *timerHandle, int timerDelta, CIOSObject *timerOwner)
        : handle(timerHandle), delta(timerDelta), owner(timerOwner)
    {
    }

    int *handle;
    int delta;
    CIOSObject *owner;
};

class CIOSTimerList {
public:
    CIOSTimerList(const int &initial, const int &growth, int timeout);

    int grow(const int &count) __asm__("FUN_08f57728");
    void init(const int &initial, const int &growth) __asm__("FUN_08f577b8");

private:
    CIOSTimer m_invalid;
    int m_count;
    int m_capacity;
    int m_growth;
    CIOSTimer *m_timers;
    CNdrMutex m_mutex;
    int m_timeout;
};

#endif
