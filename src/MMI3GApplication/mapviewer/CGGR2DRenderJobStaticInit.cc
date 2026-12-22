/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructNullRect(CGNullRect *rect) __asm__("FUN_080bbd60");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceExecute __asm__("d_09d8a5f4");
extern const char textExecute[] __asm__("s_09a0dfa8");
extern const CHBTraceInfo traceScrollingFollows __asm__("d_09d8a5e8");
extern const char textScrollingFollows[] __asm__("s_09a0dfd8");
extern const CHBTraceInfo traceCGGR2DRenderJob __asm__("d_09d8a5dc");
extern const char textCGGR2DRenderJob[] __asm__("s_09a0e014");

void staticInitGGR2DRenderJob(int initialize, int priority) __asm__("FUN_0931fe64");

void staticInitGGR2DRenderJob(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceExecute, textExecute);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceScrollingFollows, textScrollingFollows);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGR2DRenderJob, textCGGR2DRenderJob);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullRectGuard == 1) {
            constructNullRect(&nullRect);
        }
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullScreenPointGuard == 1) {
            nullScreenPoint.m_first = 0;
            nullScreenPoint.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 0)
        --nullScreenPointGuard;
    if (int now = priority == 0xffff && initialize == 0)
        --nullRectGuard;
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGR2DRenderJob);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceScrollingFollows);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceExecute);
}
