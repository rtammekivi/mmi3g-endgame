/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
#include "CGTerrainServerController.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceDestroy __asm__("d_09813ce4");
extern const char textDestroy[] __asm__("s_09813398");

void CGTerrainController::destroy()
{
    CGnTraceScope trace(&traceDestroy);
    GN_TRACE(&traceDestroy, GnStatus, (textDestroy));
    m_server->deregisterController(this);
    m_taskQueue->destroy();
    m_taskQueue = 0;
    delete this;
}
