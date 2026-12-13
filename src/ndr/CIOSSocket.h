#ifndef NDR_CIOSSOCKET_H
#define NDR_CIOSSOCKET_H

#pragma interface

#include "COutNotify.h"
#include "CSocketBase.h"

class CMsgQueue {
public:
    CMsgQueue(int size);
    ~CMsgQueue();
    int append(int n, const char *buf) __asm__("FUN_08064274");
    class CIOSMsg &next(int *key) __asm__("FUN_0806411c");
    char mData[92];
};

class CIOSMsg {
public:
    CIOSMsg(int type, int key, int flags, const CValue &v);
    CIOSMsg(int kind, int id, int type);
    ~CIOSMsg();
    CIOSMsg &operator=(const CIOSMsg &m) __asm__("FUN_08064d10");
    int kind() __asm__("FUN_08064b30");
    int id() __asm__("FUN_08064ad4");
    int type() __asm__("FUN_08064b60");
    int len() __asm__("FUN_08064c50");
    void *payload() __asm__("FUN_08064c30");
    int setId(int v) __asm__("FUN_08064aa8");
    int setLen(int v) __asm__("FUN_08064b04");
    int setPayload(int n, const void *data) __asm__("FUN_08064b90");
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

    int receive(int n, const char *buf) __asm__("FUN_080602f0");
    int iosWrite(int id, int type, int len, const void *data) __asm__("FUN_08060074");

    CSocketBase mSock;
    void *mBuf;
    int mD4;
    CMsgQueue mQueue;
};

#endif
