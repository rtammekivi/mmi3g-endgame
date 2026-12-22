/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN18CGHeapWorkerThreadC2Ev=0x080b3cb4 _ZN18CGHeapWorkerThreadD2Ev=0x080b3d00 _ZN18CGTaskWorkerThreadC1EP11CGTaskQueue=0x080b34dc _ZN18CGTaskWorkerThreadD1Ev=0x080b350c _ZN18CGTaskWorkerThreadD0Ev=0x080b3534 _ZTV18CGTaskWorkerThread=0x093dd78c _ZdlPv=0x0807e414 */
#include "CGTaskWorkerThread.h"
#include "CGTaskQueue.h"

extern const CGnTraceContext traceExecute __asm__("d_093dd8a0");

CGTaskWorkerThread::CGTaskWorkerThread(CGTaskQueue *queue) : m_queue(queue)
{
    CGnTraceNull trace;
}

CGTaskWorkerThread::~CGTaskWorkerThread()
{
    CGnTraceNull trace;
    m_queue = 0;
}

int CGTaskWorkerThread::execute()
{
    CGnTraceScope trace(&traceExecute);
    if (m_queue)
        m_queue->execute(this);
    return -1;
}
