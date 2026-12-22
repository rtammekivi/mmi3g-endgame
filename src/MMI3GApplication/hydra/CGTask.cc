/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZN6CGTaskD0Ev=0x080b3c80 _ZTV6CGTask=0x093ddadc _ZdlPv=0x0807e414 */
#include "CGTask.h"
#include "CGnTrace.h"

CGTask::CGTask()
{
    CGnTraceNull trace;
}

CGTask::~CGTask()
{
    CGnTraceNull trace;
}

void CGTask::destroy()
{
    CGnTraceNull trace;
    delete this;
}
