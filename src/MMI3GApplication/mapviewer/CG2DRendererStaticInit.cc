/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructNullRect(CGNullRect *rect) __asm__("FUN_080bbd60");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceRender __asm__("d_09d8a4bc");
extern const char textRender[] __asm__("s_09a0d224");
extern const CHBTraceInfo traceRenderWithBuffer __asm__("d_09d8a4b0");
extern const char textRenderWithBuffer[] __asm__("s_09a0d250");
extern const CHBTraceInfo traceDoNaming __asm__("d_09d8a4a4");
extern const char textDoNaming[] __asm__("s_09a0d288");
extern const CHBTraceInfo traceGetVisibleArea __asm__("d_09d8a498");
extern const char textGetVisibleArea[] __asm__("s_09a0d2b8");
extern const CHBTraceInfo traceComputeScreenRectExtension __asm__("d_09d8a48c");
extern const char textComputeScreenRectExtension[] __asm__("s_09a0d2ec");
extern const CHBTraceInfo traceHandleBufferSurfaceAllocation __asm__("d_09d8a480");
extern const char textHandleBufferSurfaceAllocation[] __asm__("s_09a0d32c");
extern const CHBTraceInfo traceCheckNewTiles __asm__("d_09d8a474");
extern const char textCheckNewTiles[] __asm__("s_09a0d370");
extern const CHBTraceInfo traceFinishRender __asm__("d_09d8a378");
extern const char textFinishRender[] __asm__("s_09a0d3a4");
extern const CHBTraceInfo traceCopyBufferToScreen __asm__("d_09d8a384");
extern const char textCopyBufferToScreen[] __asm__("s_09a0d3d8");
extern const CHBTraceInfo traceResetBuffer __asm__("d_09d8a468");
extern const char textResetBuffer[] __asm__("s_09a0d410");
extern const CHBTraceInfo traceResetBufferMainPart __asm__("d_09d8a45c");
extern const char textResetBufferMainPart[] __asm__("s_09a0d444");
extern const CHBTraceInfo traceSleep __asm__("d_09d8a450");
extern const char textSleep[] __asm__("s_09a0d480");
extern const CHBTraceInfo traceWakeup __asm__("d_09d8a444");
extern const char textWakeup[] __asm__("s_09a0d4ac");
extern const CHBTraceInfo traceDeleteTile __asm__("d_09d8a438");
extern const char textDeleteTile[] __asm__("s_09a0d4d8");
extern const CHBTraceInfo traceMakeRectangleValid __asm__("d_09d8a42c");
extern const char textMakeRectangleValid[] __asm__("s_09a0d508");
extern const CHBTraceInfo traceRenderHighlight __asm__("d_09d8a390");
extern const char textRenderHighlight[] __asm__("s_09a0d540");
extern const CHBTraceInfo traceDoScrollBufferLeft __asm__("d_09d8a420");
extern const char textDoScrollBufferLeft[] __asm__("s_09a0d578");
extern const CHBTraceInfo traceDoScrollBufferRight __asm__("d_09d8a414");
extern const char textDoScrollBufferRight[] __asm__("s_09a0d5b0");
extern const CHBTraceInfo traceDoScrollBufferDown __asm__("d_09d8a408");
extern const char textDoScrollBufferDown[] __asm__("s_09a0d5ec");
extern const CHBTraceInfo traceDoScrollBufferUp __asm__("d_09d8a3fc");
extern const char textDoScrollBufferUp[] __asm__("s_09a0d624");
extern const CHBTraceInfo traceDoRender __asm__("d_09d8a3f0");
extern const char textDoRender[] __asm__("s_09a0d65c");
extern const CHBTraceInfo traceRenderImageInstanceGroups __asm__("d_09d8a3e4");
extern const char textRenderImageInstanceGroups[] __asm__("s_09a0d68c");
extern const CHBTraceInfo traceDrawCenterOfBuffer __asm__("d_09d8a3d8");
extern const char textDrawCenterOfBuffer[] __asm__("s_09a0d6cc");
extern const CHBTraceInfo traceComputeNewTilesBBox __asm__("d_09d8a3cc");
extern const char textComputeNewTilesBBox[] __asm__("s_09a0d704");
extern const CHBTraceInfo traceClearValidBufferRect __asm__("d_09d8a3c0");
extern const char textClearValidBufferRect[] __asm__("s_09a0d740");
extern const CHBTraceInfo traceUpdateRenderingNaming __asm__("d_09d8a3b4");
extern const char textUpdateRenderingNaming[] __asm__("s_09a0d77c");
extern const CHBTraceInfo traceRenderImageInstanceGroupsWithoutRedraw __asm__("d_09d8a3a8");
extern const char textRenderImageInstanceGroupsWithoutRedraw[] __asm__("s_09a0d7b8");
extern const CHBTraceInfo traceWaitForScrolling __asm__("d_09d8a39c");
extern const char textWaitForScrolling[] __asm__("s_09a0d804");

void staticInitG2DRenderer(int initialize, int priority) __asm__("FUN_0931ac2c");

void staticInitG2DRenderer(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRender, textRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderWithBuffer, textRenderWithBuffer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoNaming, textDoNaming);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetVisibleArea, textGetVisibleArea);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceComputeScreenRectExtension, textComputeScreenRectExtension);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHandleBufferSurfaceAllocation, textHandleBufferSurfaceAllocation);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckNewTiles, textCheckNewTiles);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFinishRender, textFinishRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCopyBufferToScreen, textCopyBufferToScreen);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResetBuffer, textResetBuffer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResetBufferMainPart, textResetBufferMainPart);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSleep, textSleep);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceWakeup, textWakeup);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDeleteTile, textDeleteTile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMakeRectangleValid, textMakeRectangleValid);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderHighlight, textRenderHighlight);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoScrollBufferLeft, textDoScrollBufferLeft);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoScrollBufferRight, textDoScrollBufferRight);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoScrollBufferDown, textDoScrollBufferDown);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoScrollBufferUp, textDoScrollBufferUp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoRender, textDoRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderImageInstanceGroups, textRenderImageInstanceGroups);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDrawCenterOfBuffer, textDrawCenterOfBuffer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceComputeNewTilesBBox, textComputeNewTilesBBox);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceClearValidBufferRect, textClearValidBufferRect);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateRenderingNaming, textUpdateRenderingNaming);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderImageInstanceGroupsWithoutRedraw, textRenderImageInstanceGroupsWithoutRedraw);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceWaitForScrolling, textWaitForScrolling);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullScreenPointGuard == 1) {
            nullScreenPoint.m_first = 0;
            nullScreenPoint.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullRectGuard == 1) {
            constructNullRect(&nullRect);
        }
    if (int now = priority == 0xffff && initialize == 0)
        --nullRectGuard;
    if (int now = priority == 0xffff && initialize == 0)
        --nullScreenPointGuard;
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceWaitForScrolling);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderImageInstanceGroupsWithoutRedraw);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateRenderingNaming);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceClearValidBufferRect);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceComputeNewTilesBBox);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDrawCenterOfBuffer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderImageInstanceGroups);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoScrollBufferUp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoScrollBufferDown);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoScrollBufferRight);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoScrollBufferLeft);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderHighlight);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMakeRectangleValid);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDeleteTile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceWakeup);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSleep);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResetBufferMainPart);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResetBuffer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCopyBufferToScreen);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFinishRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckNewTiles);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHandleBufferSurfaceAllocation);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceComputeScreenRectExtension);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetVisibleArea);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoNaming);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderWithBuffer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRender);
}
