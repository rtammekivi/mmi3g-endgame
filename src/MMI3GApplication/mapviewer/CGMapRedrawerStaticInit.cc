/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceStartRedraw __asm__("d_09d8be04");
extern const char textStartRedraw[] __asm__("s_09a16ffc");
extern const CHBTraceInfo traceStopRedraw __asm__("d_09d8bdf8");
extern const char textStopRedraw[] __asm__("s_09a1702c");
extern const CHBTraceInfo traceProcessTimer __asm__("d_09d8bdec");
extern const char textProcessTimer[] __asm__("s_09a1705c");

void staticInitGMapRedrawer(int initialize, int priority) __asm__("FUN_0935f2c8");

void staticInitGMapRedrawer(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStartRedraw, textStartRedraw);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStopRedraw, textStopRedraw);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessTimer, textProcessTimer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessTimer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStopRedraw);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStartRedraw);
}
