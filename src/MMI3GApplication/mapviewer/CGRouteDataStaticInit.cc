/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceFindSetting __asm__("d_09d8ab44");
extern const char textFindSetting[] __asm__("s_09a12690");
extern const CHBTraceInfo traceFindUpdateCounter __asm__("d_09d8ab38");
extern const char textFindUpdateCounter[] __asm__("s_09a126c0");
extern const CHBTraceInfo traceFindPoint __asm__("d_09d8ab2c");
extern const char textFindPoint[] __asm__("s_09a126f8");
extern const CHBTraceInfo traceCalcOverviewBoundingBox __asm__("d_09d8ab20");
extern const char textCalcOverviewBoundingBox[] __asm__("s_09a12728");
extern const CHBTraceInfo traceCalcBoundingBoxFromCar __asm__("d_09d8ab14");
extern const char textCalcBoundingBoxFromCar[] __asm__("s_09a12764");
extern const CHBTraceInfo traceProcessPendingDescriptors __asm__("d_09d8ab08");
extern const char textProcessPendingDescriptors[] __asm__("s_09a127a0");
extern const CHBTraceInfo traceCollectTargetFlags __asm__("d_09d8aafc");
extern const char textCollectTargetFlags[] __asm__("s_09a127e0");
extern const CHBTraceInfo traceCollectBlockageMarkers __asm__("d_09d8aaf0");
extern const char textCollectBlockageMarkers[] __asm__("s_09a12818");
extern const CHBTraceInfo traceCollectTrailMarkers __asm__("d_09d8aae4");
extern const char textCollectTrailMarkers[] __asm__("s_09a12854");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d8aad8");
extern const char textProcessEvent[] __asm__("s_09a1288c");
extern const CHBTraceInfo traceProcess __asm__("d_09d8aacc");
extern const char textProcess[] __asm__("s_09a128bc");
extern const CHBTraceInfo traceOnContainerReceived __asm__("d_09d8aac0");
extern const char textOnContainerReceived[] __asm__("s_09a128e8");
extern const CHBTraceInfo traceUpdateRouteData __asm__("d_09d8aab4");
extern const char textUpdateRouteData[] __asm__("s_09a12920");
extern const CHBTraceInfo traceToRouteTileLayer __asm__("d_09d8aaa8");
extern const char textToRouteTileLayer[] __asm__("s_09a12954");
extern const CHBTraceInfo traceLogStateAndEvent __asm__("d_09d8aa9c");
extern const char textLogStateAndEvent[] __asm__("s_09a12988");
extern const CHBTraceInfo traceLogRouteData __asm__("d_09d8aa90");
extern const char textLogRouteData[] __asm__("s_09a129bc");
extern const CHBTraceInfo traceReportRouteDataSource __asm__("d_09d8aa84");
extern const char textReportRouteDataSource[] __asm__("s_09a129ec");
extern const CHBTraceInfo traceReportAdditionalRouteData __asm__("d_09d8aa78");
extern const char textReportAdditionalRouteData[] __asm__("s_09a12a28");
extern const CHBTraceInfo traceReportRouteLines __asm__("d_09d8aa6c");
extern const char textReportRouteLines[] __asm__("s_09a12a68");
extern const CHBTraceInfo traceCGRouteDataReportRouteData __asm__("d_09d8aa60");
extern const char textCGRouteDataReportRouteData[] __asm__("s_09a12a9c");

void staticInitGRouteData(int initialize, int priority) __asm__("FUN_09346960");

void staticInitGRouteData(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindSetting, textFindSetting);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindUpdateCounter, textFindUpdateCounter);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindPoint, textFindPoint);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCalcOverviewBoundingBox, textCalcOverviewBoundingBox);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCalcBoundingBoxFromCar, textCalcBoundingBoxFromCar);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessPendingDescriptors, textProcessPendingDescriptors);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCollectTargetFlags, textCollectTargetFlags);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCollectBlockageMarkers, textCollectBlockageMarkers);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCollectTrailMarkers, textCollectTrailMarkers);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcess, textProcess);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceOnContainerReceived, textOnContainerReceived);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateRouteData, textUpdateRouteData);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceToRouteTileLayer, textToRouteTileLayer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceLogStateAndEvent, textLogStateAndEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceLogRouteData, textLogRouteData);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReportRouteDataSource, textReportRouteDataSource);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReportAdditionalRouteData, textReportAdditionalRouteData);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReportRouteLines, textReportRouteLines);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGRouteDataReportRouteData, textCGRouteDataReportRouteData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGRouteDataReportRouteData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReportRouteLines);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReportAdditionalRouteData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReportRouteDataSource);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceLogRouteData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceLogStateAndEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceToRouteTileLayer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateRouteData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceOnContainerReceived);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcess);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCollectTrailMarkers);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCollectBlockageMarkers);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCollectTargetFlags);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessPendingDescriptors);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCalcBoundingBoxFromCar);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCalcOverviewBoundingBox);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindPoint);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindUpdateCounter);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindSetting);
}
