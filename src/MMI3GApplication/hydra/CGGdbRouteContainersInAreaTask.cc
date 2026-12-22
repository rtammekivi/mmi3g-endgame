/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN14CHeapReferenceC1ERKS_=0x08cc4888 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN22CGGdbRawRouteReferenceC1ERKS_=0x08cbbe28 _ZTV30CGGdbRouteContainersInAreaTask=0x0980fce0 _ZN30CGGdbRouteContainersInAreaTaskC1EP20CGGdbRouteControlleriiRK7CHBListI7SGPointEjP13CGGdbDatabaseiRK22CGGdbRawRouteReference=0x08c975d8 _ZN30CGGdbRouteContainersInAreaTaskD1Ev=0x08c97590 _ZN30CGGdbRouteContainersInAreaTaskD0Ev=0x08c9753c _ZN7CHBListI7SGPointEC1ERKS1_=0x08c89c74 _ZN7CHBListI7SGPointED1Ev=0x08c89970 _ZN7CHBListI18SGContainerElementEC1Ev=0x08c89990 _ZN7CHBListI18SGContainerElementED1Ev=0x08c87d0c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbRouteTasks.h"

extern const CGnTraceContext traceComplete __asm__("d_09810078");
extern const char textController[] __asm__("s_0980fd8c");
extern const char textEmpty[] __asm__("d_0980fda0");

template <> CHBList<SGPoint>::CHBList(const CHBList<SGPoint> &other);
template <> CHBList<SGPoint>::~CHBList();
template <> CHBList<SGContainerElement>::CHBList();
template <> CHBList<SGContainerElement>::~CHBList();

void CGGdbRouteContainersInAreaTask::complete()
{
    CGnTraceScope trace(&traceComplete);
    GN_DEBUG();
    if (!m_controller)
        GN_ASSERT(&traceComplete, GnError, 331, textController, (textEmpty));
    if (m_controller)
        m_controller->responseContainersInArea(m_token, m_client, m_containers, m_result);
}

CGGdbRouteContainersInAreaTask::~CGGdbRouteContainersInAreaTask()
{
    CGnTraceNull trace;
    GN_DEBUG();
    m_controller = 0;
}

CGGdbRouteContainersInAreaTask::CGGdbRouteContainersInAreaTask(CGGdbRouteController *controller, int token, int client,
                                                               const CHBList<SGPoint> &area, unsigned layer,
                                                               CGGdbDatabase *gdb, int level,
                                                               const CGGdbRawRouteReference &rawRoute)
    : m_token(token), m_client(client), m_area(area), m_layer(layer), m_gdb(gdb),
      m_level(level), m_rawRoute(rawRoute), m_result(0)
{
    CGnTraceNull trace;
    GN_DEBUG();
    m_controller = controller;
}

CGGdbRouteContainersInAreaTask *CGGdbRouteContainersInAreaTask::create(CGGdbRouteController *controller, int token,
                                                                       int client, const CHBList<SGPoint> &area,
                                                                       unsigned layer, CGGdbDatabase *gdb, int level,
                                                                       const CGGdbRawRouteReference &rawRoute)
{
    CGnTraceNull trace;
    GN_DEBUG();
    return new CGGdbRouteContainersInAreaTask(controller, token, client, area, layer, gdb, level, rawRoute);
}
