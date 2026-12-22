/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CGStaticPoints.h"

class CGTileCache;

struct CGTileTimeout {
    int m_seconds;
    int m_nanoseconds;
};

void constructString(CHBString *string, const char *text) __asm__("FUN_08078040");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructTileCache(CGTileCache *cache) __asm__("FUN_09323268");
void constructNullRect(CGNullRect *rect) __asm__("FUN_080bbd60");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void destroyString(CHBString *string) __asm__("FUN_08077774");

extern CHBString string25DMap __asm__("d_09d8a62c");
extern const char text25DMap[] __asm__("s_09a0e7e8");
extern const CHBTraceInfo traceInit __asm__("d_09d8a6b4");
extern const char textInit[] __asm__("s_09a0e7f0");
extern const CHBTraceInfo traceCreateBufferTextures __asm__("d_09d8a6a8");
extern const char textCreateBufferTextures[] __asm__("s_09a0e820");
extern const CHBTraceInfo traceRender __asm__("d_09d8a69c");
extern const char textRender[] __asm__("s_09a0e860");
extern const CHBTraceInfo traceSetRaster __asm__("d_09d8a690");
extern const char textSetRaster[] __asm__("s_09a0e894");
extern const CHBTraceInfo traceUpdate __asm__("d_09d8a684");
extern const char textUpdate[] __asm__("s_09a0e8c8");
extern const CHBTraceInfo traceRefresh __asm__("d_09d8a678");
extern const char textRefresh[] __asm__("s_09a0e8fc");
extern const CHBTraceInfo traceDoRender __asm__("d_09d8a66c");
extern const char textDoRender[] __asm__("s_09a0e930");
extern const CHBTraceInfo traceRenderTiles __asm__("d_09d8a660");
extern const char textRenderTiles[] __asm__("s_09a0e964");
extern const CHBTraceInfo traceCopyTexImage __asm__("d_09d8a654");
extern const char textCopyTexImage[] __asm__("s_09a0e99c");
extern const CHBTraceInfo traceGetTexTile __asm__("d_09d8a648");
extern const char textGetTexTile[] __asm__("s_09a0e9d4");
extern const CHBTraceInfo traceGetBorderSize __asm__("d_09d8a63c");
extern const char textGetBorderSize[] __asm__("s_09a0ea0c");
extern const CHBTraceInfo traceGetFreeBufferTexture __asm__("d_09d8a630");
extern const char textGetFreeBufferTexture[] __asm__("s_09a0ea44");
extern CGTileTimeout tileTimeout __asm__("d_09d8a624");
extern CGTileCache tileCache __asm__("d_09d8a60c");

void staticInitGTexTileRenderer(int initialize, int priority) __asm__("FUN_09326478");

void staticInitGTexTileRenderer(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructString(&string25DMap, text25DMap);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInit, textInit);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCreateBufferTextures, textCreateBufferTextures);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRender, textRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetRaster, textSetRaster);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdate, textUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRefresh, textRefresh);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoRender, textDoRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderTiles, textRenderTiles);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCopyTexImage, textCopyTexImage);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetTexTile, textGetTexTile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetBorderSize, textGetBorderSize);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetFreeBufferTexture, textGetFreeBufferTexture);
    if (int now = priority == 0xffff && initialize == 1) {
        tileTimeout.m_seconds = 0;
        tileTimeout.m_nanoseconds = 900000000;
    }
    if (int now = priority == 0xffff && initialize == 1)
        constructTileCache(&tileCache);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullRectGuard == 1) {
            constructNullRect(&nullRect);
        }
    if (int now = priority == 0xffff && initialize == 0)
        --nullRectGuard;
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetFreeBufferTexture);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetBorderSize);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetTexTile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCopyTexImage);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderTiles);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRefresh);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetRaster);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCreateBufferTextures);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInit);
    if (int now = priority == 0xffff && initialize == 0)
        destroyString(&string25DMap);
}
