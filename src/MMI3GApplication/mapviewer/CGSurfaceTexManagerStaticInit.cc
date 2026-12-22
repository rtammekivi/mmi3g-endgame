/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructString(CHBString *string, const char *text) __asm__("FUN_08078040");
void constructNullRect(CGNullRect *rect) __asm__("FUN_080bbd60");
void destroyString(CHBString *string) __asm__("FUN_08077774");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceGetTextures __asm__("d_09d8be74");
extern const char textGetTextures[] __asm__("s_09a173d4");
extern const CHBTraceInfo traceCreateTexture __asm__("d_09d8be68");
extern const char textCreateTexture[] __asm__("s_09a17418");
extern const CHBTraceInfo traceFreeTexture __asm__("d_09d8be5c");
extern const char textFreeTexture[] __asm__("s_09a1745c");
extern const CHBTraceInfo traceUpdateTextures __asm__("d_09d8be50");
extern const char textUpdateTextures[] __asm__("s_09a174a0");
extern const CHBTraceInfo traceGetUpdatedAreas __asm__("d_09d8be44");
extern const char textGetUpdatedAreas[] __asm__("s_09a174e8");
extern const CHBTraceInfo traceFreeLeastRecentlyUsedTex __asm__("d_09d8be38");
extern const char textFreeLeastRecentlyUsedTex[] __asm__("s_09a17530");
extern CHBString stringSurfaceRenderer __asm__("d_09d8be34");
extern const char textSurfaceRenderer[] __asm__("s_09a17580");

void staticInitGSurfaceTexManager(int initialize, int priority) __asm__("FUN_09361088");

void staticInitGSurfaceTexManager(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetTextures, textGetTextures);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCreateTexture, textCreateTexture);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFreeTexture, textFreeTexture);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateTextures, textUpdateTextures);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetUpdatedAreas, textGetUpdatedAreas);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFreeLeastRecentlyUsedTex, textFreeLeastRecentlyUsedTex);
    if (int now = priority == 0xffff && initialize == 1)
        constructString(&stringSurfaceRenderer, textSurfaceRenderer);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullRectGuard == 1) {
            constructNullRect(&nullRect);
        }
    if (int now = priority == 0xffff && initialize == 0)
        --nullRectGuard;
    if (int now = priority == 0xffff && initialize == 0)
        destroyString(&stringSurfaceRenderer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFreeLeastRecentlyUsedTex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetUpdatedAreas);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateTextures);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFreeTexture);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCreateTexture);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetTextures);
}
