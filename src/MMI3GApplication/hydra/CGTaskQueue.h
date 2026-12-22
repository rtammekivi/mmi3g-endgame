#ifndef CGTASKQUEUE_H
#define CGTASKQUEUE_H

#pragma interface

#include "CHBString.h"
#include "CGFileResource.h"

class CGTask;
class CGTaskWorkerThread;

struct CGTaskQueueEvent {
    int m_0[5];
    CGTask *m_task;
};

enum { InvalidThreadId = 0x7fff };

class CGTaskEventReceiverBase {
public:
    CGTaskEventReceiverBase();
    virtual ~CGTaskEventReceiverBase();
    void start() __asm__("FUN_080b35c8");
    void stop() __asm__("FUN_080b35dc");

    int m_4[3];
};

class CGTaskEventReceiver : public CGTaskEventReceiverBase {
public:
    CGTaskEventReceiver();
    virtual ~CGTaskEventReceiver();
    virtual void processEvent(CGTaskQueueEvent *event) __asm__("FUN_080b35a4");
};

template <class T> class CGSharedEventReceiver {
public:
    CGSharedEventReceiver()
    {
        if (m_users == 0) {
            m_receiver = new T;
            m_receiver->start();
        }
        m_users++;
    }
    ~CGSharedEventReceiver()
    {
        if (--m_users == 0) {
            m_receiver->stop();
            delete m_receiver;
            m_receiver = 0;
        }
    }

    static T *m_receiver;
    static int m_users;
};

class CGTaskEventBase {
public:
    CGTaskEventBase(CGTask *task);
    void send() __asm__("FUN_080b39ec");

    CGTask *m_task;
};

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

struct CGTaskWorkerThreadLauncher {
    static void run(CGTaskQueue ***parameter, void *thread) __asm__("FUN_080b07dc");
    static short create(CGTaskQueue *&taskQueue, const char *name) __asm__("FUN_080b00a0");
};

#endif
