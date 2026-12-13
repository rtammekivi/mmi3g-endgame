#ifndef NDR_CTHREADSUPERVISION_H
#define NDR_CTHREADSUPERVISION_H

#include "CContainer.h"
#include "CThread.h"

class CThreadInfo {
public:
    CThreadInfo(int id, CIOSObject *obj, const char *name, int loops);

    int mId;
    CIOSObject *mObj;
    char mName[32];
    int mLoops;
};

class CThreadSupervision : public CContainer, public CThreadOwner {
public:
    CThreadSupervision(int id, const char *name, const char *b, int prio, int policy);
    virtual ~CThreadSupervision();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08049394");
    virtual const char *className() __asm__("FUN_08049344");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_080493cc");
    virtual int threadInit() __asm__("FUN_08049870");
    virtual int threadRun() __asm__("FUN_08049428");
    virtual void threadExit(int timeout) __asm__("FUN_08049564");
    virtual CThread *thread() __asm__("FUN_0804937c");

    CThread mThread;
    TList<CIOSObject *> mList;
    pthread_t mTid;
    int mLoops;
};

#endif
