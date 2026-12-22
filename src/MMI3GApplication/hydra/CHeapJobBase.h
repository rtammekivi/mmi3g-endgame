#ifndef CHEAPJOBBASE_H
#define CHEAPJOBBASE_H

#pragma interface

#include "CHeapAbstractJobWaiter.h"

class CHeapJobQueue;
class CHeapObject;
class CHeapObjectBasePointer;

class CHeapJobBase {
public:
    CHeapJobBase();
    virtual ~CHeapJobBase();
    virtual void freeJob() __asm__("FUN_080b7e34");
    virtual void start() = 0;
    virtual bool waitJob(CMutex *unlockBefore) __asm__("FUN_080b7ea4");
    virtual void finish(int error) __asm__("FUN_080b7fb0");
    virtual void invalidateDataBuffer() = 0;

    unsigned short m_jobId;
    int m_isFree;
    int m_error;
    int m_10[2];
    CHeapJobQueue *m_jobQueue;
    CHeapObject *m_object;
    CHeapObjectBasePointer *m_pointer;
    void (*m_callback)(CHeapJobBase *job);
    CHeapAbstractJobWaiter *m_waiters[CHeapAbstractJobWaiter::MaximumWaiterAmount];
    int m_waiterAmount;
};

class CHeapJobTask {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual bool perform(CHeapJobBase *job) = 0;
};

#endif
