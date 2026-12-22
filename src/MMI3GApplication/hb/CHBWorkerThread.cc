/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBWorkerThreadC2Ev=0x08c781e8 _ZN15CHBWorkerThreadD0Ev=0x08c78338 _ZN15CHBWorkerThreadD1Ev=0x08c782dc _ZN15CHBWorkerThreadD2Ev=0x08c78280 _ZN11CHBRunnableC2Ev=0x08082edc _ZN13CHBWorkerBaseC2Ev=0x08c78120 _ZN13CHBWorkerBaseD2Ev=0x08c7817c _ZTV15CHBWorkerThread=0x09806354 _ZTV13CHBWorkerBase=0x09806338 _ZN14CHBThreadLocalI15CHBWorkerThreadE3setERKPS0_=0x08063b48 _ZdlPv=0x0807e414 memcpy=0x08049910 */
#include "CHBWorkerThread.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbWorkerStarted(int on) __asm__("FUN_08081ba0");
extern const char sourceFileWorkerThread[] __asm__("s_0980638c");

class CHBThread {
public:
    static CHBThread *current() __asm__("FUN_08083fec");

    char m_0[16];
    unsigned short m_id;
    unsigned short m_process;
};

class CHBThreadRegistry {
public:
    int attach() __asm__("FUN_08075e10");
};

void registerThread(const unsigned &id) __asm__("FUN_08075598");
extern CHBThreadRegistry threadRegistry __asm__("d_09a6b4b0");
extern CHBThreadLocal<CHBWorkerThread> currentWorker __asm__("d_09d0ad5c");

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
