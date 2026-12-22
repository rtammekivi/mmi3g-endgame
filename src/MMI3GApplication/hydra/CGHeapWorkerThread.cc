/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CGWorkerThreadC2Ev=0x08c87458 _ZN14CGWorkerThreadD2Ev=0x08c874f8 _ZN9CHeapUserC2Ei=0x080b8a14 _ZN18CGHeapWorkerThreadC2Ev=0x080b3cb4 _ZN18CGHeapWorkerThreadD2Ev=0x080b3d00 _ZN18CGHeapWorkerThreadD1Ev=0x080b3d30 _ZN18CGHeapWorkerThreadD0Ev=0x080b3d60 _ZTV18CGHeapWorkerThread=0x093ddaf8 _ZdlPv=0x0807e414 */
#include "CGTaskWorkerThread.h"
#include "CGnTrace.h"

int currentThreadPriority() __asm__("FUN_080b63e8");

CGHeapWorkerThread::CGHeapWorkerThread() : CHeapUser(currentThreadPriority())
{
    CGnTraceNull trace;
    registerUser();
}

CGHeapWorkerThread::~CGHeapWorkerThread()
{
    CGnTraceNull trace;
    unregisterUser();
}

void CGHeapWorkerThread::trigger()
{
    CGnTraceNull trace;
    CGWorkerThread::wait(-1);
}

void CGHeapWorkerThread::notify()
{
    CGnTraceNull trace;
    resume();
}
