/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN21CGGdbRouteTileBuilderC1EP13CGGdbDatabase=0x08cb8a7c _ZN21CGGdbRouteTileBuilderD1Ev=0x08cb8ba8 _ZN7CHBListI15SGGdbRouteLayerEixEi=0x08c91274 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbMostRouteProvider.h"
#include "CGGdbRouteTasks.h"

template <> SGGdbRouteLayer &CHBList<SGGdbRouteLayer>::operator[](int index);

extern const CGnTraceContext traceGetSingleContainer __asm__("d_0980e2c8");
extern const CGnTraceContext traceGetContainersInArea __asm__("d_0980e2d4");
extern const char textFalse[] __asm__("s_0980d224");
extern const char textCanNotAddTask[] __asm__("s_0980d9ec");
extern const char textNoGdb[] __asm__("s_0980daa0");
extern const char textArrayPosition[] __asm__("s_0980daf0");
extern const char textLayerNotFound[] __asm__("s_0980db00");
extern const char textInstanceNotKnown[] __asm__("s_0980db38");
extern const char textWrongLayer[] __asm__("s_0980dbbc");

void CGGdbRouteController::requestGetSingleContainer(int token, int client, unsigned layer, unsigned long long container)
{
    CGnTraceScope trace(&traceGetSingleContainer);
    CGGdbDatabaseReference gdb = m_gdbController->getDatabase(0);
    CGnTraceNull tokenTrace;
    CGnTraceNull clientTrace;
    CGnTraceNull layerTrace;
    if (gdb.isValid() && !(m_tileBuilder && m_tileBuilder->m_gdb.get() == gdb.get())) {
        if (m_tileBuilder)
            delete m_tileBuilder;
        m_tileBuilder = new CGGdbRouteTileBuilder(gdb.get());
    }
    if (!gdb.get() || !m_tileBuilder || !m_matchTaskQueue) {
        m_server->errorGetSingleContainer(token);
        return;
    }
    int index = findLayer(layer);
    if (index < 0) {
        m_server->errorGetSingleContainer(token);
        return;
    }
    int provider = findProvider(m_routes[index].m_key.m_index);
    if (provider < 0) {
        m_server->errorGetSingleContainer(token);
        return;
    }
    CGGdbRouteAdministratorReference administrator = m_providers[provider]->getRouteAdministrator(0);
    CHeapObject *object = administrator.get();
    if (!object) {
        m_server->errorGetSingleContainer(token);
        return;
    }
    GN_DEBUG();
    const CGGdbRawRouteReference &rawRoute = m_routes[index].m_rawRoute;
    const SGRouteKey &key = m_routes[index].m_key;
    void *heapBase = m_server->m_heapBase;
    CGTask *task = CGGdbRouteSingleContainerTask::create(this, token, client, layer, container, gdb, object,
                                                         m_tileBuilder, rawRoute, key, heapBase);
    if (!(task && m_matchTaskQueue->addTask(task))) {
        GN_ASSERT(&traceGetSingleContainer, GnError, 1210, textFalse, (textCanNotAddTask, task));
        if (task)
            task->destroy();
        m_server->errorGetSingleContainer(token);
        return;
    }
}

void CGGdbRouteController::requestGetContainersInArea(int token, int client, unsigned layer, const CHBList<SGPoint> &area)
{
    CGnTraceScope trace(&traceGetContainersInArea);
    GN_DEBUG();
    CGGdbDatabaseReference gdb = m_gdbController->getDatabase(0);
    if (!gdb.isValid() || !m_matchTaskQueue) {
        GN_TRACE(&traceGetContainersInArea, GnInfo, (textNoGdb, gdb.get(), m_matchTaskQueue));
        m_server->errorGetContainersInArea(token);
        return;
    }
    unsigned short number = layer;
    int index = findLayer(number);
    if (index < 0) {
        GN_ASSERT(&traceGetContainersInArea, GnWarning, 1076, textArrayPosition, (textLayerNotFound, layer));
        m_server->errorGetContainersInArea(token);
        return;
    }
    int provider = findProvider(m_routes[index].m_key.m_index);
    if (provider < 0 || m_providers[provider]->getRouteAdministrator(0).isNull()) {
        GN_TRACE(&traceGetContainersInArea, GnInfo,
                 (textInstanceNotKnown, provider,
                  provider >= 0 ? m_providers[provider]->getRouteAdministrator(0).get() : 0));
        m_server->errorGetContainersInArea(token);
        return;
    }
    unsigned level = number - m_routes[index].m_firstLayer;
    CGGdbDatabase *database = gdb.get();
    if (level >= database->m_levelAmount) {
        GN_TRACE(&traceGetContainersInArea, GnInfo, (textWrongLayer, layer));
        m_server->errorGetContainersInArea(token);
        return;
    }
    const CGGdbRawRouteReference &rawRoute = m_routes[index].m_rawRoute;
    CGTask *task = CGGdbRouteContainersInAreaTask::create(this, token, client, area, layer, database, level, rawRoute);
    if (!(task && m_matchTaskQueue->addTask(task))) {
        GN_ASSERT(&traceGetContainersInArea, GnError, 1110, textFalse, (textCanNotAddTask, task));
        if (task)
            task->destroy();
        m_server->errorGetContainersInArea(token);
    }
}
