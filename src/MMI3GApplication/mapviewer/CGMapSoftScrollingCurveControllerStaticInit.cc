/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceScroll __asm__("d_09d8bdbc");
extern const char textScroll[] __asm__("s_09a16dbc");
extern const CHBTraceInfo traceProcessTimer __asm__("d_09d8bdb0");
extern const char textProcessTimer[] __asm__("s_09a16dfc");

void staticInitGMapSoftScrollingCurveController(int initialize, int priority) __asm__("FUN_0935e96c");

void staticInitGMapSoftScrollingCurveController(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceScroll, textScroll);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessTimer, textProcessTimer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessTimer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceScroll);
}
