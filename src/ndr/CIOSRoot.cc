/* asmtree-syms: _ZTV8CIOSRoot=0x0808b6c8 _ZN8CIOSRootC1Ev=0x08048a30 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerC1EiPKcS1_=0x08046460 _ZN18CThreadSupervisionC1EiPKcS1_ii=0x08049a08 _ZN8CIOSRootD1Ev=0x08048d8c _ZN8CIOSRootD0Ev=0x08048d34 _ZN18CThreadSupervisionD1Ev=0x08049684 _ZN10CContainerD1Ev=0x080461ec _ZN10CContainerD2Ev=0x0804621c _ZN6CValueC1Ei=0x080484b4 _ZN6CValueD1Ev=0x08046a20 */
#include <string.h>
#include "CContainer.h"
#include "CThreadSupervision.h"
#include "TList.h"

class CTimeAccess : public CContainer, public CThreadOwner {
public:
    CTimeAccess();
    virtual int threadInit();
    virtual int threadRun();
    virtual void threadExit(int timeout);
    virtual CThread *thread();
};

class CIOSRoot : public CContainer {
public:
    CIOSRoot();
    virtual ~CIOSRoot();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08048a08");
    virtual const char *className() __asm__("FUN_080489e0");
    static CIOSRoot *instance() __asm__("FUN_08048abc");
    static CContainer *objects() __asm__("FUN_08048b0c");
    void shutdown() __asm__("FUN_08048bec");
    int start() __asm__("FUN_08048b50");
    static CIOSObject *timeAccess() __asm__("FUN_08048b28");

    CContainer mObjects;
    CThreadSupervision mThreads;
    int mStarted;
};

extern CClassInfo iosRootClass __asm__("d_0809aca8");
extern char iosRootGuard __asm__("d_0809acac");
extern CIOSRoot iosRoot __asm__("d_0809acb4");
static void iosRootDestroy() __asm__("FUN_08048ddc");
extern CClassInfo errorObjectClass __asm__("d_0809ac8c");
extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
TList<CIOSObject *> *containerMembers(CContainer *c) __asm__("FUN_08045fbc");

struct SortEntry {
    int key;
    CIOSObject *obj;
    SortEntry &operator=(const SortEntry &o) __asm__("FUN_08048df8");
};

struct SortEntry2 {
    int key;
    int arg;
    CIOSObject *obj;
    SortEntry2 &operator=(const SortEntry2 &o) __asm__("FUN_08048ed4");
};

int sortList(TList<CIOSObject *> *l) __asm__("FUN_08048e1c");
int sortList(TList2 *l) __asm__("FUN_08048ef8");

inline void *operator new(unsigned, void *p) { return p; }

const char *CIOSRoot::className()
{
    const char *n = iosRootClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CIOSObject *CIOSRoot::cast(const CClassInfo *info)
{
    if (__builtin_expect(info == &iosRootClass, 1))
        return this;
    return CContainer::cast(info);
}

CIOSRoot::CIOSRoot()
    : CContainer(0x70000000, "IO-Subsystem object list", ""),
      mObjects(0x70000001, "IO-Subsystem logical root", ""),
      mThreads(0x70000004, "Thread supervision", "", 10, 2)
{
    mStarted = 0;
}

CIOSRoot *CIOSRoot::instance()
{
    if (!iosRootGuard) {
        new (&iosRoot) CIOSRoot;
        iosRootGuard = 1;
        atexit(iosRootDestroy);
    }
    return &iosRoot;
}

CContainer *CIOSRoot::objects()
{
    return &instance()->mObjects;
}

CIOSObject *CIOSRoot::timeAccess()
{
    return instance()->member(0x70000003);
}

int CIOSRoot::start()
{
    if (mStarted == 0) {
        CTimeAccess *t = (CTimeAccess *)timeAccess();
        if (t->cast(&errorObjectClass) != 0)
            debugCrit("CTimeAccess not found\n");
        else
            t->threadInit();
        mThreads.threadInit();
        mStarted = 1;
    }
    return mStarted;
}

void CIOSRoot::shutdown()
{
    if (mStarted == 0)
        return;
    CTimeAccess *t = (CTimeAccess *)timeAccess();
    if (t->cast(&errorObjectClass) != 0)
        debugCrit("CTimeAccess not found\n");
    else
        t->threadExit(-1);
    for (int i = 0; i < containerMembers(this)->count(); i++) {
        CIOSObject *o = containerMembers(this)->objAt(i);
        CThreadOwner *th = (CThreadOwner *)o->cast(&threadOwnerClass);
        if (th != 0)
            th->threadExit(1000);
    }
    CIOSObject *x = member(0x70000003);
    if (x->id() == 0x70000003) {
        x->update(CValue(1), -1);
        mThreads.threadExit(-1);
        mStarted = 0;
    } else {
        mThreads.threadExit(-1);
        mStarted = 0;
    }
}

extern template class TList<CIOSObject *>;

CIOSRoot::~CIOSRoot()
{
    shutdown();
}

SortEntry &SortEntry::operator=(const SortEntry &o)
{
    if (this != &o)
        memcpy(this, &o, sizeof(*this));
    return *this;
}

int sortList(TList<CIOSObject *> *l)
{
    if (l->mData != 0) {
        for (int i = 1; i < l->mCount; i++) {
            SortEntry e;
            e.key = ((SortEntry *)l->mData)[i].key;
            e.obj = ((SortEntry *)l->mData)[i].obj;
            int j = i;
            while (j > 0 && ((SortEntry *)l->mData)[j - 1].key > e.key) {
                ((SortEntry *)l->mData)[j] = ((SortEntry *)l->mData)[j - 1];
                j--;
            }
            ((SortEntry *)l->mData)[j] = e;
        }
    }
    return 0;
}

SortEntry2 &SortEntry2::operator=(const SortEntry2 &o)
{
    if (this != &o)
        memcpy(this, &o, sizeof(*this));
    return *this;
}

int sortList(TList2 *l)
{
    if (l->mData != 0) {
        for (int i = 1; i < l->mCount; i++) {
            SortEntry2 *p = &((SortEntry2 *)l->mData)[i];
            SortEntry2 e;
            e.key = p->key;
            e.arg = p->arg;
            e.obj = p->obj;
            int j = i;
            while (j > 0 && ((SortEntry2 *)l->mData)[j - 1].key > e.key) {
                ((SortEntry2 *)l->mData)[j] = ((SortEntry2 *)l->mData)[j - 1];
                j--;
            }
            ((SortEntry2 *)l->mData)[j] = e;
        }
    }
    return 0;
}

static void iosRootDestroy()
{
    iosRoot.~CIOSRoot();
}

void staticInit(int init, int prio) __asm__("FUN_08049280");
void globalInit() __asm__("FUN_080492e8");
void globalExit() __asm__("FUN_08049304");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&iosRootClass, "CIOSRoot");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&iosRootClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
