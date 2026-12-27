/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN15CGResourceEventC1EP13CGHydraServer=0x080b3dde _ZN15CGResourceEventD1Ev=0x080b3de6 _ZN12CGLayerEventC1EP13CGHydraServer=0x080b5004 _ZN12CGLayerEventD1Ev=0x080b500c _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN7CHBListI11CGLayerInfoEixEi=0x080b034c _ZN7CHBListI11CGLayerInfoE6resizeEiRKS0_=0x080b151c */
#include "CGHydraServer.h"
#include "CGFileResource.h"
#include "CGFileResourceAdministrator.h"
#include "CGHydraEvents.h"
#include "CGTaskQueue.h"
#include "CGTestOpenFromFileTask.h"
#include "CGnTrace.h"

extern template class CHBList<CGLayerInfo>;

extern const CGnTraceContext traceServerClose __asm__("d_093dc794");
extern const CGnTraceContext traceServerOpen __asm__("d_093dc7a0");
extern const CGnTraceContext traceServerUpdateLayers __asm__("d_093dc7ac");
extern const CGnTraceContext traceServerTestOpen __asm__("d_093dc7b8");
extern const char s_closeResource[] __asm__("s_093dc384");
extern const char s_openResource[] __asm__("s_093dc3ac");
extern const char s_layerInfo[] __asm__("s_093dc3dc");
extern const char s_tileLayer[] __asm__("s_093dc3e8");
extern const char s_routeTileLayer[] __asm__("s_093dc43c");
extern const char s_sceneryLayer[] __asm__("s_093dc4c8");
extern const char s_imageLayer[] __asm__("s_093dc4f8");
extern const char s_surfaceLayer[] __asm__("s_093dc51c");
extern const char s_soarTerrainLayer[] __asm__("s_093dc54c");
extern const char s_unknownLayer[] __asm__("s_093dc59c");
extern const char s_false[] __asm__("s_093dc5b0");
extern const char s_testOpen[] __asm__("s_093dc5e0");
extern const char s_noOpenDirect[] __asm__("s_093dc614");
extern const CGnTraceContext traceServerPrintThreads __asm__("d_093dc6c8");
extern const char s_hydraInformation[] __asm__("s_093db82c");
extern const char s_hydraThread[] __asm__("s_093db840");
extern const char s_hydraServerVersion[] __asm__("s_093db868");
extern const char s_baseVersion[] __asm__("s_093db898");
extern const char s_heapVersion[] __asm__("s_093db8c4");
extern const char s_accessVersion[] __asm__("s_093db8f0");

struct CHBThreadInfo {
    unsigned short id() const { return m_id; }
    unsigned systemThreadId() const { return m_systemThreadId; }

    unsigned short m_id;
    unsigned m_processId;
    unsigned m_systemThreadId;
    unsigned m_systemProcessId;
    int m_16[2];
    const char *m_processName;
    char m_name[68];
};

int hbThreadId() __asm__("FUN_08083014");
CHBThreadInfo hbThreadInfo(int threadId) __asm__("FUN_0806b27c");

void CGHydraServer::addResourceNamePattern(const CHBString &pattern)
{
    if (m_resourceNamePatterns.indexOf(pattern) >= 0)
        return;
    m_resourceNamePatterns.insert(m_resourceNamePatterns.count(), 1, &pattern);
    for (int i = m_resourceAdministrators.count() - 1; i >= 0; i--)
        m_resourceAdministrators[i]->updateResourceNamePatterns();
}

void CGHydraServer::sendResourceEvent()
{
    CGnTraceNull trace;
    setResourceVersion(1);
    CGResourceEvent event(this);
    event.send();
}

void CGHydraServer::sendLayerEvent()
{
    CGnTraceNull trace;
    CGLayerEvent event(this);
    event.send();
}

void CGHydraServer::close(CGFileResource *resource)
{
    CGnTraceScope trace(&traceServerClose);
    GN_TRACE(&traceServerClose, GnStatus, (s_closeResource, resource->m_name.c_str()));
    for (unsigned i = 0; i < LayerHandlerAmount; i++) {
        if (m_layerHandlers[i])
            m_layerHandlers[i]->close(resource);
    }
    sendResourceEvent();
    sendLayerEvent();
}

bool CGHydraServer::open(CGFileResource *resource)
{
    CGnTraceScope trace(&traceServerOpen);
    GN_TRACE(&traceServerOpen, GnStatus, (s_openResource, resource->m_name.c_str()));
    bool used = false;
    for (unsigned i = 0; i < LayerHandlerAmount; i++) {
        if (m_layerHandlers[i] && m_layerHandlers[i]->open(resource))
            used = true;
    }
    sendLayerEvent();
    return used;
}

