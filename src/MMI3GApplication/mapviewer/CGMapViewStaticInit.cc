/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceBeginUpdate __asm__("d_09d0d318");
extern const char textBeginUpdate[] __asm__("s_0983404c");
extern const CHBTraceInfo traceResponseUpdate __asm__("d_09d0d30c");
extern const char textResponseUpdate[] __asm__("s_09834074");
extern const CHBTraceInfo traceScroll __asm__("d_09d0d300");
extern const char textScroll[] __asm__("s_098340a0");
extern const CHBTraceInfo traceUpdateComplete __asm__("d_09d0d2f4");
extern const char textUpdateComplete[] __asm__("s_098340c4");
extern const CHBTraceInfo traceCarPositionChanged __asm__("d_09d0d2e8");
extern const char textCarPositionChanged[] __asm__("s_098340f0");
extern const CHBTraceInfo traceSetViewport __asm__("d_09d0d2dc");
extern const char textSetViewport[] __asm__("s_09834120");
extern const CHBTraceInfo traceRecalcMatricesAndWorldRect __asm__("d_09d0d2d0");
extern const char textRecalcMatricesAndWorldRect[] __asm__("s_09834148");
extern const CHBTraceInfo traceResponseSetVisible __asm__("d_09d0d2c4");
extern const char textResponseSetVisible[] __asm__("s_09834180");
extern const CHBTraceInfo traceCheckUpdate __asm__("d_09d0d2b8");
extern const char textCheckUpdate[] __asm__("s_098341b0");
extern const CHBTraceInfo traceCollectTrailMarkers __asm__("d_09d0d2ac");
extern const char textCollectTrailMarkers[] __asm__("s_098341d8");
extern const CHBTraceInfo traceEndUpdate __asm__("d_09d0d2a0");
extern const char textEndUpdate[] __asm__("s_09834208");
extern const CHBTraceInfo traceNotifyStyleInfoData __asm__("d_09d0d294");
extern const char textNotifyStyleInfoData[] __asm__("s_09834230");
extern const CHBTraceInfo traceDumpGdbStyleIdentifier __asm__("d_09d0d288");
extern const char textDumpGdbStyleIdentifier[] __asm__("s_09834260");
extern const CHBTraceInfo traceSetZoomLevel __asm__("d_09d0d27c");
extern const char textSetZoomLevel[] __asm__("s_09834294");
extern const CHBTraceInfo traceNotifyStaticGdbData __asm__("d_09d0d270");
extern const char textNotifyStaticGdbData[] __asm__("s_098342c0");
extern const CHBTraceInfo traceSetAppearance __asm__("d_09d0d264");
extern const char textSetAppearance[] __asm__("s_098342f0");
extern const CHBTraceInfo traceUpdateViewportMode __asm__("d_09d0d258");
extern const char textUpdateViewportMode[] __asm__("s_0983431c");
extern const CHBTraceInfo traceVisibleRoutes __asm__("d_09d0d24c");
extern const char textVisibleRoutes[] __asm__("s_0983434c");
extern const CHBTraceInfo traceNotifyPoiData __asm__("d_09d0d240");
extern const char textNotifyPoiData[] __asm__("s_09834378");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d0d234");
extern const char textProcessEvent[] __asm__("s_098343a4");
extern const CHBTraceInfo traceStartDrawJob __asm__("d_09d0d228");
extern const char textStartDrawJob[] __asm__("s_098343d0");
extern const CHBTraceInfo traceUpdateCamera __asm__("d_09d0d21c");
extern const char textUpdateCamera[] __asm__("s_098343fc");
extern const CHBTraceInfo traceSetCarPositionViewport __asm__("d_09d0d210");
extern const char textSetCarPositionViewport[] __asm__("s_09834428");

void staticInitGMapView(int initialize, int priority) __asm__("FUN_08d3bdb0");

void staticInitGMapView(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceBeginUpdate, textBeginUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseUpdate, textResponseUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceScroll, textScroll);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateComplete, textUpdateComplete);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCarPositionChanged, textCarPositionChanged);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetViewport, textSetViewport);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRecalcMatricesAndWorldRect, textRecalcMatricesAndWorldRect);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseSetVisible, textResponseSetVisible);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckUpdate, textCheckUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCollectTrailMarkers, textCollectTrailMarkers);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceEndUpdate, textEndUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceNotifyStyleInfoData, textNotifyStyleInfoData);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDumpGdbStyleIdentifier, textDumpGdbStyleIdentifier);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetZoomLevel, textSetZoomLevel);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceNotifyStaticGdbData, textNotifyStaticGdbData);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetAppearance, textSetAppearance);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateViewportMode, textUpdateViewportMode);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceVisibleRoutes, textVisibleRoutes);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceNotifyPoiData, textNotifyPoiData);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStartDrawJob, textStartDrawJob);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateCamera, textUpdateCamera);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetCarPositionViewport, textSetCarPositionViewport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetCarPositionViewport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateCamera);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStartDrawJob);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceNotifyPoiData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceVisibleRoutes);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateViewportMode);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetAppearance);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceNotifyStaticGdbData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetZoomLevel);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDumpGdbStyleIdentifier);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceNotifyStyleInfoData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceEndUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCollectTrailMarkers);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseSetVisible);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRecalcMatricesAndWorldRect);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetViewport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCarPositionChanged);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateComplete);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceScroll);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceBeginUpdate);
}
