/* asmtree-syms: _ZTV10CNdrSystem=0x0808bbc8 _ZN10CNdrSystemC1Ev=0x08049e08 _ZN10CNdrSystemD1Ev=0x08049e40 _ZN10CNdrSystemD0Ev=0x08049e60 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c */
/* asmtree-syms: _ZTV8CCmdLine=0x0808c150 _ZN8CCmdLineD1Ev=0x0804afa4 _ZN8CCmdLineD0Ev=0x0804afbc */
/* asmtree-syms: _ZTV8CStartup=0x0808cce8 _ZN8CStartupC1EiPKcS1_i=0x0804b92c _ZN8CStartupD1Ev=0x0804b8e4 _ZN8CStartupD0Ev=0x0804b8ac _ZN10CIOSObjectC2EiPKcS1_S1_=0x0804537c _ZN10CIOSObjectD2Ev=0x080450d0 */
/* asmtree-syms: _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x0804643c _ZN5TListIP10CIOSObjectED1Ev=0x08046194 _ZN5TListIP10CIOSObjectE3addEiS1_=0x08046334 _ZN5TListIP10CIOSObjectE6removeEiS1_=0x08045a28 */
#include <stdlib.h>
#include "CContainer.h"
#include "CThread.h"
#include "CTrace.h"

extern template class TList<CIOSObject *>;

class CNdrSystem : public CContainer {
public:
    CNdrSystem();
    virtual ~CNdrSystem();

    static CNdrSystem *instance() __asm__("FUN_08049ea8");
    void setValue(CIOSObject *o, int id, const CValue &v) __asm__("FUN_08049ef8");
    void start() __asm__("FUN_0804af5c");
    void stop() __asm__("FUN_0804af84");
};

class CCmdLine {
public:
    CCmdLine() : m4(0) {}
    virtual ~CCmdLine();

    static CCmdLine *instance() __asm__("FUN_0804aff4");

    int m4;
};

class CStartup : public CIOSObject {
public:
    CStartup(int id, const char *name, const char *b, int period);
    virtual ~CStartup();
    virtual void onTimer(int *t) __asm__("FUN_0804b82c");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_0804b538");
    virtual const char *className() __asm__("FUN_0804b510");
    virtual int run() __asm__("FUN_0804b750");
    virtual int add(int key, CIOSObject *o) __asm__("FUN_0804b914");
    virtual int remove(int key, CIOSObject *o) __asm__("FUN_0804b560");

    int stage1() __asm__("FUN_0804b5cc");
    int stage2() __asm__("FUN_0804b640");
    int stage3() __asm__("FUN_0804b578");

    TList<CIOSObject *> mList;
    int mTimer;
    int mPeriod;
};

class CTimerService {
public:
    static CTimerService *instance() __asm__("FUN_08048b28");
    int start(int *handle, int ms, CIOSObject *owner) __asm__("FUN_08043be0");
};

class CRootControl : public CContainer {
public:
    CRootControl();
    virtual int start();
    virtual void shutdown();
};

class CSubsystem : public CContainer, public CThreadOwner {
public:
    CSubsystem();
    virtual int threadInit();
    virtual int threadRun();
    virtual void threadExit(int timeout);
    virtual CThread *thread();
};

class CDebugService {
public:
    static CSubsystem *instance() __asm__("FUN_080893c4");
};

inline void *operator new(unsigned, void *p) { return p; }

extern char ndrSystemGuard __asm__("d_0809aef8");
extern CNdrSystem ndrSystem __asm__("d_0809af00");
extern char cmdLineGuard __asm__("d_0809af8c");
extern CCmdLine cmdLine __asm__("d_0809af94");
extern CClassInfo startupClass __asm__("d_0809af9c");
extern CClassInfo iosObjectClass __asm__("d_0809abf8");
extern CClassInfo storageQueueClass __asm__("d_0809afa4");
extern CIOSErrorObject errorObject __asm__("d_0809ac10");
static void ndrSystemDestroy() __asm__("FUN_08049e8c");

