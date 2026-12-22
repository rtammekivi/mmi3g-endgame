/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN15CGTaskQueueBaseC2Ev=0x080b3890 _ZN15CGTaskQueueBaseD2Ev=0x080b35f0 _ZN11CGTaskQueueC1Ev=0x080b0080 _ZN11CGTaskQueueD1Ev=0x080b0304 _ZN11CGTaskQueueD0Ev=0x080b0320 _ZTV11CGTaskQueue=0x093dc6a8 _ZdlPv=0x0807e414 _ZN18CGTaskWorkerThreadC1EP11CGTaskQueue=0x080b34dc _ZN18CGTaskWorkerThreadD1Ev=0x080b350c */
#include "CGTaskQueue.h"
#include "CGTaskWorkerThread.h"

short hbCreateThread(void (*entry)(CGTaskQueue ***parameter, void *thread), void *parameter, const char *name)
    __asm__("FUN_080834e8");
void hbRunThread(void *thread, CGWorkerThread *worker) __asm__("FUN_08083618");

CGTaskQueue::CGTaskQueue()
{
    CGnTraceNull trace;
}

CGTaskQueue::~CGTaskQueue()
{
    CGnTraceNull trace;
}

void CGTaskWorkerThreadLauncher::run(CGTaskQueue ***parameter, void *thread)
{
    CGTaskWorkerThread worker(**parameter);
    hbRunThread(thread, &worker);
}

short CGTaskWorkerThreadLauncher::create(CGTaskQueue *&taskQueue, const char *name)
{
    CGTaskQueue **parameter = &taskQueue;
    return hbCreateThread(run, &parameter, name);
}
