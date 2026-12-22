#ifndef CHEAPABSTRACTJOBWAITER_H
#define CHEAPABSTRACTJOBWAITER_H

#pragma interface

class CMutex;

int getHeapThreadId() __asm__("FUN_080b63e8");

class CHeapAbstractJobWaiter {
public:
    enum { MaximumJobAmount = 5, MaximumWaiterAmount = 40 };

    CHeapAbstractJobWaiter(int threadId);
    virtual bool waitSignal(int jobId) = 0;
    virtual void signal(int jobId) = 0;
    int registerWaiter() __asm__("FUN_080b7ffc");
    bool unregisterWaiter() __asm__("FUN_080b8094");
    bool isWaiting(unsigned jobId) const __asm__("FUN_080b8a38");
    bool wait(unsigned jobId, CMutex *unlockBefore) __asm__("FUN_080b8a5c");
    void finish(unsigned jobId, int error) __asm__("FUN_080b8b20");

    int m_error;
    int m_threadId;
    int m_jobAmount;
    unsigned short m_jobs[MaximumJobAmount];
};

#endif
