/* asmtree-syms: _ZTV13CStorageQueue=0x0808de28 _ZN13CStorageQueueC1EiPKcS1_ii=0x08056828 _ZN13CStorageQueueD1Ev=0x08056720 _ZN13CStorageQueueD0Ev=0x08056684 _ZTV8CStorage=0x0808df64 _ZN8CStorageD1Ev=0x08056a14 _ZN8CStorageD0Ev=0x08056a34 */
/* asmtree-syms: _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c _ZN10CSemaphoreC1Ev=0x08081b94 _ZN10CSemaphoreD1Ev=0x08081bf0 _ZN6CMutexC1EPKc=0x08081f10 _ZN6CMutexD1Ev=0x08081ffc */
/* asmtree-syms: _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x0804643c _ZN5TListIP10CIOSObjectED1Ev=0x08046194 _ZN5TListIP10CIOSObjectE3addEiS1_=0x08046334 _ZN5TListIP10CIOSObjectE5countEv=0x08045b0c _ZN5TListIP10CIOSObjectE5objAtEi=0x08045b1c _ZN5TListIP10CIOSObjectE9removeObjES1_=0x080465fc */
#include "CContainer.h"
#include "CThread.h"
#include "CSemaphore.h"
#include "CTrace.h"

extern template class TList<CIOSObject *>;

class CStorageQueue : public CContainer, public CThreadOwner {
public:
    CStorageQueue(int id, const char *name, const char *b, int prio, int policy);
    virtual ~CStorageQueue();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_080564c4");
    virtual const char *className() __asm__("FUN_08056474");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_080567a4");
    virtual int threadInit() __asm__("FUN_0805650c");
    virtual int threadRun() __asm__("FUN_0805653c");
    virtual void threadExit(int timeout) __asm__("FUN_08056618");
    virtual CThread *thread() __asm__("FUN_080564ac");

    CThread mThread;
    TList<CIOSObject *> mQueue;
    CSemaphore mSem;
    int mStopped;
    CMutex mMutex;
};

class CStorage : public CContainer {
public:
    CStorage(int id, const char *name, const char *b, const char *dir);
    virtual ~CStorage();
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08056a60");
    virtual int load(CIOSObject *obj) __asm__("FUN_08056f64");
    virtual int store(CIOSObject *obj) __asm__("FUN_08056fe4");
    virtual int loadAll() __asm__("FUN_0805703c");
    virtual int loadPersistentValues() __asm__("FUN_08056cf4");

    const char *pathName(int id) __asm__("FUN_08056e50");

    const char *mParts[10];
    char mDir[1024];
    int mDirMade;
    int mDisabled;
};

int storeValue(const char *name, CValue &v) __asm__("FUN_08056abc");
int loadValue(const char *name, CValue &v) __asm__("FUN_08056bb0");

extern CClassInfo storageQueueClass __asm__("d_0809afa4");
extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
extern CIOSErrorObject errorObject __asm__("d_0809ac10");

const char *CStorageQueue::className()
{
    const char *n = storageQueueClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CThread *CStorageQueue::thread()
{
    return &mThread;
}

CIOSObject *CStorageQueue::cast(const CClassInfo *info)
{
    if (info == &storageQueueClass)
        return this;
    if (__builtin_expect(info == &threadOwnerClass, 1))
        return (CIOSObject *)(CThreadOwner *)this;
    return CContainer::cast(info);
}

int CStorageQueue::threadRun()
{
    if (mSem.wait(id()) != 0)
        return 1;
    while (mQueue.count() > 0) {
        mMutex.lock(-1);
        CIOSObject *o = mQueue.objAt(0);
        mQueue.removeObj(o);
        mMutex.unlock();
        lock(id());
        changed();
        notifyListeners(o, -1);
        unlock();
    }
    return 1;
}

void CStorageQueue::threadExit(int timeout)
{
    if (mStopped != 0)
        return;
    mSem.post();
    mStopped = 1;
    mThread.stop(timeout);
}

CStorageQueue::~CStorageQueue()
{
}

void CStorageQueue::notify(CIOSObject *src, int arg)
{
    mMutex.lock(-1);
    mQueue.add(src->id(), src);
    mMutex.unlock();
    debugInfo("CStorageQueue::onNotify() id=%x\n", src->id());
    mSem.post();
}

CStorageQueue::CStorageQueue(int id, const char *name, const char *b, int prio, int policy)
    : CContainer(id, name, b), mThread(prio, policy), mQueue(&errorObject, 10, 5), mStopped(0),
      mMutex(name)
{
}

CStorage::~CStorage()
{
}

void CStorage::notify(CIOSObject *src, int arg)
{
    unlock();
    store(src);
    changed();
    lock(id());
    notifyListeners(src, -1);
}

int CStorage::load(CIOSObject *obj)
{
    int r = 0;
    const char *name = pathName(obj->id());
    if (name != 0) {
        CValue &v = value(-1);
        r = loadValue(name, v);
        if (r == 1)
            r = obj->set(v);
    }
    return r;
}

int CStorage::store(CIOSObject *obj)
{
    int r = 0;
    const char *name = pathName(obj->id());
    if (name != 0)
        r = storeValue(name, obj->get());
    return r;
}

int CStorage::loadAll()
{
    if (mDisabled != 0)
        return 0;
    return loadPersistentValues();
}
