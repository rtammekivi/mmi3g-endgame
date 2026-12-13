#ifndef NDR_CSOCKETBASE_H
#define NDR_CSOCKETBASE_H

#pragma interface

#include "CIOSObject.h"

class CSocketBase {
public:
    CSocketBase(int create, int type, int proto);
    CSocketBase(int fd);
    virtual ~CSocketBase();
    virtual int create() __asm__("FUN_08087d44");
    virtual void close() __asm__("FUN_08087e7c");

    int send(const void *buf, int len) __asm__("FUN_08087dd0");
    int receive(void *buf, int *len) __asm__("FUN_08087f6c");
    int fd() __asm__("FUN_08088048");
    int setOption(char on) __asm__("FUN_08088058");
    int state() __asm__("FUN_08088098");
    void setState(int s) __asm__("FUN_080880a8");

    int mProto;
    int mType;
    int mFd;
    int mState;
    CMutex mMutex;
};

#endif
