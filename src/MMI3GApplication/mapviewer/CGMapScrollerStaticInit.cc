/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceStartScrolling __asm__("d_09d0d014");
extern const char textStartScrolling[] __asm__("s_098328d8");
extern const CHBTraceInfo traceProcessTimer __asm__("d_09d0d008");
extern const char textProcessTimer[] __asm__("s_0983290c");
extern const CHBTraceInfo traceProcessTime __asm__("d_09d0cffc");
extern const char textProcessTime[] __asm__("s_09832940");
extern const CHBTraceInfo traceDoStep __asm__("d_09d0cff0");
extern const char textDoStep[] __asm__("s_09832970");
extern const CHBTraceInfo traceScrollByIndex __asm__("d_09d0cfe4");
extern const char textScrollByIndex[] __asm__("s_0983299c");

void staticInitCGMapScroller(int initialize, int priority) __asm__("FUN_08d22204");

void staticInitCGMapScroller(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStartScrolling, textStartScrolling);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessTimer, textProcessTimer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessTime, textProcessTime);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoStep, textDoStep);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceScrollByIndex, textScrollByIndex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceScrollByIndex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoStep);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessTime);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessTimer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStartScrolling);
}