static void cmdLineDestroy() __asm__("FUN_0804afd8");
CContainer *rootObject() __asm__("FUN_08048abc");
void startup() __asm__("FUN_0804ba28");

CNdrSystem::CNdrSystem()
    : CContainer(0x7c000000, "NDR system entry", "")
{
}

CNdrSystem::~CNdrSystem()
{
}

static void ndrSystemDestroy()
{
    ndrSystem.~CNdrSystem();
}

CNdrSystem *CNdrSystem::instance()
{
    if (!ndrSystemGuard) {
        new (&ndrSystem) CNdrSystem;
        ndrSystemGuard = 1;
        atexit(ndrSystemDestroy);
    }
    return &ndrSystem;
}

void CNdrSystem::setValue(CIOSObject *o, int id, const CValue &v)
{
    if (o->update(v, id) != 0) {
        o->notifyListeners();
        debugInfo("iosWrite: setValue() on %08x\n", id);
    } else
        debugInfo("iosWrite: setValue() on %08x failed (the new value might be the old value ?)\n", id);
}

void CNdrSystem::start()
{
    CDebugService::instance()->threadInit();
    startup();
}

void CNdrSystem::stop()
{
    ((CRootControl *)rootObject())->shutdown();
}

CCmdLine::~CCmdLine()
{
}

static void cmdLineDestroy()
{
    cmdLine.~CCmdLine();
}

CCmdLine *CCmdLine::instance()
{
    if (!cmdLineGuard) {
        new (&cmdLine) CCmdLine;
        cmdLineGuard = 1;
        atexit(cmdLineDestroy);
    }
    return &cmdLine;
}

const char *CStartup::className()
{
    const char *n = startupClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CIOSObject *CStartup::cast(const CClassInfo *info)
{
    if (info == &startupClass)
        return this;
    return info == &iosObjectClass ? this : 0;
}

int CStartup::remove(int key, CIOSObject *o)
{
    return mList.remove(key, o);
}

int CStartup::stage3()
{
    unsigned t0 = getTimeMs();
    unsigned t1 = getTimeMs();
    CTrace::instance();
    CTrace::point(1400, 14);
    CTrace::log(5, "stage3 [ms] %d\n", t1 - t0);
    return 1;
}

int CStartup::stage1()
{
    unsigned t0 = getTimeMs();
    CTrace::instance();
    CTrace::point(1400, 14);
    CTrace::log(5, "stage1 entered [ms] %d\n", t0);
    unsigned t1 = getTimeMs();
    CTrace::point(1400, 14);
    CTrace::log(5, "stage1 [ms] %d\n", t1 - t0);
    return 1;
}

int CStartup::run()
{
    int ok = 1;
    int s = mValue.intValue();
    switch (s) {
    case 0:
        s = 1;
        mValue.assignInt(1);
        mTimer = CTimerService::instance()->start(&mTimer, mPeriod, this);
        if (stage1() == 0)
            break;
    case 1:
        mValue.assignInt(++s);
        if (stage2() == 0)
            break;
    case 2:
        mValue.assignInt(s + 1);
        if (stage3() == 0)
            break;
    default:
        ok = 0;
    }
    return ok;
}

void CStartup::onTimer(int *t)
{
    if (*t != mTimer) {
        debugErr("CStartup: wrong timer handle\n");
        return;
    }
    CIOSObject *o = rootObject()->member(0x7c000106);
    if (o->cast(&storageQueueClass) == 0)
        return;
    ((CSubsystem *)o)->threadInit();
    debugErr("Storage thread started\n");
}

CStartup::~CStartup()
{
}

int CStartup::add(int key, CIOSObject *o)
{
    return mList.add(key, o);
}

CStartup::CStartup(int id, const char *name, const char *b, int period)
    : CIOSObject(id, name, b, ""), mList((CIOSObject *)&errorObject, 20, 20), mTimer(-1), mPeriod(period)
{
}
