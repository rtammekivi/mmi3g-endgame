/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CGWorkerThreadC2Ev=0x08c87458 _ZN14CGWorkerThreadD2Ev=0x08c874f8 _ZN14CGWorkerThreadD1Ev=0x08c87580 _ZN14CGWorkerThreadD0Ev=0x08c87608 _ZTV14CGWorkerThread=0x0980a83c _ZN13CHBWorkerBaseC2Ev=0x08c78120 _ZN13CHBWorkerBaseD2Ev=0x08c7817c _ZdlPv=0x0807e414 memcpy=0x08049910 */
#include "CGTaskWorkerThread.h"
#include "CGnTrace.h"

struct CGWorkerThreadInfo {
    char m_0[28];
    char m_name[68];
};

int currentThreadId() __asm__("FUN_08083014");
CGWorkerThreadInfo threadInfo(int id) __asm__("FUN_0806b27c");

extern const CGnTraceContext traceWorkerCreate __asm__("d_0980a9b0");
extern const CGnTraceContext traceWorkerDestroy __asm__("d_0980a9bc");
extern const CGnTraceContext traceWorkerStop __asm__("d_0980a9c8");
extern const CGnTraceContext traceWorkerExecute __asm__("d_0980a9d4");
extern const char s_workerCreate[] __asm__("s_0980a8c8");
extern const char s_workerDestroy[] __asm__("s_0980a904");

CGWorkerThread::CGWorkerThread() : m_running(1)
{
    CGnTraceScope trace(&traceWorkerCreate);
    CGWorkerThreadInfo info = threadInfo(currentThreadId());
    GN_TRACE(&traceWorkerCreate, GnInfo, (s_workerCreate, info.m_name));
    m_event.create(0, 1, 0);
}

CGWorkerThread::~CGWorkerThread()
{
    CGnTraceScope trace(&traceWorkerDestroy);
    CGWorkerThreadInfo info = threadInfo(currentThreadId());
    GN_TRACE(&traceWorkerDestroy, GnInfo, (s_workerDestroy, info.m_name));
    m_event.destroy();
}

void CGWorkerThread::stop()
{
    CGnTraceScope trace(&traceWorkerStop);
    m_running = 0;
    resume();
}

int CGWorkerThread::execute()
{
    CGnTraceScope trace(&traceWorkerExecute);
    do {
        enter();
        int timeout = work();
        leave();
        if (m_running)
            m_event.wait(timeout);
    } while (m_running);
}

int CGWorkerThread::wait(int timeout)
{
    CGnTraceNull trace;
    if (!m_running)
        return 0;
    leave();
    m_event.wait(timeout);
    enter();
    return m_running;
}
