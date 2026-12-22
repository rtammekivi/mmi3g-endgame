/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN15CGTaskQueueBaseC2Ev=0x080b3890 _ZN15CGTaskQueueBaseD2Ev=0x080b35f0 _ZN11CGTaskQueueC1Ev=0x080b0080 _ZN11CGTaskQueueD1Ev=0x080b0304 _ZN11CGTaskQueueD0Ev=0x080b0320 _ZTV11CGTaskQueue=0x093dc6a8 _ZdlPv=0x0807e414 */
#include "CGTaskQueue.h"

CGTaskQueue::CGTaskQueue()
{
    CGnTraceNull trace;
}

CGTaskQueue::~CGTaskQueue()
{
    CGnTraceNull trace;
}
