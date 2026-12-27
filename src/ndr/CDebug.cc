/* asmtree-syms: _ZTV6CDebug=0x08097c70 _ZN6CDebugC1EiPKcS1_ii=0x08089364 _ZN6CDebugD1Ev=0x0808943c _ZN6CDebugD0Ev=0x080894bc _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c _ZZN6CDebug8instanceEvE5debug=0x080a4040 _ZGVZN6CDebug8instanceEvE5debug=0x080a4038 __tcf_0=0x08089490 */
#include "CContainer.h"
#include "CThread.h"

class CDebug : public CContainer, public CThreadOwner {
public:
    CDebug(int id, const char *name, const char *b, int prio, int policy);
    virtual ~CDebug();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08089518");
    virtual const char *className() __asm__("FUN_0808933c");
    virtual int threadInit() __asm__("FUN_080895e8");
    virtual int threadRun() __asm__("FUN_08089560");
    virtual void threadExit(int timeout) __asm__("FUN_08089618");
    virtual CThread *thread() __asm__("FUN_08089324");

    static CDebug *instance() __asm__("FUN_080893c4");

    CThread mThread;
    int mStop;
};

extern CClassInfo debugClass __asm__("d_080a4034");
extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
extern int multicoreReady __asm__("d_0809a914");
void multicoreInit(const char *name) __asm__("FUN_0806eb68");
int multicoreFlush(int module, int ms) __asm__("FUN_08089eb4");
void sleepMs(unsigned ms) __asm__("FUN_080822f8");

const char *CDebug::className()
{
    const char *n = debugClass.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CDebug::CDebug(int id, const char *name, const char *b, int prio, int policy)
    : CContainer(id, name, b), mThread(prio, policy)
{
    mStop = 0;
}

CDebug *CDebug::instance()
{
    static CDebug debug(0, "CDebug", "Multicore output", 10, 2);
    return &debug;
}

CDebug::~CDebug()
{
}

CIOSObject *CDebug::cast(const CClassInfo *info)
{
    if (info == &debugClass)
        return this;
    if (__builtin_expect(info == &threadOwnerClass, 1))
        return (CIOSObject *)(CThreadOwner *)this;
    return CContainer::cast(info);
}

int CDebug::threadInit()
{
    return mThread.start((IRunnable *)(CThreadOwner *)this);
}

int CDebug::threadRun()
{
    if (multicoreReady == 0) {
        multicoreInit("debug");
        multicoreReady = 1;
    }
    if (mStop != 0)
        return 0;
    if (multicoreFlush(114, 500) == 0)
        sleepMs(1000);
    return 1;
}

void CDebug::threadExit(int timeout)
{
    mThread.stop(-1);
}

CThread *CDebug::thread()
{
    return &mThread;
}

void staticInit(int init, int prio) __asm__("FUN_08089634");
void globalInit() __asm__("FUN_0808969c");
void globalExit() __asm__("FUN_080896b8");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&debugClass, "CDebug");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&debugClass);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
