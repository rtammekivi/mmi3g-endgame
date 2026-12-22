/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN23CGTaskEventReceiverBaseC2Ev=0x080b3854 _ZN23CGTaskEventReceiverBaseD2Ev=0x080b37f0 _ZN19CGTaskEventReceiverC1Ev=0x080b3870 _ZN19CGTaskEventReceiverD1Ev=0x080b3838 _ZN19CGTaskEventReceiverD0Ev=0x080b380c _ZTV19CGTaskEventReceiver=0x093dd8ac _ZN15CGTaskEventBaseC1EP6CGTask=0x080b359c _ZdlPv=0x0807e414 */
#include "CGTask.h"
#include "CGTaskQueue.h"

CGTaskEventReceiver::CGTaskEventReceiver()
{
    CGnTraceNull trace;
}

CGTaskEventReceiver::~CGTaskEventReceiver()
{
    CGnTraceNull trace;
}

void CGTaskEventReceiver::processEvent(CGTaskQueueEvent *event)
{
    CGnTraceNull trace;
    event->m_task->complete();
    event->m_task->destroy();
}

CGTaskEventBase::CGTaskEventBase(CGTask *task) : m_task(task)
{
    CGnTraceNull trace;
}
