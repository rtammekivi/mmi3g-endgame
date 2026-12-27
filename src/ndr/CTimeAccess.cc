/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV11CTimeAccess=0x0808ae70 _ZN11CTimeAccessC1EiPKcS1_ii=0x08043894 _ZN11CTimeAccessD1Ev=0x08043614 _ZN11CTimeAccessD0Ev=0x08043678 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c */
/* asmtree-syms: _ZN10CTimerListC1ERKiS1_i=0x08043a08 _ZN6CMutexC1Ei=0x08081f74 _ZN6CMutexD1Ev=0x08081ffc */
#include <stdlib.h>
#include <string.h>
#include "CContainer.h"
#include "CThread.h"
#include "CTrace.h"

struct CTimerEntry {
    CTimerEntry() {}
    CTimerEntry(int *h, int d, CIOSObject *o) : handle(h), delta(d), owner(o) {}

    int *handle;
    int delta;
    CIOSObject *owner;
};

class CTimerList {
public:
    CTimerList(const int &initial, const int &grow, int timeout);

    int grow(const int &by) __asm__("FUN_08043958");
    void init(const int &initial, const int &grow) __asm__("FUN_080439e8");
    void insertAt(int i, int ms, int *handle, CIOSObject *owner) __asm__("FUN_08043a6c");
    int add(int *handle, int ms, CIOSObject *owner) __asm__("FUN_08043b00");
    int removeAt(int i, int keep) __asm__("FUN_08043bfc");
    int remove(int handle) __asm__("FUN_08043c94");
    bool release(int *handle) __asm__("FUN_08043d30");
    int tick(int ms) __asm__("FUN_08043d70");

    CTimerEntry mInvalid;
    int mCount;
    int mCapacity;
    int mGrowBy;
    CTimerEntry *mData;
    CMutex mMutex;
    int mTimeout;
};

class CTimeAccess : public CContainer, public CThreadOwner {
public:
    CTimeAccess(int id, const char *name, const char *b, int prio, int policy);
    virtual ~CTimeAccess();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_080436d4");
    virtual const char *className() __asm__("FUN_080435b4");
    virtual int threadInit() __asm__("FUN_0804390c");
    virtual int threadRun() __asm__("FUN_08043e14");
    virtual void threadExit(int timeout) __asm__("FUN_0804393c");
    virtual CThread *thread() __asm__("FUN_080435ec");

    int start(int *handle, int ms, CIOSObject *owner) __asm__("FUN_08043be0");
    void stop(int *handle) __asm__("FUN_08043d14");

    CThread mThread;
    int mPoll;
};

extern CClassInfo timeAccessClass __asm__("d_0809abac");
extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
extern CClassInfo containerClass __asm__("d_0809ac90");
extern CClassInfo iosObjectClass __asm__("d_0809abf8");
extern CIOSErrorObject errorObject __asm__("d_0809ac10");
extern int invalidTimer __asm__("d_080994ac");
extern CTimerList timerList __asm__("d_0809abb0");
extern int nextTimerId __asm__("d_0809aba8");
unsigned getTime(unsigned div) __asm__("FUN_0804370c");
void sleepMs(unsigned ms) __asm__("FUN_080822f8");

CIOSObject *CContainer::cast(const CClassInfo *info)
{
    if (info == &containerClass)
        return this;
    return info == &iosObjectClass ? this : 0;
}

