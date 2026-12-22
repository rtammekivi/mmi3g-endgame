/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CNavCoreWorkerThreadC2Ev=0x08e88824 _ZN20CNavCoreWorkerThreadD0Ev=0x08e888fc _ZN20CNavCoreWorkerThreadD1Ev=0x08e889a0 _ZN20CNavCoreWorkerThreadD2Ev=0x08e88a38 _ZTV20CNavCoreWorkerThread=0x09875f08 _ZN13CHBWorkerBaseC2Ev=0x08c78120 _ZN13CHBWorkerBaseD2Ev=0x08c7817c _ZN14CHBThreadLocalI20CNavCoreWorkerThreadE3setERKPS0_=0x08063b48 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBMutexC1Ev=0x08081b74 _ZN8CHBMutexD1Ev=0x08081b8c _ZdlPv=0x0807e414 memcpy=0x08049910 */
#pragma interface
#include "CHBWorkerThread.h"
#include "CHBTrace.h"

struct CHBThreadInfo {
    char m_0[28];
    char m_name[68];
};

class CHBMutex {
public:
    CHBMutex();
    ~CHBMutex();
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");

private:
    int m_0[2];
};

class CNavCoreWorkerThread : public CHBWorkerBase {
public:
    CNavCoreWorkerThread();
    virtual ~CNavCoreWorkerThread();
    virtual int execute() __asm__("FUN_08e885a4");
    virtual void stop() __asm__("FUN_08e8858c");
    virtual int resume() __asm__("FUN_08e885f4");
    virtual int work() = 0;
    virtual int wait(int timeout) __asm__("FUN_08e88610");
    static CNavCoreWorkerThread *getCurrent() __asm__("FUN_08e884b0");

protected:
    int m_enterCount;
    int m_leaveCount;
    CHBSemaphore m_event;
    int m_running;
};

struct SNavCoreTask {
    char m_0[17];
    char m_name[1];
};

class CNCMv2WrapThr : public CNavCoreWorkerThread {
public:
    virtual int work() __asm__("FUN_08e8866c");

private:
    void (*m_function)(void *argument);
    void *m_argument;
    const SNavCoreTask *m_task;
};

class CNavCoreThreadList {
public:
    void append(CNavCoreWorkerThread *const &thread) __asm__("FUN_0805f580");
    void remove(CNavCoreWorkerThread *const &thread) __asm__("FUN_0807bf28");
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbThreadId() __asm__("FUN_08083014");
CHBThreadInfo hbThreadInfo(int threadId) __asm__("FUN_0806b27c");
void hbTerminateThread() __asm__("FUN_08083d90");
int getMilliseconds() __asm__("FUN_08e883a4");
int isNavCoreStopped() __asm__("FUN_08e88424");
void setNavCoreIsStopped(int isStopped) __asm__("FUN_08e883d4");

extern const CHBTraceInfo g_traceStopped __asm__("d_09d131ec");
extern const CHBTraceInfo g_traceCurrent __asm__("d_09d131c0");
extern const CHBTraceInfo g_traceWork __asm__("d_09d131b4");
extern CNavCoreThreadList g_threads __asm__("d_09d131cc");
extern CHBThreadLocal<CNavCoreWorkerThread> g_currentThread __asm__("d_09d131dc");
extern int g_startTime __asm__("d_09d131b0");
extern volatile int g_isStopped __asm__("d_09a5b730");
extern const char g_sourceFile[] __asm__("s_09875f68");
extern const char g_setStopped[] __asm__("s_09875f80");
extern const char g_terminate[] __asm__("s_09875f98");
extern const char g_execute[] __asm__("s_09875fbc");

void setNavCoreIsStopped(int isStopped)
{
    CHBTrace trace(&g_traceStopped);
    trace.info(g_setStopped, isStopped);
    g_isStopped = isStopped;
}

CNavCoreWorkerThread *CNavCoreWorkerThread::getCurrent()
{
    CHBTrace trace(&g_traceCurrent);
    if (isNavCoreStopped()) {
        CHBThreadInfo info = hbThreadInfo(hbThreadId());
        trace.info(g_terminate, info.m_name);
        hbTerminateThread();
    }
    return g_currentThread.get();
}

int CNCMv2WrapThr::work()
{
    CHBTrace trace(&g_traceWork);
    const char *name = m_task->m_name;
    trace.info(g_execute, name, getMilliseconds() - g_startTime);
    if (m_function)
        m_function(m_argument);
    return 0;
}

CNavCoreWorkerThread::CNavCoreWorkerThread() : m_enterCount(0), m_leaveCount(0), m_running(1)
{
    if (g_currentThread.get())
        hbAssertFailed(177, g_sourceFile);
    else
        g_currentThread.set(this);
    CHBMutex mutex;
    mutex.lock();
    g_threads.append(this);
    mutex.unlock();
    m_event.create(0, 1, 0);
}

CNavCoreWorkerThread::~CNavCoreWorkerThread()
{
    m_event.destroy();
    CHBMutex mutex;
    mutex.lock();
    g_threads.remove(this);
    mutex.unlock();
    if (g_currentThread.get() == this)
        g_currentThread.set(0);
}
