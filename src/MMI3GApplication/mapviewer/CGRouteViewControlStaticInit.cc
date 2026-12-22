/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceZoomToRoutes __asm__("d_09d8aa24");
extern const char textZoomToRoutes[] __asm__("s_09a115ec");
extern const CHBTraceInfo traceSetRouteAttributes __asm__("d_09d8aa18");
extern const char textSetRouteAttributes[] __asm__("s_09a11624");
extern const CHBTraceInfo traceInterpretDescriptors __asm__("d_09d8aa0c");
extern const char textInterpretDescriptors[] __asm__("s_09a11664");
extern const CHBTraceInfo traceInterpretRouteCard __asm__("d_09d8aa00");
extern const char textInterpretRouteCard[] __asm__("s_09a116a4");
extern const CHBTraceInfo traceInterpretRouteSegmentCard __asm__("d_09d8a9f4");
extern const char textInterpretRouteSegmentCard[] __asm__("s_09a116e4");
extern const CHBTraceInfo traceGetRouteData __asm__("d_09d8a9e8");
extern const char textGetRouteData[] __asm__("s_09a11728");
extern const CHBTraceInfo traceLogDescriptors __asm__("d_09d8a9dc");
extern const char textLogDescriptors[] __asm__("s_09a11760");

void staticInitGRouteViewControl(int initialize, int priority) __asm__("FUN_09340d68");

void staticInitGRouteViewControl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceZoomToRoutes, textZoomToRoutes);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetRouteAttributes, textSetRouteAttributes);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInterpretDescriptors, textInterpretDescriptors);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInterpretRouteCard, textInterpretRouteCard);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInterpretRouteSegmentCard, textInterpretRouteSegmentCard);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetRouteData, textGetRouteData);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceLogDescriptors, textLogDescriptors);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceLogDescriptors);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetRouteData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInterpretRouteSegmentCard);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInterpretRouteCard);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInterpretDescriptors);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetRouteAttributes);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceZoomToRoutes);
}
