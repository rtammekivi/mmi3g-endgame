#ifndef CLWTJOBBASE_H
#define CLWTJOBBASE_H

#pragma interface

#include "CISLitSearchPool.h"

class CNavDataQueue;

struct SLwtRequest {
    CNavDataQueue *m_queue;
    int m_4;
    unsigned short m_job;
    unsigned short m_handle;
    int m_12;
};

struct SLwtResult {
    int m_type;
    unsigned short m_job;
    unsigned short m_handle;
    int m_error;
};

class CLwtJobBase {
public:
    CLwtJobBase();
    virtual ~CLwtJobBase();
    virtual int openDatabase() __asm__("FUN_08f0d9d8");
    virtual void closeDatabase() __asm__("FUN_08f0d928");
    virtual int handleRequest(CNavDataQueue *queue) = 0;
    virtual int checkRequest(CNavDataQueue *queue);
    virtual int handleStatus(CNavDataQueue *queue);
    virtual void cancel();
    virtual int getDelay();

    void *getRequest(CNavDataQueue *queue) __asm__("FUN_08f0cad8");
    void *getNextRequest(CNavDataQueue *queue) __asm__("FUN_08f0da34");
    void *getResultMessage(void *request, int size, int type) __asm__("FUN_08f0da6c");
    void releaseResultMessage(void *request, int size) __asm__("FUN_08f0dab8");

    int m_4;
    CISLitSearchPool *m_pool;
    CISLitDatabaseIterator *m_iterator;
};

#endif
