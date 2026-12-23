/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN14CGTmcPointListC1ERKS_=0x08d14920 _ZN14CGTmcPointListD1Ev=0x08d12e04 __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 */
#include "CGTmcRenderer.h"
#include "CGTmcRoad.h"

class CGTmcRoadProjection {
public:
    virtual ~CGTmcRoadProjection();
    virtual void project(CGTmcPoint &point) = 0;
};

void drawRoad(const CGTmcRoadStyle *style, int target, int state, const CGTmcPointList &points, int side)
    __asm__("FUN_09277468");

void CGTmcRenderer::drawRoads(CGTmcRoadProjection *projection, int target, int state)
{
    if (m_styles) {
        CGSyncMutexLock lock(&m_roadMutex);
        for (int i = 0; i < m_roads.count(); i++) {
            const CGTmcRoad &road = m_roads.at(i);
            if (road.m_events.count() > 0) {
                const unsigned short *events = &road.m_events.at(0);
                const CGTmcRoadStyle *style = m_styles->findStyle(events, road.m_events.count(), road.m_start, road.m_end);
                CGTmcPointList points(road.m_points);
                for (int j = 0; j < points.count(); j++)
                    projection->project(points[j]);
                drawRoad(style, target, state, points, road.m_side);
            }
        }
    }
}
