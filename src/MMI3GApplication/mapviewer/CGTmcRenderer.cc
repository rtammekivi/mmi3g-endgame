/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGTmcRendererC1Ev=0x09332ea4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGTmcRendererBaseC2Ev=0x09332988 _ZN13CGTmcTileListC1Ev=0x09332e84 _ZN13CGTmcRoadListC1Ev=0x0931bf28 _ZN13CGTmcRoadListD1Ev=0x0931beb8 _ZN13CGTmcSignListC1Ev=0x092e4938 _ZN13CGTmcSignListD1Ev=0x092e4958 _ZN17CGTmcWorkerThreadC1EPKci=0x08c77d14 _ZN15CGTmcRoadFilterC1Ev=0x0934cad8 _ZN11CGSyncMutexC1Ev=0x08081b74 _ZN9CGTmcAreaC1Ev=0x080bbd60 __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 */
#include "CGTmcRenderer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCreate __asm__("d_09d8a82c");
extern const char workerThreadName[] __asm__("s_09a0f5c0");

CGTmcRenderer::CGTmcRenderer()
    : m_version(0), m_hasNewRoads(0), m_hasNewSigns(0), m_thread(workerThreadName, 1), m_source(0), m_styles(0)
{
    CHBTrace trace(&traceCreate);
}

int CGTmcRenderer::updateRoads(const int *isAborted)
{
    int hasNewRoads = 0;
    if (m_source) {
        CGTmcRoadList roads;
        m_isAborted = isAborted;
        m_isUpdated = 0;
        m_source->findRoads(m_tiles, m_styles, roads, m_filter);
        if (!*isAborted) {
            CGSyncMutexLock lock(&m_roadMutex);
            m_hasNewRoads = roads.count() > 0 || m_roads.count() > 0;
            m_roads.swap(roads);
            hasNewRoads = m_hasNewRoads;
        }
    }
    return hasNewRoads;
}

int CGTmcRenderer::updateSigns(const int *isAborted)
{
    int hasNewSigns = 0;
    if (m_source) {
        CGTmcSignList signs;
        CGTmcArea area;
        for (int i = 0; i < m_tiles.count(); i++)
            area.unite(m_tiles.at(i)->m_area);
        m_source->findSigns(area, m_styles, signs);
        if (!*isAborted) {
            CGSyncMutexLock lock(&m_signMutex);
            m_hasNewSigns = m_signs.count() > 0 || signs.count() > 0;
            m_signs.swap(signs);
            hasNewSigns = m_hasNewSigns;
        }
    }
    return hasNewSigns;
}

int CGTmcRenderer::takeSigns(CGTmcSignList &signs)
{
    CGSyncMutexLock lock(&m_signMutex);
    int hasNewSigns = m_hasNewSigns;
    if (m_source && m_source->isEnabled())
        copySigns(signs, m_signs);
    m_hasNewSigns = 0;
    return hasNewSigns;
}
