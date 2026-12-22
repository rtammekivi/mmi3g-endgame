/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZN18CGFileResourceTaskC1EP14CGFileResourcei=0x080b5180 _ZN18CGFileResourceTaskD1Ev=0x080b51b0 _ZN18CGFileResourceTaskD0Ev=0x080b51cc _ZTV18CGFileResourceTask=0x093de3d0 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CGFileResourceTask.h"
#include "CGFileResource.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceCreate __asm__("d_093de550");
extern const CGnTraceContext traceExecute __asm__("d_093de55c");
extern const CGnTraceContext traceComplete __asm__("d_093de568");
extern const char textTaskNotNull[] __asm__("s_093de4a8");
extern const char textCanNotInstantiate[] __asm__("s_093de4c4");
extern const char textFalse[] __asm__("s_093de510");
extern const char textUnknownAction[] __asm__("s_093de518");

CGFileResourceTask::CGFileResourceTask(CGFileResource *resource, int action) : m_resource(resource), m_action(action)
{
    CGnTraceNull trace;
}

CGFileResourceTask::~CGFileResourceTask()
{
    CGnTraceNull trace;
}

bool CGFileResourceTask::create(CGFileResource *resource, int action, CGFileResourceTask *&task)
{
    CGnTraceScope trace(&traceCreate);
    task = new CGFileResourceTask(resource, action);
    if (!task) {
        GN_ASSERT(&traceCreate, GnFatal, 66, textTaskNotNull, (textCanNotInstantiate));
        return false;
    }
    return true;
}

bool CGFileResourceTask::execute()
{
    CGnTraceScope trace(&traceExecute);
    switch (m_action) {
    case CGFileResourceAction::Open:
        return m_resource->executeOpen(this);
    case CGFileResourceAction::Check:
        return m_resource->executeCheck(this);
    case CGFileResourceAction::Close:
        return m_resource->executeClose(this);
    default:
        GN_ASSERT(&traceExecute, GnWarning, 102, textFalse, (textUnknownAction, m_action));
        break;
    }
    return false;
}

void CGFileResourceTask::complete()
{
    CGnTraceScope trace(&traceComplete);
    switch (m_action) {
    case CGFileResourceAction::Open:
        m_resource->completeOpen(this);
        break;
    case CGFileResourceAction::Check:
        m_resource->completeCheck(this);
        break;
    case CGFileResourceAction::Close:
        m_resource->completeClose(this);
        break;
    default:
        GN_ASSERT(&traceComplete, GnWarning, 145, textFalse, (textUnknownAction, m_action));
        break;
    }
}
