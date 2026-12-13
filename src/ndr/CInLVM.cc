/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x08054f70 _ZN5TListIP10CIOSObjectED0Ev=0x080551e8 _ZN5TListIP10CIOSObjectE3addEiS1_=0x080552e8 _ZN5TListIP10CIOSObjectE9removeObjES1_=0x08056198 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x080561f6 _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x08056228 _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x08056276 _ZN5TListIP10CIOSObjectE7findKeyEi=0x080562b2 _ZN5TListIP10CIOSObjectE7findObjES1_=0x080562e8 _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x08056322 _ZN5TListIP10CIOSObjectE5objAtEi=0x08054448 _ZN5TListIP10CIOSObjectE5keyAtEi=0x08056362 _ZN5TListIP10CIOSObjectE5countEv=0x08054438 _ZN5TListIP10CIOSObjectE5clearEv=0x08054bfc _ZN5TListIP10CIOSObjectE4findEiS1_=0x0805522c _ZN5TListIP10CIOSObjectE8removeAtEi=0x08056390 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x0805640c _ZN5TListIP10CIOSObjectE4initERKiS4_=0x08055f78 _ZN5TListIP10CIOSObjectE4growERKi=0x08055270 _ZN5TListIP10CIOSObjectE9freeIndexEv=0x08055214 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x08055f98 _ZTV5TListIP10CIOSObjectE=0x0808ddb8 */
/* asmtree-syms: _ZTV6CInLVM=0x0808d2b8 _ZN6CInLVMD1Ev=0x080550d0 _ZN6CInLVMD0Ev=0x08054fa0 _ZN10CContainerD2Ev=0x0804621c _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadD1Ev=0x0804419c */
#include <semaphore.h>
#include <stdio.h>
#include <string.h>
#include "CContainer.h"
#include "CThread.h"
#include "TList.h"
#include "CTrace.h"

class CInLVM : public CContainer, public CThreadOwner {
public:
    CInLVM(int id, const char *name, const char *b, int prio, int policy);
    virtual ~CInLVM();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08053d00");
    virtual const char *className() __asm__("FUN_08053cb0");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08054034");
    virtual int threadInit() __asm__("FUN_08053d48");
    virtual int threadRun() __asm__("FUN_08055d40");
    virtual void threadExit(int timeout) __asm__("FUN_08053e70");
    virtual CThread *thread() __asm__("FUN_08053ce8");

    int split(char *s, char **tok, int max, const char *sep) __asm__("FUN_08053e8c");
    void clearQueues() __asm__("FUN_08054c3c");

    CThread mThread;
    FILE *mFile;
    int mFd;
    char mdc[0xf68 - 0xdc];
    TList<CIOSObject *> mQueue;
    TList<CIOSObject *> mPending;
    int mfa0;
    int mState;
    int mfa8;
    char mLine[0x80];
    char m102c_pad[0x102c - 0x102c];
    char mVersion[0x400];
    char mVariant[0x400];
    char m182c[0x18ac - 0x182c];
    int mIdle;
    int m18b0;
    sem_t mSem;
};

extern CClassInfo inLVMClass __asm__("d_0809afa0");
extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
CContainer *rootObject() __asm__("FUN_08048abc");

const char *CInLVM::className()
{
    const char *n = inLVMClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CThread *CInLVM::thread()
{
    return &mThread;
}

CIOSObject *CInLVM::cast(const CClassInfo *info)
{
    if (info == &inLVMClass)
        return this;
    if (__builtin_expect(info == &threadOwnerClass, 1))
        return (CIOSObject *)(CThreadOwner *)this;
    return CContainer::cast(info);
}

int CInLVM::threadInit()
{
    debugStd("Ndr::CInLVM::init()\n");
    rootObject()->member(0x203ba)->value(-1).get(0x400, mVariant);
    rootObject()->member(0x203b9)->value(-1).get(0x400, mVersion);
    rootObject()->member(0x203b6)->addListener(this, -1);
    rootObject()->member(0x203b7)->addListener(this, -1);
    rootObject()->member(0x2066f)->addListener(this, -1);
    return mThread.start((IRunnable *)(CThreadOwner *)this);
}

void CInLVM::threadExit(int timeout)
{
    mThread.stop(-1);
}

void CInLVM::clearQueues()
{
    for (int i = 0; i < mQueue.count(); i++) {
        CIOSObject *o = mQueue.objAt(i);
        if (o != 0)
            delete o;
    }
    mQueue.clear();
    for (int i = 0; i < mPending.count(); i++) {
        CIOSObject *o = mPending.objAt(i);
        if (o != 0)
            delete o;
    }
    mPending.clear();
    memset(mLine, 0, sizeof(mLine));
    mState = 0;
    mIdle = 1;
}

CInLVM::~CInLVM()
{
    if (mFile != 0)
        fclose(mFile);
    mFile = 0;
    mFd = -1;
    int r = sem_destroy(&mSem);
    if (r != 0)
        debugErr("CInLVM::sem_destroy() error (%s)\n", strerror(r));
}


template <> int TList<CIOSObject *>::removeObj(CIOSObject *obj);
template <> int TList<CIOSObject *>::findKey(int key);
template <> CIOSObject *TList<CIOSObject *>::objOfKey(int key);
template <> void TList<CIOSObject *>::removeAt(int i);
template class TList<CIOSObject *>;
