/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x080495d8 _ZN5TListIP10CIOSObjectED0Ev=0x080496e8 _ZN5TListIP10CIOSObjectE3addEiS1_=0x080497d0 _ZN5TListIP10CIOSObjectE9removeObjES1_=0x08049b2c _ZN5TListIP10CIOSObjectE6removeEiS1_=0x08049b8a _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x08049bbc _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x08049c0a _ZN5TListIP10CIOSObjectE7findKeyEi=0x08049c46 _ZN5TListIP10CIOSObjectE7findObjES1_=0x08049c7c _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x08049cb6 _ZN5TListIP10CIOSObjectE5objAtEi=0x080493ea _ZN5TListIP10CIOSObjectE5keyAtEi=0x08049cf6 _ZN5TListIP10CIOSObjectE5countEv=0x080493da _ZN5TListIP10CIOSObjectE5clearEv=0x08049598 _ZN5TListIP10CIOSObjectE4findEiS1_=0x08049714 _ZN5TListIP10CIOSObjectE8removeAtEi=0x08049d24 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x08049da0 _ZN5TListIP10CIOSObjectE4initERKiS4_=0x080499c4 _ZN5TListIP10CIOSObjectE4growERKi=0x08049758 _ZN5TListIP10CIOSObjectE9freeIndexEv=0x08049580 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x080499e4 _ZTV5TListIP10CIOSObjectE=0x0808ba10 */
/* asmtree-syms: _ZTV8CIOSRoot=0x0808b6c8 _ZN8CIOSRootC1Ev=0x08048a30 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerC1EiPKcS1_=0x08046460 _ZN18CThreadSupervisionC1EiPKcS1_ii=0x08049a08 _ZN8CIOSRootD1Ev=0x08048d8c _ZN8CIOSRootD0Ev=0x08048d34 _ZN18CThreadSupervisionD1Ev=0x08049684 _ZN10CContainerD1Ev=0x080461ec _ZN10CContainerD2Ev=0x0804621c */
#include "CContainer.h"
#include "TList.h"

class CThreadSupervision {
public:
    CThreadSupervision(int id, const char *name, const char *b, int n, int m);
    ~CThreadSupervision();
    char mData[0xf8];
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

    CContainer mObjects;
    CThreadSupervision mThreads;
    int mCount;
};

extern CClassInfo iosRootClass __asm__("d_0809aca8");
extern char iosRootGuard __asm__("d_0809acac");
extern CIOSRoot iosRoot __asm__("d_0809acb4");
static void iosRootDestroy() __asm__("FUN_08048ddc");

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
    mCount = 0;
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

template <> int TList<CIOSObject *>::removeObj(CIOSObject *obj);
template <> int TList<CIOSObject *>::findKey(int key);
template <> CIOSObject *TList<CIOSObject *>::objOfKey(int key);
template <> void TList<CIOSObject *>::removeAt(int i);
template class TList<CIOSObject *>;

CIOSRoot::~CIOSRoot()
{
    shutdown();
}

static void iosRootDestroy()
{
    iosRoot.~CIOSRoot();
}