const char *CTimeAccess::className()
{
    const char *n = timeAccessClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CThread *CTimeAccess::thread()
{
    return &mThread;
}

CTimeAccess::~CTimeAccess()
{
}

CIOSObject *CTimeAccess::cast(const CClassInfo *info)
{
    if (info == &timeAccessClass)
        return this;
    if (__builtin_expect(info == &threadOwnerClass, 1))
        return (CIOSObject *)(CThreadOwner *)this;
    return CContainer::cast(info);
}

CTimeAccess::CTimeAccess(int id, const char *name, const char *b, int prio, int policy)
    : CContainer(id, name, b), mThread(prio, policy)
{
    mPoll = 100;
    getTime(1);
}

int CTimeAccess::threadInit()
{
    return mThread.start((IRunnable *)(CThreadOwner *)this);
}

void CTimeAccess::threadExit(int timeout)
{
    mThread.stop(timeout);
}

int CTimerList::grow(const int &by)
{
    int n = mCapacity + by;
    mData = (CTimerEntry *)realloc(mData, n * sizeof(CTimerEntry));
    if (mData == 0) {
        debugCrit("Ndr::CIOSObjectList::grow - realloc returned NULL\n");
        return -1;
    }
    for (int i = mCapacity; i < n; i++)
        memcpy(&mData[i], &mInvalid, sizeof(CTimerEntry));
    int old = mCapacity;
    mCapacity = n;
    return old;
}

void CTimerList::init(const int &initial, const int &grow)
{
    mGrowBy = grow;
    mCapacity = 0;
    mCount = 0;
    mData = 0;
    this->grow(initial);
}

CTimerList::CTimerList(const int &initial, const int &grow, int timeout)
    : mInvalid(&invalidTimer, -1, &errorObject), mMutex(2)
{
    mTimeout = timeout;
    init(int(initial), int(grow));
}

void CTimerList::insertAt(int i, int ms, int *handle, CIOSObject *owner)
{
    for (int j = mCount - 1; j > i; j--)
        memcpy(&mData[j], &mData[j - 1], sizeof(CTimerEntry));
    CTimerEntry e;
    e.handle = handle;
    e.delta = ms;
    e.owner = owner;
    memcpy(&mData[i], &e, sizeof(CTimerEntry));
    if (i + 1 < mCount)
        mData[i + 1].delta -= mData[i].delta;
}

int CTimerList::add(int *handle, int ms, CIOSObject *owner)
{
    mMutex.lock(mTimeout);
    int left = ms;
    int id = nextTimerId;
    nextTimerId = id + 1;
    *handle = id;
    mCount++;
    if (mCount > mCapacity)
        grow(mGrowBy);
    int i;
    for (i = 0; i < mCount; i++) {
        if (mData[i].delta >= left || *mData[i].handle == -1) {
            insertAt(i, left, handle, owner);
            break;
        }
        left -= mData[i].delta;
    }
    mMutex.unlock();
    return *mData[i].handle;
}

int CTimeAccess::start(int *handle, int ms, CIOSObject *owner)
{
    return timerList.add(handle, ms, owner);
}

int CTimerList::removeAt(int i, int keep)
{
    int unique = 1;
    int *h = mData[i].handle;
    mCount--;
    for (; i < mCount; i++) {
        memcpy(&mData[i], &mData[i + 1], sizeof(CTimerEntry));
        unique &= -(*h != *mData[i].handle);
    }
    memcpy(&mData[i], &mInvalid, sizeof(CTimerEntry));
    if (unique)
        if (keep == 0)
            *h = -1;
    return 1;
}

int CTimerList::remove(int handle)
{
    int r = 0;
    mMutex.lock(mTimeout);
    for (int i = 0; i < mCount; i++) {
        if (*mData[i].handle == handle) {
            r = removeAt(i, 0);
            break;
        }
    }
    mMutex.unlock();
    return r;
}

void CTimeAccess::stop(int *handle)
{
    timerList.remove(*handle);
}

bool CTimerList::release(int *handle)
{
    int i = 0;
    bool ret = false;
    int unique = 1;
    for (i = 0; i < mCount; i++) {
        if (*handle == *mData[i].handle)
            unique = 0;
    }
    if (unique) {
        *handle = -1;
        ret = true;
    }
    return ret;
}

int CTimerList::tick(int ms)
{
    int i = 0;
    mMutex.lock(mTimeout);
    mData[0].delta -= ms;
    while (mData[i].delta < ms && *mData[i].handle != -1) {
        int *h = mData[i].handle;
        CIOSObject *o = mData[i].owner;
        removeAt(0, 1);
        int id;
        o->onTimer((id = *h, &id));
        release(h);
    }
    mMutex.unlock();
    return 0;
}

int CTimeAccess::threadRun()
{
    lock(id());
    timerList.tick(mPoll);
    unlock();
    sleepMs(mPoll);
    return 1;
}

void timerListInit(CTimerList *list, const int &initial, const int &grow, int timeout) __asm__("FUN_08043a08");
void staticInit(int init, int prio) __asm__("FUN_08043e70");
void globalInit() __asm__("FUN_08043f20");
void globalExit() __asm__("FUN_08043f3c");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        timerListInit(&timerList, 50, 25, -1);
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&timeAccessClass, "CTimeAccess");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&timeAccessClass);
    if (int c = (prio == 0xffff) & (init == 0))
        timerList.~CTimerList();
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
