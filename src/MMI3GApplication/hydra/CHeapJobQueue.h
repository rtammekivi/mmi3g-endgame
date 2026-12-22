#ifndef CHEAPJOBQUEUE_H
#define CHEAPJOBQUEUE_H

#pragma interface

#include "CMutex.h"

class CHeapJobBase;
class CHeapJobTask;

class CHeapJobQueue {
public:
    CHeapJobQueue(unsigned short initialJobId);
    ~CHeapJobQueue();
    unsigned short insertJob(CHeapJobBase *job) __asm__("FUN_080b8240");
    int findJobIndex(unsigned jobId) __asm__("FUN_080b83ac");
    void finishJob(unsigned jobId, int error) __asm__("FUN_080b8454");
    int waitForJob(unsigned jobId, int locked) __asm__("FUN_080b86b0");
    bool isPending(unsigned jobId) __asm__("FUN_080b87d0");
    void invalidateJobDataBuffer(unsigned jobId) __asm__("FUN_080b8814");
    bool performTask(CHeapJobTask *task, unsigned jobId) __asm__("FUN_080b88c4");

    unsigned short m_nextJobId;
    CHeapJobBase **m_jobs;
    int m_jobAmount;
    int m_capacity;
    CMutex m_mutex;
    int m_errors[64];
};

#endif
