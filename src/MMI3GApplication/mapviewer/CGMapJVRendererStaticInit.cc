/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceClear __asm__("d_09a6c54c");
extern const char textClear[] __asm__("s_093e0ea8");
extern const CHBTraceInfo traceResponseUpdate __asm__("d_09a6c540");
extern const char textResponseUpdate[] __asm__("s_093e0ed0");
extern const CHBTraceInfo traceDrawSymbol3d __asm__("d_09a6c534");
extern const char textDrawSymbol3d[] __asm__("s_093e0f00");
extern const CHBTraceInfo traceProcessEventForTimer __asm__("d_09a6c528");
extern const char textProcessEventForTimer[] __asm__("s_093e0f30");
extern const CHBTraceInfo traceDrawOverlapPlusRest __asm__("d_09a6c51c");
extern const char textDrawOverlapPlusRest[] __asm__("s_093e0f68");

void staticInitGMapJVRenderer(int initialize, int priority) __asm__("FUN_080bec3c");

void staticInitGMapJVRenderer(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceClear, textClear);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseUpdate, textResponseUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDrawSymbol3d, textDrawSymbol3d);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEventForTimer, textProcessEventForTimer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDrawOverlapPlusRest, textDrawOverlapPlusRest);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullScreenPointGuard == 1) {
            nullScreenPoint.m_first = 0;
            nullScreenPoint.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 0)
        --nullScreenPointGuard;
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDrawOverlapPlusRest);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEventForTimer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDrawSymbol3d);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceClear);
}
