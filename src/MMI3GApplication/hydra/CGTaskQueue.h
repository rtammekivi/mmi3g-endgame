#ifndef CGTASKQUEUE_H
#define CGTASKQUEUE_H

#pragma interface

#include "CHBString.h"
#include "CGFileResource.h"

class CGTask;
class CGTaskWorkerThread;

class CGTaskQueueBase {
public:
    CGTaskQueueBase();
    virtual ~CGTaskQueueBase();
    void execute(CGTaskWorkerThread *thread) __asm__("FUN_080b3a20");

    CHBMutexPair m_mutex;
    CHBString m_name;
    short m_threadIds[4];
    unsigned m_threadAmount;
    CGTaskWorkerThread *m_waitingThreads[4];
    unsigned m_waitingAmount;
    CGTask *m_tasks[256];
    unsigned m_taskAmount;
};

class CGTaskQueue : public CGTaskQueueBase {
public:
    CGTaskQueue();
    virtual ~CGTaskQueue();
    virtual void destroy() __asm__("FUN_080afed0");

    static bool create(const CHBString &name, unsigned threadAmount, CGTaskQueue *&taskQueue) __asm__("FUN_080b00c0");
    bool addTask(CGTask *task) __asm__("FUN_080aee8c");
};

#endif
