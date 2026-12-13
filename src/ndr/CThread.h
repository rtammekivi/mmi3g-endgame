#ifndef NDR_CTHREAD_H
#define NDR_CTHREAD_H

#pragma interface

#include <pthread.h>
#include <sched.h>

class IRunnable {
public:
    virtual ~IRunnable();
    virtual void init();
    virtual int run();
};

class CThread {
public:
    CThread(int prio, int policy);
    virtual ~CThread();
    virtual int start(IRunnable *r) __asm__("FUN_08043f8c");
    virtual void requestStop() __asm__("FUN_08044090");
    virtual void stop(int timeoutMs) __asm__("FUN_080440c8");
    int detach() __asm__("FUN_080440a4");
    void loop() __asm__("FUN_08043ff8");
    static void *entry(void *arg) __asm__("FUN_08044070");

    IRunnable *mRunnable;
    pthread_t mTid;
    volatile int mRunning;
    volatile int mSuspended;
    struct sched_param mParam;
    int mPolicy;
    volatile int mLoops;
};



class CThreadOwner {
public:
    CThreadOwner();
    virtual ~CThreadOwner();
    virtual int threadInit() = 0;
    virtual int threadRun() = 0;
    virtual void threadExit(int timeout) = 0;
    virtual CThread *thread() = 0;
    virtual int threadLoops() __asm__("FUN_08044224");
    virtual pthread_t threadId() __asm__("FUN_0804423c");
};
#endif
