#ifndef CATLASCONTAINERJOB_H
#define CATLASCONTAINERJOB_H

#pragma interface

#include "CGHeapObject.h"

class CGHeapReplyQueue {
public:
    void reply(int token, int result) __asm__("FUN_080b8454");
};

struct CGHeapOwner {
    int m_0;
    unsigned short m_token;
};

class CGHeapRequest {
public:
    CGHeapRequest();
    virtual ~CGHeapRequest();
    virtual void request2();
    virtual void request3();
    virtual int execute(CGHeapMutex *mutex);
    virtual void request5();
    virtual void request6();
    virtual void destroy();
    void start(int priority, int flags) __asm__("FUN_08ca7724");
    int waitJob(CGHeapMutex *mutex) __asm__("FUN_080b7ea4");

protected:
    unsigned short m_token;
    int m_8[4];
    CGHeapReplyQueue *m_queue;
    CGHeapObject *m_result;
    CGHeapOwner *m_owner;
    int m_36[43];
};

class CAtlasContainerJob : public CGHeapRequest {
public:
    CAtlasContainerJob(CGHeapReference source, unsigned long long key);
    virtual ~CAtlasContainerJob();
    virtual int execute(CGHeapMutex *mutex);
    virtual void destroy();
    static int create(unsigned long long key, CGHeapReference source, CAtlasContainerJob *&job) __asm__("FUN_08ca79c0");

private:
    CGHeapReference m_source;
    unsigned long long m_key;
    int m_isDone;
};

#endif
