#ifndef NDR_CINGPS_H
#define NDR_CINGPS_H

#pragma interface

#include "CComponent.h"
#include "CThread.h"

class CInGps : public CSeAct, public CThreadOwner {
public:
    CInGps(int id, const char *name, const char *b, int prio, int policy);
    virtual ~CInGps();
    virtual int update(const CValue &v, int id) __asm__("FUN_080623d0");
    virtual void onTimer(int t) __asm__("FUN_08061f40");
    virtual int isA(const void *type) __asm__("FUN_080616ac");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08062170");
    virtual const char *className() __asm__("FUN_08061394");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_080620b4");
    virtual int threadInit() __asm__("FUN_0806166c");
    virtual int threadRun() __asm__("FUN_08061b8c");
    virtual void threadExit(int timeout) __asm__("FUN_08061694");
    virtual CThread *thread() __asm__("FUN_080613c8");

    int startTimer(int *handle, int ms) __asm__("FUN_08061950");
    int openDevice(int unused, int flags) __asm__("FUN_080619a0");

    CThread mThread;
    int mFd;
    char mBuf[2048];
    int mCfg[7];
    char m8d8[0x10c];
    char m9e4[0x1b0];
    char mb94[0x1b4];
    char md48[0x204];
    int mf4c;
    int mf50;
    CSeAct mPos;
    CValue mfc4;
    CValue mfd4;
};

#endif
