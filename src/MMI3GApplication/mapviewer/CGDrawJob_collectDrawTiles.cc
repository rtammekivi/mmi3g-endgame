/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI17CGGdbTileAccessorEC1Ev=0x0925b4c4 _ZN7CHBListI17CGGdbTileAccessorED1Ev=0x0925b4e4 _ZN7CHBListI17CGGdbTileAccessorEixEi=0x0925c77c _ZN7CHBListI17CGPoiTileAccessorEC1Ev=0x0925bb68 _ZN7CHBListI17CGPoiTileAccessorED1Ev=0x0925bb88 _ZN7CHBListI17CGPoiTileAccessorEixEi=0x0925c748 _ZN7CHBListI19CGTrailTileAccessorEC1Ev=0x08d36f84 _ZN7CHBListI19CGTrailTileAccessorED1Ev=0x08d36fa4 _ZN7CHBListI19CGTrailTileAccessorEixEi=0x08d36ff8 _ZN7CHBListI19CGRouteTileAccessorEC1Ev=0x08d35604 _ZN7CHBListI19CGRouteTileAccessorED1Ev=0x08d35624 _ZN7CHBListI19CGRouteTileAccessorEixEi=0x08d37210 _ZN21CGDrawTileObjectsListC1Ei=0x09338af8 _ZN21CGDrawTileObjectsListD1Ev=0x09337018 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGDrawJob.h"
#include "CHBTrace.h"
#include "CHBList.h"

enum { Trace_Info = 8 };

enum { Layer_Static, Layer_Poi, Layer_Route, Layer_Trail };

class CGGdbTileAccessor : public CGDrawTilePointer {
public:
    CGGdbTileAccessor();
    ~CGGdbTileAccessor();
};

class CGPoiTileAccessor : public CGDrawTilePointer {
public:
    CGPoiTileAccessor();
    ~CGPoiTileAccessor();
};

class CGTrailTileAccessor : public CGDrawTilePointer {
public:
    CGTrailTileAccessor();
    ~CGTrailTileAccessor();
};

class CGRouteTileAccessor : public CGDrawTilePointer {
public:
    CGRouteTileAccessor();
    ~CGRouteTileAccessor();
};

extern const CHBTraceInfo traceCollectDrawTiles __asm__("d_09d8a940");
extern const char s_tiles[] __asm__("s_09a1082c");
extern const char s_area[] __asm__("s_09a10868");
extern const char s_noUpdate[] __asm__("s_09a10890");
extern const char s_keepStatic[] __asm__("s_09a1089c");
extern const char s_keepPoi[] __asm__("s_09a108b8");
extern const char s_keepTrail[] __asm__("s_09a108cc");
extern const char s_keepRoute[] __asm__("s_09a108e4");
extern const char s_notProcessed[] __asm__("s_09a108fc");

int CGDrawJob::collectDrawTiles()
{
    CHBTrace trace(&traceCollectDrawTiles);
    CHBList<CGGdbTileAccessor> gdbTiles;
    int isStaticUnchanged = m_owner->m_route->m_collector.getGdbTiles(gdbTiles);
    CHBList<CGPoiTileAccessor> poiTiles;
    int isPoiUnchanged = m_owner->m_route->m_collector.getPoiTiles(poiTiles);
    CHBList<CGTrailTileAccessor> trailTiles;
    int isTrailUnchanged = m_owner->m_route->m_collector.getTrailTiles(trailTiles);
    CHBList<CGRouteTileAccessor> routeTiles;
    int isRouteUnchanged = m_owner->m_route->m_collector.getRouteTiles(routeTiles);
    int hasRoute = 0;
    int i;
    for (i = 0; i < routeTiles.count(); i++) {
        if (routeTiles[i]->routeType() == 1 && routeTiles[i]->m_data->hasRoute()) {
            hasRoute = 1;
            break;
        }
    }
    trace.info(s_tiles, gdbTiles.count(), poiTiles.count(), trailTiles.count(), routeTiles.count(), m_owner->m_loadScale);
    if (trace.isEnabled(Trace_Info)) {
        int previous = 0;
        int i = m_owner->m_corners.count();
        while (--i != -1) {
            int left = m_owner->m_corners.at(previous).m_position.m_x;
            int top = m_owner->m_corners.at(previous).m_position.m_y;
            int right = m_owner->m_corners.at(i).m_position.m_x;
            int bottom = m_owner->m_corners.at(i).m_position.m_y;
            trace.info(s_area, left, top, right, bottom);
            previous = i;
        }
    }
    if (isStaticUnchanged) {
        if (isPoiUnchanged) {
            if (isTrailUnchanged) {
                if (isRouteUnchanged) {
                    trace.info(s_noUpdate);
                    return hasRoute;
                }
            }
        }
    }
    int isProcessed = 1;
    CGDrawTileObjectsList tiles(20);
    if (isStaticUnchanged) {
        trace.info(s_keepStatic);
        collectTiles(*m_owner->m_queue, tiles, Layer_Static);
    } else {
        i = gdbTiles.count();
        while (--i != -1) {
            const CGDrawTilePointer &tile = gdbTiles[i];
            isProcessed = processTileInfo(tiles, tile, validateTileIndex(findTileIndex(tile))) && isProcessed;
        }
    }
    if (isPoiUnchanged) {
        trace.info(s_keepPoi);
        collectTiles(*m_owner->m_queue, tiles, Layer_Poi);
    } else {
        i = poiTiles.count();
        while (--i != -1) {
            const CGDrawTilePointer &tile = poiTiles[i];
            isProcessed = processTileInfo(tiles, tile, validateTileIndex(findTileIndex(tile))) && isProcessed;
        }
    }
    if (isTrailUnchanged) {
        trace.info(s_keepTrail);
        collectTiles(*m_owner->m_queue, tiles, Layer_Trail);
    } else if (m_owner->m_styles->m_streets.trail(0) && m_owner->m_styles->m_streets.trail(0)->isShown()) {
        i = trailTiles.count();
        while (--i != -1)
            isProcessed = generateTrailTile(tiles, trailTiles[i]) && isProcessed;
    }
    if (isRouteUnchanged) {
        trace.info(s_keepRoute);
        collectTiles(*m_owner->m_queue, tiles, Layer_Route);
    } else {
        m_owner->m_route->setPosition(m_owner->m_routeId, m_owner->m_routeUpdates, m_owner->m_routeIndex,
                                      m_owner->m_routePosition);
        m_owner->m_route->updateSettings();
        for (i = 0; i < routeTiles.count(); i++)
            isProcessed = generateRouteTile(tiles, routeTiles[i]) && isProcessed;
        if (!isProcessed)
            trace.warning(s_notProcessed);
    }
    updateTileList(tiles);
    return hasRoute;
}
