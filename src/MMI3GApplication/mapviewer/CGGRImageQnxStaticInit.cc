/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceLoadToVideoMemory __asm__("d_09d0cb78");
extern const char textLoadToVideoMemory[] __asm__("s_098305d0");
extern const CHBTraceInfo traceRender __asm__("d_09d0cb6c");
extern const char textRender[] __asm__("s_09830608");
extern const CHBTraceInfo traceRenderAlpha __asm__("d_09d0cb60");
extern const char textRenderAlpha[] __asm__("s_09830634");

void staticInitGGRImageQnx(int initialize, int priority) __asm__("FUN_08d10828");

void staticInitGGRImageQnx(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceLoadToVideoMemory, textLoadToVideoMemory);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRender, textRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderAlpha, textRenderAlpha);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullScreenPointGuard == 1) {
            nullScreenPoint.m_first = 0;
            nullScreenPoint.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 0)
        --nullScreenPointGuard;
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderAlpha);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceLoadToVideoMemory);
}
