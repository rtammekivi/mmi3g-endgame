/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

class CParameterInfo;
class CRequestInfo;
class CResultInfo;
typedef void (*RequestHandler)();

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void parameterInfoInit(CParameterInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b720");
void resultInfoInit(CResultInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b6ec");
void constructNullRect(CGNullRect *rect) __asm__("FUN_080bbd60");
void resultInfoFini(CResultInfo *info) __asm__("FUN_0807b710");
void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceInit __asm__("d_09d8a364");
extern const char textInit[] __asm__("s_09a0c7fc");
extern const CHBTraceInfo traceRender __asm__("d_09d8a358");
extern const char textRender[] __asm__("s_09a0c828");
extern const CHBTraceInfo traceFinishRender __asm__("d_09d8a34c");
extern const char textFinishRender[] __asm__("s_09a0c858");
extern const CHBTraceInfo traceRenderTextures __asm__("d_09d8a340");
extern const char textRenderTextures[] __asm__("s_09a0c88c");
extern const CHBTraceInfo traceDoNaming __asm__("d_09d8a334");
extern const char textDoNaming[] __asm__("s_09a0c8c4");
extern const CHBTraceInfo traceUpdate __asm__("d_09d8a328");
extern const char textUpdate[] __asm__("s_09a0c8f4");
extern const CHBTraceInfo traceRenderMapWithTextures __asm__("d_09d8a31c");
extern const char textRenderMapWithTextures[] __asm__("s_09a0c924");
extern const CHBTraceInfo traceSetupStencil __asm__("d_09d8a310");
extern const char textSetupStencil[] __asm__("s_09a0c960");
extern const CHBTraceInfo traceRenderCityModel __asm__("d_09d8a304");
extern const char textRenderCityModel[] __asm__("s_09a0c994");
extern const CHBTraceInfo traceUpdateViewingFrustum __asm__("d_09d8a2f8");
extern const char textUpdateViewingFrustum[] __asm__("s_09a0c9cc");
extern const CHBTraceInfo traceRenderTexturedFaces __asm__("d_09d8a2ec");
extern const char textRenderTexturedFaces[] __asm__("s_09a0ca08");
extern const CHBTraceInfo traceCGTexRendererRender __asm__("d_09d8a2e0");
extern const char textCGTexRendererRender[] __asm__("s_09a0ca44");
extern CRequestInfo requestInfoMapViewer25DSetDbgFlags __asm__("d_09d8a2c4");
void handleMapViewer25DSetDbgFlags() __asm__("FUN_0930d828");
extern const char nameMapViewer25DSetDbgFlags[] __asm__("s_09a0ca80");
extern const char helpMapViewer25DSetDbgFlags[] __asm__("s_09a0ca9c");
extern CParameterInfo parameterInfoMapViewer25DSetDbgFlagsParam __asm__("d_09d8a2b4");
extern const char textParam[] __asm__("s_09a0cb6c");
extern CResultInfo resultInfoMapViewer25DSetDbgFlagsResult __asm__("d_09d8a2ac");
extern const char textResult[] __asm__("s_09a0cb74");
extern CRequestInfo requestInfoMapViewer25DSetDepthOffset __asm__("d_09d8a290");
void handleMapViewer25DSetDepthOffset() __asm__("FUN_0930d874");
extern const char nameMapViewer25DSetDepthOffset[] __asm__("s_09a0cb7c");
extern const char helpMapViewer25DSetDepthOffset[] __asm__("s_09a0cb9c");
extern CParameterInfo parameterInfoMapViewer25DSetDepthOffsetParam __asm__("d_09d8a280");
extern CResultInfo resultInfoMapViewer25DSetDepthOffsetResult __asm__("d_09d8a278");

void staticInitG25DRenderer(int initialize, int priority) __asm__("FUN_0931275c");

void staticInitG25DRenderer(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInit, textInit);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRender, textRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFinishRender, textFinishRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderTextures, textRenderTextures);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoNaming, textDoNaming);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdate, textUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderMapWithTextures, textRenderMapWithTextures);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetupStencil, textSetupStencil);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderCityModel, textRenderCityModel);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateViewingFrustum, textUpdateViewingFrustum);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderTexturedFaces, textRenderTexturedFaces);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGTexRendererRender, textCGTexRendererRender);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer25DSetDbgFlags, handleMapViewer25DSetDbgFlags, nameMapViewer25DSetDbgFlags, helpMapViewer25DSetDbgFlags);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer25DSetDbgFlagsParam, &requestInfoMapViewer25DSetDbgFlags, textParam, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer25DSetDbgFlagsResult, &requestInfoMapViewer25DSetDbgFlags, textResult, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer25DSetDepthOffset, handleMapViewer25DSetDepthOffset, nameMapViewer25DSetDepthOffset, helpMapViewer25DSetDepthOffset);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer25DSetDepthOffsetParam, &requestInfoMapViewer25DSetDepthOffset, textParam, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer25DSetDepthOffsetResult, &requestInfoMapViewer25DSetDepthOffset, textResult, 1);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullRectGuard == 1) {
            constructNullRect(&nullRect);
        }
    if (int now = priority == 0xffff && initialize == 0)
        --nullRectGuard;
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer25DSetDepthOffsetResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer25DSetDepthOffsetParam);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer25DSetDepthOffset);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer25DSetDbgFlagsResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer25DSetDbgFlagsParam);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer25DSetDbgFlags);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGTexRendererRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderTexturedFaces);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateViewingFrustum);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderCityModel);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetupStencil);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderMapWithTextures);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoNaming);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderTextures);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFinishRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInit);
}
