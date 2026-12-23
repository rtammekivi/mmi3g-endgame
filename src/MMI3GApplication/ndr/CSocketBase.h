#ifndef MMI3GAPPLICATION_CSOCKETBASE_H
#define MMI3GAPPLICATION_CSOCKETBASE_H

#pragma interface

#include "CNdrMutex.h"

class CSocketBase {
public:
    enum { Closed = 0, Created = 1, Connected = 2, Released = 3 };

    CSocketBase(int create, int type, int protocol);
    virtual ~CSocketBase();
    virtual int create() __asm__("FUN_08f5720c");
    virtual void close() __asm__("FUN_08f57344");

    int send(const void *data, int length) __asm__("FUN_08f57298");
    int receive(void *data, int *length) __asm__("FUN_08f57480");

protected:
    int m_protocol;
    int m_type;
    int m_socket;
    int m_state;
    CNdrMutex m_mutex;
};

unsigned parseAddress(const char *text) __asm__("FUN_08f5755c");

#endif
