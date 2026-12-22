/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceScroll __asm__("d_09d8bda4");
extern const char textScroll[] __asm__("s_09a16c14");
extern const CHBTraceInfo traceScrollRoute __asm__("d_09d8bd98");
extern const char textScrollRoute[] __asm__("s_09a16c44");
extern const CHBTraceInfo traceStartScrollRoute __asm__("d_09d8bd8c");
extern const char textStartScrollRoute[] __asm__("s_09a16c7c");
extern const CHBTraceInfo traceStopScrollRoute __asm__("d_09d8bd80");
extern const char textStopScrollRoute[] __asm__("s_09a16cb8");
extern const CHBTraceInfo traceFindStartPosition __asm__("d_09d8bd74");
extern const char textFindStartPosition[] __asm__("s_09a16cf4");

void staticInitGMapRouteScroller(int initialize, int priority) __asm__("FUN_0935e30c");

void staticInitGMapRouteScroller(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceScroll, textScroll);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceScrollRoute, textScrollRoute);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStartScrollRoute, textStartScrollRoute);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStopScrollRoute, textStopScrollRoute);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindStartPosition, textFindStartPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindStartPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStopScrollRoute);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStartScrollRoute);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceScrollRoute);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceScroll);
}
