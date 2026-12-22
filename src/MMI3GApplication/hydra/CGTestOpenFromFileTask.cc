/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZN22CGTestOpenFromFileTaskC1EP13CGHydraServer=0x080b332c _ZN22CGTestOpenFromFileTaskD1Ev=0x080b3364 _ZN22CGTestOpenFromFileTaskD0Ev=0x080b3398 _ZTV22CGTestOpenFromFileTask=0x093dd560 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGTestOpenFromFileTask.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceCreate __asm__("d_093dd780");
extern const char textTaskNotNull[] __asm__("s_093dd6e4");
extern const char textCanNotInstantiate[] __asm__("s_093dd704");

CGTestOpenFromFileTask::CGTestOpenFromFileTask(CGHydraServer *server) : m_server(server), m_context(0), m_result(0)
{
    CGnTraceNull trace;
}

CGTestOpenFromFileTask::~CGTestOpenFromFileTask()
{
    CGnTraceNull trace;
    m_result = 0;
    m_context = 0;
}

bool CGTestOpenFromFileTask::create(CGHydraServer *server, int context, const CHBString &fileName,
                                    CGTestOpenFromFileTask *&task)
{
    CGnTraceScope trace(&traceCreate);
    task = new CGTestOpenFromFileTask(server);
    if (!task) {
        GN_ASSERT(&traceCreate, GnError, 68, textTaskNotNull, (textCanNotInstantiate));
        return false;
    }
    task->m_context = context;
    task->m_fileName = fileName;
    return true;
}
