#ifndef CGTASKWORKERTHREAD_H
#define CGTASKWORKERTHREAD_H

#pragma interface

#include "CHBWorkerThread.h"
#include "CHeapAbstractJobWaiter.h"

class CGTaskQueue;

class CGWorkerThread : public CHBWorkerBase {
public:
    CGWorkerThread();
    virtual ~CGWorkerThread();
    virtual int execute() __asm__("FUN_08c876c0");
    virtual void stop() __asm__("FUN_08c8769c");
    virtual int resume() __asm__("FUN_08c87718");
    virtual int work() = 0;
    virtual int wait(int timeout) __asm__("FUN_08c87730");

    CHBSemaphore m_event;
    int m_running;
};

class CGHeapWorkerThread : public CGWorkerThread, public CHeapAbstractJobWaiter {
public:
    CGHeapWorkerThread();
    virtual ~CGHeapWorkerThread();
    virtual bool waitSignal(int jobId) __asm__("FUN_080b3da8");
    virtual void signal(int jobId) __asm__("FUN_080b3dcc");
};

class CGTaskWorkerThread : public CGHeapWorkerThread {
public:
    CGTaskWorkerThread(CGTaskQueue *queue);
    virtual ~CGTaskWorkerThread();
    virtual int work() __asm__("FUN_080b356c");

    CGTaskQueue *m_queue;
};

#endif