void CGHydraServer::requestTestOpenFromFile(const int &request, const CHBString &fileName)
{
    CGnTraceScope trace(&traceServerTestOpen);
    GN_TRACE(&traceServerTestOpen, GnInfo, (s_testOpen, fileName.c_str()));
    for (unsigned i = 0; i < LayerHandlerAmount; i++) {
        CGLayerHandler *handler = m_layerHandlers[i];
        if (handler && handler->openDirect(fileName)) {
            if (handler->m_changed)
                updateLayers();
            if (m_heapManagement)
                m_heapManagement->dump();
            responseTestOpenFromFile(request, 1);
            return;
        }
    }
    GN_TRACE(&traceServerTestOpen, 64, (s_noOpenDirect, fileName.c_str()));
    CGTestOpenFromFileTask *task;
    CGTestOpenFromFileTask::create(this, request, fileName, task);
    m_taskQueue->addTask(task);
}

void CGHydraServer::updateLayers()
{
    CGnTraceScope trace(&traceServerUpdateLayers);
    bool changed = false;
    for (unsigned i = 0; i < LayerHandlerAmount; i++) {
        if (m_layerHandlers[i])
            changed |= m_layerHandlers[i]->m_changed;
    }
    if (changed) {
        CHBList<CGLayerInfo> &layers = getLayers();
        layers.resize(0, CGLayerInfo());
        for (unsigned i = 0; i < LayerHandlerAmount; i++) {
            if (m_layerHandlers[i])
                m_layerHandlers[i]->updateLayers(i, &layers);
        }
        GN_TRACE(&traceServerUpdateLayers, GnInfo, (s_layerInfo));
        for (int i = 0; i < layers.count(); i++) {
            CGLayerInfo &layer = layers[i];
            switch (layer.m_type) {
            case CGLayerInfo::Tile:
                GN_TRACE(&traceServerUpdateLayers, GnInfo,
                         (s_tileLayer, i, layer.m_handle, layer.m_tile.m_minimumScale, layer.m_tile.m_maximumScale,
                          layer.m_tile.m_bounding.m_left, layer.m_tile.m_bounding.m_top,
                          layer.m_tile.m_bounding.m_right, layer.m_tile.m_bounding.m_bottom));
                break;
            case CGLayerInfo::RouteTile:
                GN_TRACE(&traceServerUpdateLayers, GnInfo,
                         (s_routeTileLayer, i, layer.m_handle, layer.m_routeTile.m_routeIndex,
                          layer.m_routeTile.m_routeKey.m_0, layer.m_routeTile.m_routeKey.m_4,
                          layer.m_routeTile.m_routeKey.m_8, layer.m_routeTile.m_routeKey.m_c,
                          layer.m_routeTile.m_routeType, layer.m_routeTile.m_minimumScale,
                          layer.m_routeTile.m_maximumScale, layer.m_routeTile.m_bounding.m_left,
                          layer.m_routeTile.m_bounding.m_top, layer.m_routeTile.m_bounding.m_right,
                          layer.m_routeTile.m_bounding.m_bottom));
                break;
            case CGLayerInfo::Scenery:
                GN_TRACE(&traceServerUpdateLayers, GnInfo, (s_sceneryLayer, i, layer.m_handle, layer.m_scenery.m_lods));
                break;
            case CGLayerInfo::Image:
                GN_TRACE(&traceServerUpdateLayers, GnInfo, (s_imageLayer, i, layer.m_handle));
                break;
            case CGLayerInfo::Surface:
                GN_TRACE(&traceServerUpdateLayers, GnInfo,
                         (s_surfaceLayer, i, layer.m_handle, layer.m_surface.m_level));
                break;
            case CGLayerInfo::SoarTerrain:
                GN_TRACE(&traceServerUpdateLayers, GnInfo,
                         (s_soarTerrainLayer, i, layer.m_handle, layer.m_soarTerrain.m_depth,
                          layer.m_soarTerrain.m_bounding.m_left, layer.m_soarTerrain.m_bounding.m_top,
                          layer.m_soarTerrain.m_bounding.m_right, layer.m_soarTerrain.m_bounding.m_bottom));
                break;
            default:
                GN_ASSERT(&traceServerUpdateLayers, GnError, 1355, s_false, (s_unknownLayer));
                break;
            }
        }
        notifyAttribute(0xc0000000);
    }
}

void CGHydraServer::printThreads()
{
    CGnTraceScope trace(&traceServerPrintThreads);
    CHBThreadInfo info = hbThreadInfo(hbThreadId());
    GN_TRACE(&traceServerPrintThreads, GnStatus, (s_hydraInformation));
    GN_TRACE(&traceServerPrintThreads, GnStatus, (s_hydraThread, info.m_processId, info.m_systemProcessId,
                                                  info.m_processName, info.id(), info.systemThreadId(), info.m_name));
    GN_TRACE(&traceServerPrintThreads, GnStatus, (s_hydraServerVersion));
    GN_TRACE(&traceServerPrintThreads, GnStatus, (s_baseVersion));
    GN_TRACE(&traceServerPrintThreads, GnStatus, (s_heapVersion));
    GN_TRACE(&traceServerPrintThreads, GnStatus, (s_accessVersion));
}
