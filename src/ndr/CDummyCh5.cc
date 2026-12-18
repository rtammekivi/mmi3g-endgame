/* asmtree-syms: _ZTV9CDummyCh5=0x0808fe94 _ZN9CDummyCh5C1EiPKcS1_ii=0x080606dc _ZN9CDummyCh5D1Ev=0x08060754 _ZN9CDummyCh5D0Ev=0x080607c8 _ZN10CContainerC2EiPKcS1_=0x080464bc _ZN10CContainerD2Ev=0x0804621c _ZN12CThreadOwnerC2Ev=0x080441c0 _ZN12CThreadOwnerD2Ev=0x080441d8 _ZN7CThreadC1Eii=0x08043f58 _ZN7CThreadD1Ev=0x0804419c _ZN6CValueC1Ev=0x08048910 _ZN6CValueD1Ev=0x08046a20 */
#include "CContainer.h"
#include "CThread.h"
#include "CTrace.h"

class CDummyCh5 : public CContainer, public CThreadOwner {
public:
    CDummyCh5(int id, const char *name, const char *b, int prio, int policy);
    virtual ~CDummyCh5();
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08060a20");
    virtual const char *className() __asm__("FUN_0806068c");
    virtual int threadInit() __asm__("FUN_08060844");
    virtual int threadRun() __asm__("FUN_080609a4");
    virtual void threadExit(int timeout) __asm__("FUN_08060a68");
    virtual CThread *thread() __asm__("FUN_080606c4");
    virtual void setPollMs(int ms) __asm__("FUN_08060a0c");

    int process() __asm__("FUN_08060864");
    void clearMembers() __asm__("FUN_08045fce");

    CThread mThread;
    int mPollMs;
    unsigned mTime;
    unsigned short mTicks;
    CValue mValue;
};

extern CClassInfo dummyCh5Class __asm__("d_0809b50c");
extern CClassInfo threadOwnerClass __asm__("d_0809abe8");
void sleepMs(int ms) __asm__("FUN_080822f8");

const char *CDummyCh5::className()
{
    const char *n = dummyCh5Class.mName;
    if (n == 0)
        n = "unknown";
    return n;
}

CThread *CDummyCh5::thread()
{
    return &mThread;
}

CDummyCh5::CDummyCh5(int id, const char *name, const char *b, int prio, int policy)
    : CContainer(id, name, b), mThread(prio, policy)
{
}

CDummyCh5::~CDummyCh5()
{
}

int CDummyCh5::threadInit()
{
    return mThread.start((IRunnable *)(CThreadOwner *)this);
}

int CDummyCh5::threadRun()
{
    mTime = getTimeMs();
    mTicks = (mTime + 5) / 10;
    process();
    clearMembers();
    sleepMs(mPollMs);
    return 1;
}

void CDummyCh5::setPollMs(int ms)
{
    mPollMs = ms;
}

CIOSObject *CDummyCh5::cast(const CClassInfo *info)
{
    if (info == &dummyCh5Class)
        return this;
    if (__builtin_expect(info == &threadOwnerClass, 1))
        return (CIOSObject *)(CThreadOwner *)this;
    return CContainer::cast(info);
}

void CDummyCh5::threadExit(int timeout)
{
    mThread.stop(-1);
}

void staticInit(int init, int prio) __asm__("FUN_08060a84");
void globalInit() __asm__("FUN_08060aec");
void globalExit() __asm__("FUN_08060b08");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        classInfoInit(&dummyCh5Class, "CDummyCh5");
    if (int c = (prio == 0xffff) & (init == 0))
        classInfoExit(&dummyCh5Class);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
