/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceMapviewerMapviewCGMapViewTestWrapperFpsTimer __asm__("d_09d0f284");
extern const char textMapviewerMapviewCGMapViewTestWrapperFpsTimer[] __asm__("s_09838cdc");
extern const CHBTraceInfo traceMapviewerMapviewCGMapViewTestWrapperRouteTimer __asm__("d_09d0f278");
extern const char textMapviewerMapviewCGMapViewTestWrapperRouteTimer[] __asm__("s_09838d0c");
extern const CHBTraceInfo traceSetZoomTest __asm__("d_09d0f26c");
extern const char textSetZoomTest[] __asm__("s_09838d40");
extern const CHBTraceInfo traceSetRouteTest __asm__("d_09d0f260");
extern const char textSetRouteTest[] __asm__("s_09838d80");
extern const CHBTraceInfo traceSetRotationTestMultipleLevels __asm__("d_09d0f254");
extern const char textSetRotationTestMultipleLevels[] __asm__("s_09838dc0");
extern const CHBTraceInfo traceSetRotationTest __asm__("d_09d0f248");
extern const char textSetRotationTest[] __asm__("s_09838e10");
extern const CHBTraceInfo traceDoZoomTest __asm__("d_09d0f23c");
extern const char textDoZoomTest[] __asm__("s_09838e54");
extern const CHBTraceInfo traceSetScrollTest __asm__("d_09d0f230");
extern const char textSetScrollTest[] __asm__("s_09838e94");
extern const CHBTraceInfo traceDoRotationTestMultipleLevels __asm__("d_09d0f224");
extern const char textDoRotationTestMultipleLevels[] __asm__("s_09838ed4");
extern const CHBTraceInfo traceDoJumpTest __asm__("d_09d0f218");
extern const char textDoJumpTest[] __asm__("s_09838f24");
extern const CHBTraceInfo traceDoJumpTestTime __asm__("d_09d0f20c");
extern const char textDoJumpTestTime[] __asm__("s_09838f64");

void staticInitGMapViewTestWrapper(int initialize, int priority) __asm__("FUN_08d4f7cc");

void staticInitGMapViewTestWrapper(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewTestWrapperFpsTimer, textMapviewerMapviewCGMapViewTestWrapperFpsTimer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMapviewerMapviewCGMapViewTestWrapperRouteTimer, textMapviewerMapviewCGMapViewTestWrapperRouteTimer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetZoomTest, textSetZoomTest);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetRouteTest, textSetRouteTest);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetRotationTestMultipleLevels, textSetRotationTestMultipleLevels);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetRotationTest, textSetRotationTest);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoZoomTest, textDoZoomTest);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetScrollTest, textSetScrollTest);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoRotationTestMultipleLevels, textDoRotationTestMultipleLevels);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoJumpTest, textDoJumpTest);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoJumpTestTime, textDoJumpTestTime);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoJumpTestTime);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoJumpTest);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoRotationTestMultipleLevels);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetScrollTest);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoZoomTest);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetRotationTest);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetRotationTestMultipleLevels);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetRouteTest);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetZoomTest);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewTestWrapperRouteTimer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMapviewerMapviewCGMapViewTestWrapperFpsTimer);
}
