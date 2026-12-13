#ifndef NDR_CIOSSOCKET_H
#define NDR_CIOSSOCKET_H

#pragma interface

#include "COutNotify.h"
#include "CSocketBase.h"

class CMsgQueue {
public:
    CMsgQueue(int size);
    ~CMsgQueue();
    char mData[92];
};

class CIOSMsg {
public:
    CIOSMsg(int type, int key, int flags, const CValue &v);
    ~CIOSMsg();
    int mType;
    unsigned mLen;
    const void *mBuf;
};

class CIOSSocket : public COutNotify {
public:
    CIOSSocket(int id);
    CIOSSocket(int id, int fd);
    virtual ~CIOSSocket();
    virtual int isA(const void *type) __asm__("FUN_080605b0");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0805fdc4");
    virtual const char *className() __asm__("FUN_0805fd9c");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_0805ffc0");

    void receive(int n, const char *buf) __asm__("FUN_080602f0");

    CSocketBase mSock;
    void *mBuf;
    int mD4;
    CMsgQueue mQueue;
};

#endif
