/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fweb */
/* asmtree-syms: _ZN5TListIP10CIOSObjectE5objAtEi=0x08054448 _ZN5TListIP10CIOSObjectE5countEv=0x08054438 _ZN6CValueC1Ejj=0x080487c0 _ZN6CValueD1Ev=0x08046a20 */
#include <semaphore.h>
#include <stdio.h>
#include <string.h>
#include "CContainer.h"
#include "CThread.h"
#include "TList.h"
#include "CTrace.h"
#include "CValue.h"

extern template class TList<CIOSObject *>;

class CInLVM : public CContainer, public CThreadOwner {
public:
    CInLVM(int id, const char *name, const char *b, int prio, int policy);
    void publishQueues() __asm__("FUN_08054478");
    int queueCommand(const char *cmd) __asm__("FUN_08053f20");

    CThread mThread;
    FILE *mFile;
    int mFd;
    char mdc[0x80];
    char m15c[0x400];
    char m55c[20][0x80];
    int mWrite;
    int mRead;
    int mf64;
    TList<CIOSObject *> mQueue;
    TList<CIOSObject *> mPending;
    int mfa0;
    int mState;
    int mfa8;
    char mLine[0x80];
    char mVersion[0x400];
    char mVariant[0x400];
    char m182c[0x80];
    int mIdle;
    int m18b0;
    sem_t mSem;
};

CContainer *rootObject() __asm__("FUN_08048abc");

static inline int nextSlot(int i)
{
    i++;
    if (i > 19)
        i = 0;
    return i;
}

int CInLVM::queueCommand(const char *cmd)
{
    for (int i = mRead; i != mWrite; i = nextSlot(i)) {
        if (strncmp(m55c[i], cmd, 127) == 0) {
            debugStd("CInLVM identical command not queued %s\n", cmd);
            return 0;
        }
    }
    strncpy(m55c[mWrite], cmd, 127);
    if (++mWrite > 19)
        mWrite = 0;
    if (mWrite == mRead) {
        debugStd("CInLVM queueLVMCommand lost data\n");
        if (++mRead > 19)
            mRead = 0;
    }
    int q;
    if (mRead > mWrite)
        q = mWrite - mRead + 20;
    else
        q = mWrite - mRead;
    debugStd("CInLVM queueCommand [%d] %s\n", q, cmd);
    return 0;
}

void CInLVM::publishQueues()
{
    int i = 0;
    CIOSObject *a = rootObject()->member(0x203b5);
    CValue va(mQueue.count(), 0x400);
    for (; i < mQueue.count(); i++)
        va.setElement((CValue *)mQueue.objAt(i), i);
    CIOSObject *b = rootObject()->member(0x203b4);
    CValue vb(mPending.count(), 0x400);
    for (i = 0; i < mPending.count(); i++)
        vb.setElement((CValue *)mPending.objAt(i), i);
    a->value(-1) = va;
    a->changed();
    a->notifyListeners();
    b->value(-1) = vb;
    b->changed();
    b->notifyListeners();
}
