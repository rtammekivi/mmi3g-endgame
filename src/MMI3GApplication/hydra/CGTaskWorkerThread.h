#ifndef CGTASKWORKERTHREAD_H
#define CGTASKWORKERTHREAD_H

#pragma interface

class CGTaskQueue;

class CGWorkerThread {
public:
    CGWorkerThread();
    virtual ~CGWorkerThread();
    virtual void run(void *thread) __asm__("FUN_08c876c0");
    virtual void cancel() __asm__("FUN_08c8769c");
    virtual int resume() __asm__("FUN_08c87718");
    virtual int execute() = 0;
    virtual int wait(int timeout) __asm__("FUN_08c87730");

    int m_4[10];
};

class CHeapUser {
public:
    CHeapUser(int priority);
    int registerUser() __asm__("FUN_080b7ffc");
    int unregisterUser() __asm__("FUN_080b8094");
    virtual void trigger() = 0;
    virtual void notify() = 0;

    int m_4;
    int m_priority;
    int m_c;
    short m_jobs[5];
};

class CGHeapWorkerThread : public CGWorkerThread, public CHeapUser {
public:
    CGHeapWorkerThread();
    virtual ~CGHeapWorkerThread();
    virtual void trigger() __asm__("FUN_080b3da8");
    virtual void notify() __asm__("FUN_080b3dcc");
};

class CGTaskWorkerThread : public CGHeapWorkerThread {
public:
    CGTaskWorkerThread(CGTaskQueue *queue);
    virtual ~CGTaskWorkerThread();
    virtual int execute() __asm__("FUN_080b356c");

    CGTaskQueue *m_queue;
};

#endif
