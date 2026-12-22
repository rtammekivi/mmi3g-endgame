/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceConstructor __asm__("d_09d0f450");
extern const char textConstructor[] __asm__("s_0983b718");
extern const CHBTraceInfo traceRequestNewWindow __asm__("d_09d0f444");
extern const char textRequestNewWindow[] __asm__("s_0983b764");
extern const CHBTraceInfo traceRequestDeleteWindow __asm__("d_09d0f438");
extern const char textRequestDeleteWindow[] __asm__("s_0983b7b4");
extern const CHBTraceInfo traceRequestSetViewport __asm__("d_09d0f42c");
extern const char textRequestSetViewport[] __asm__("s_0983b808");
extern const CHBTraceInfo traceRequestUpdate __asm__("d_09d0f420");
extern const char textRequestUpdate[] __asm__("s_0983b85c");
extern const CHBTraceInfo traceRequestComitUpdate __asm__("d_09d0f414");
extern const char textRequestComitUpdate[] __asm__("s_0983b8a8");
extern const CHBTraceInfo traceRequestSetVisible __asm__("d_09d0f408");
extern const char textRequestSetVisible[] __asm__("s_0983b8fc");
extern const CHBTraceInfo traceInitLayerManager __asm__("d_09d0f3fc");
extern const char textInitLayerManager[] __asm__("s_0983b94c");
extern const CHBTraceInfo traceClearSurface __asm__("d_09d0f3f0");
extern const char textClearSurface[] __asm__("s_0983b99c");
extern const CHBTraceInfo traceUnregisterDisplayable __asm__("d_09d0f3e4");
extern const char textUnregisterDisplayable[] __asm__("s_0983b9e8");
extern const CHBTraceInfo traceResizeDisplayable __asm__("d_09d0f3d8");
extern const char textResizeDisplayable[] __asm__("s_0983ba3c");

void staticInitGMapLayerManagerImpl(int initialize, int priority) __asm__("FUN_08d5ce44");

void staticInitGMapLayerManagerImpl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceConstructor, textConstructor);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestNewWindow, textRequestNewWindow);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestDeleteWindow, textRequestDeleteWindow);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetViewport, textRequestSetViewport);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestUpdate, textRequestUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestComitUpdate, textRequestComitUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetVisible, textRequestSetVisible);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInitLayerManager, textInitLayerManager);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceClearSurface, textClearSurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUnregisterDisplayable, textUnregisterDisplayable);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResizeDisplayable, textResizeDisplayable);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResizeDisplayable);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUnregisterDisplayable);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceClearSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInitLayerManager);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetVisible);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestComitUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetViewport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestDeleteWindow);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestNewWindow);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceConstructor);
}
