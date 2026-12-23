/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15CHBWorkerThreadC2Ev=0x08072f70 _ZN15CHBWorkerThreadD0Ev=0x080730c0 _ZN15CHBWorkerThreadD1Ev=0x08073064 _ZN15CHBWorkerThreadD2Ev=0x08073008 _ZN11CHBRunnableC2Ev=0x080596e0 _ZN13CHBWorkerBaseC2Ev=0x08072ea8 _ZN13CHBWorkerBaseD2Ev=0x08072f04 _ZTV15CHBWorkerThread=0x0807ddb0 _ZTV13CHBWorkerBase=0x0807dd94 _ZN14CHBThreadLocalI15CHBWorkerThreadE3setERKPS0_=0x0804adf8 */
#include "CHBWorkerThread.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
void hbWorkerStarted(int on) __asm__("FUN_080583d8");
extern const char sourceFileWorkerThread[] __asm__("s_0807dde8");

class CHBThread {
public:
    static CHBThread *current() __asm__("FUN_0805a6a4");

    char m_0[16];
    unsigned short m_id;
    unsigned short m_process;
};

class CHBThreadRegistry {
public:
    int attach() __asm__("FUN_0804e43c");
};

void registerThread(const unsigned &id) __asm__("FUN_0804dbc4");
extern CHBThreadRegistry threadRegistry __asm__("d_08080604");
extern CHBThreadLocal<CHBWorkerThread> currentWorker __asm__("d_08080d30");

inline unsigned combine(const unsigned short &low, const unsigned short &high)
{
    return low | high << 16;
}

CHBWorkerBase::CHBWorkerBase()
{
    threadRegistry.attach();
    CHBThread *thread = CHBThread::current();
    registerThread(combine(thread->m_id, thread->m_process));
}

CHBWorkerThread::CHBWorkerThread() : m_running(1)
{
    if (currentWorker.get() != 0)
        hbAssertFailed(39, sourceFileWorkerThread);
    else
        currentWorker.set(this);
    m_event.create(0, 1, 0);
    hbWorkerStarted(1);
}

CHBWorkerThread::~CHBWorkerThread()
{
    m_event.destroy();
    if (currentWorker.get() == this)
        currentWorker.set(0);
}
