#ifndef CHBJOBTHREAD_H
#define CHBJOBTHREAD_H

#pragma interface

#include "CHBString.h"

class CHBMutex {
public:
    CHBMutex();
    ~CHBMutex();
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");

private:
    int m_0[2];
};

struct CHBJobId {
    CHBJobId() : m_queue(0), m_number(0) {}
    CHBJobId(unsigned queue, unsigned number) : m_queue(queue), m_number(number) {}
    CHBJobId(const CHBJobId &id) : m_queue(id.m_queue), m_number(id.m_number) {}
    CHBJobId &operator=(const CHBJobId &id)
    {
        m_queue = id.m_queue;
        m_number = id.m_number;
        return *this;
    }

    unsigned m_queue;
    unsigned m_number;
};

int compareJobs(const CHBJobId &a, const CHBJobId &b) __asm__("FUN_08c77f7c");

class CHBJobQueue;

class CHBJob {
public:
    CHBJob();
    virtual ~CHBJob();
    virtual void onStop();
    virtual int execute() = 0;
    virtual void release();
    void stop() __asm__("FUN_08c780f4");

    CHBJobId m_id;
    CHBJob *m_next;
    CHBJob *m_previous;
    int m_stopped;
    int m_stoppable;
    CHBJobQueue *m_queue;
    unsigned m_priority;
};

class CHBJobQueue {
public:
    CHBJobQueue();
    ~CHBJobQueue();
    CHBJobId insert(CHBJob *job, unsigned priority) __asm__("FUN_08c77e3c");
    CHBJob *takeFirst() __asm__("FUN_08c77eb8");
    CHBJob *take(const CHBJobId &id) __asm__("FUN_08c77ee4");
    int contains(const CHBJobId &id) const __asm__("FUN_08c77f4a");

private:
    unsigned m_id;
    unsigned m_number;
    CHBJob *m_first;
    CHBJob *m_last;
};

class CHBJobThread {
public:
    CHBJobThread(const char *name, int suspended);
    ~CHBJobThread();
    CHBJobId add(CHBJob *job) __asm__("FUN_08305dac");
    CHBJobId add(CHBJob *job, unsigned priority) __asm__("FUN_08c77c64");
    int start() __asm__("FUN_08c77c0c");
    int join() __asm__("FUN_08c7795c");
    int isDone(const CHBJobId &id) __asm__("FUN_08c77a40");
    int cancel(const CHBJobId &id) __asm__("FUN_08c77aac");
    int next() __asm__("FUN_08c77b2c");

private:
    enum {
        IDLE = 0,
        RUNNING = 1,
        FAILED = 2
    };

    CHBJobQueue m_queue;
    CHBMutex m_mutex;
    CHBString m_name;
    int m_state;
    unsigned short m_threadId;
    CHBJob *m_job;
};

#endif
