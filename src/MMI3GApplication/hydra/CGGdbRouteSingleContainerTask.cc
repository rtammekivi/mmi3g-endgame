/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceC2ERKS_=0x08cc4888 memset=0x0804b7cc _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN14CHeapReferenceC1ERKS_=0x08cc4888 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN22CGGdbRawRouteReferenceC1ERKS_=0x08cbbe28 _ZTV29CGGdbRouteSingleContainerTask=0x0980f950 _ZN29CGGdbRouteSingleContainerTaskC1EP20CGGdbRouteControlleriijyRK22CGGdbDatabaseReferenceP11CHeapObjectP21CGGdbRouteTileBuilderRK22CGGdbRawRouteReferenceRK10SGRouteKeyP15CHeapManagement=0x08c96d60 _ZN29CGGdbRouteSingleContainerTaskD1Ev=0x08c96e08 _ZN29CGGdbRouteSingleContainerTaskD0Ev=0x08c96e44 */
#include "CGGdbRouteTasks.h"

extern const CGnTraceContext traceComplete __asm__("d_0980fcd4");
extern const char textController[] __asm__("s_0980fc90");
extern const char textNoController[] __asm__("s_0980fca4");

CGGdbRouteSingleContainerTask::CGGdbRouteSingleContainerTask(
    CGGdbRouteController *controller, int token, int client, unsigned layer, unsigned long long container,
    const CGGdbDatabaseReference &gdb, CHeapObject *administrator, CGGdbRouteTileBuilder *tileBuilder,
    const CGGdbRawRouteReference &rawRoute, const SGRouteKey &key, CHeapManagement *heap)
    : m_token(token), m_client(client), m_layer(layer), m_position(container), m_gdb(gdb),
      m_administrator(administrator), m_tileBuilder(tileBuilder), m_rawRoute(rawRoute), m_key(key), m_heap(heap),
      m_result(0)
{
    CGnTraceNull trace;
    m_controller = controller;
    memset(&m_container, 0, sizeof(m_container));
}

CGGdbRouteSingleContainerTask::~CGGdbRouteSingleContainerTask()
{
    CGnTraceNull trace;
    m_controller = 0;
}

CGGdbRouteSingleContainerTask *CGGdbRouteSingleContainerTask::create(
    CGGdbRouteController *controller, int token, int client, unsigned layer, unsigned long long container,
    const CGGdbDatabaseReference &gdb, CHeapObject *administrator, CGGdbRouteTileBuilder *tileBuilder,
    const CGGdbRawRouteReference &rawRoute, const SGRouteKey &key, CHeapManagement *heap)
{
    CGnTraceNull trace;
    return new CGGdbRouteSingleContainerTask(controller, token, client, layer, container, gdb, administrator,
                                             tileBuilder, rawRoute, key, heap);
}

void CGGdbRouteSingleContainerTask::complete()
{
    CGnTraceScope trace(&traceComplete);
    GN_DEBUG();
    if (!m_controller)
        GN_ASSERT(&traceComplete, GnError, 279, textController, (textNoController));
    if (m_controller)
        m_controller->responseSingleContainer(m_token, m_client, m_container, m_result);
    m_gdb.release();
    m_rawRoute.release();
}
