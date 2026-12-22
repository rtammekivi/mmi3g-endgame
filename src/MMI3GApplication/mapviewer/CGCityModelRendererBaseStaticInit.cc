/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructString(CHBString *string, const char *text) __asm__("FUN_08078040");
void constructNullRect(CGNullRect *rect) __asm__("FUN_080bbd60");
void destroyString(CHBString *string) __asm__("FUN_08077774");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceSetTiles __asm__("d_09d8c3c8");
extern const char textSetTiles[] __asm__("s_09a17c08");
extern const CHBTraceInfo tracePreprocess __asm__("d_09d8c3bc");
extern const char textPreprocess[] __asm__("s_09a17c44");
extern const CHBTraceInfo traceRender __asm__("d_09d8c3b0");
extern const char textRender[] __asm__("s_09a17c84");
extern const CHBTraceInfo traceRenderPlane __asm__("d_09d8c3a4");
extern const char textRenderPlane[] __asm__("s_09a17cc0");
extern const CHBTraceInfo traceRenderTransparentBuildings __asm__("d_09d8c398");
extern const char textRenderTransparentBuildings[] __asm__("s_09a17d00");
extern const CHBTraceInfo traceSetMaterial __asm__("d_09d8c38c");
extern const char textSetMaterial[] __asm__("s_09a17d50");
extern const CHBTraceInfo traceSetLandUseMaterial __asm__("d_09d8c380");
extern const char textSetLandUseMaterial[] __asm__("s_09a17d90");
extern const CHBTraceInfo traceActivateTexture __asm__("d_09d8c374");
extern const char textActivateTexture[] __asm__("s_09a17dd8");
extern const CHBTraceInfo traceUpdateCullingInfo __asm__("d_09d8c368");
extern const char textUpdateCullingInfo[] __asm__("s_09a17e1c");
extern const CHBTraceInfo traceGetBuildings __asm__("d_09d8c35c");
extern const char textGetBuildings[] __asm__("s_09a17e64");
extern const CHBTraceInfo traceProcessTiles __asm__("d_09d8c350");
extern const char textProcessTiles[] __asm__("s_09a17ea4");
extern CHBString stringCityModelRenderer __asm__("d_09d8c34c");
extern const char textCityModelRenderer[] __asm__("s_09a17ee4");

void staticInitGCityModelRendererBase(int initialize, int priority) __asm__("FUN_09367840");

void staticInitGCityModelRendererBase(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetTiles, textSetTiles);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&tracePreprocess, textPreprocess);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRender, textRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderPlane, textRenderPlane);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderTransparentBuildings, textRenderTransparentBuildings);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetMaterial, textSetMaterial);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetLandUseMaterial, textSetLandUseMaterial);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceActivateTexture, textActivateTexture);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateCullingInfo, textUpdateCullingInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetBuildings, textGetBuildings);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessTiles, textProcessTiles);
    if (int now = priority == 0xffff && initialize == 1)
        constructString(&stringCityModelRenderer, textCityModelRenderer);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullRectGuard == 1) {
            constructNullRect(&nullRect);
        }
    if (int now = priority == 0xffff && initialize == 0)
        --nullRectGuard;
    if (int now = priority == 0xffff && initialize == 0)
        destroyString(&stringCityModelRenderer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessTiles);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetBuildings);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateCullingInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceActivateTexture);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetLandUseMaterial);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetMaterial);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderTransparentBuildings);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderPlane);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&tracePreprocess);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetTiles);
}
