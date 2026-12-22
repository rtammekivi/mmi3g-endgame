/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

struct CGDistanceRange {
    void set(double minimum, double maximum)
    {
        m_minimum = minimum;
        m_maximum = maximum;
    }

    double m_minimum;
    double m_maximum;
};

class CGGlobeTexture;
class CParameterInfo;
class CRequestInfo;
class CResultInfo;
typedef void (*RequestHandler)();

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void parameterInfoInit(CParameterInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b720");
void resultInfoInit(CResultInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b6ec");
void constructGlobeTexture(CGGlobeTexture *texture) __asm__("FUN_092e8fb4");
void resultInfoFini(CResultInfo *info) __asm__("FUN_0807b710");
void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceCG3DRendererDoNaming __asm__("d_09d8a154");
extern const char textCG3DRendererDoNaming[] __asm__("s_09a0b2e0");
extern const CHBTraceInfo traceCG3DRendererDoRender __asm__("d_09d8a148");
extern const char textCG3DRendererDoRender[] __asm__("s_09a0b310");
extern const CHBTraceInfo traceCG3DRendererRender __asm__("d_09d8a13c");
extern const char textCG3DRendererRender[] __asm__("s_09a0b340");
extern const CHBTraceInfo traceCG3DRendererFinishRender __asm__("d_09d8a130");
extern const char textCG3DRendererFinishRender[] __asm__("s_09a0b36c");
extern const CHBTraceInfo traceCG3DRendererFillArrays __asm__("d_09d8a124");
extern const char textCG3DRendererFillArrays[] __asm__("s_09a0b3a0");
extern const CHBTraceInfo traceCG3DRendererMakeDrawArraysFromSoar __asm__("d_09d8a118");
extern const char textCG3DRendererMakeDrawArraysFromSoar[] __asm__("s_09a0b3d0");
extern const CHBTraceInfo traceCG3DRendererSwitchRenderToBuffer __asm__("d_09d8a10c");
extern const char textCG3DRendererSwitchRenderToBuffer[] __asm__("s_09a0b40c");
extern const CHBTraceInfo traceCG3DRendererInit __asm__("d_09d8a100");
extern const char textCG3DRendererInit[] __asm__("s_09a0b448");
extern const CHBTraceInfo traceCG3DRendererWakeup __asm__("d_09d8a0f4");
extern const char textCG3DRendererWakeup[] __asm__("s_09a0b474");
extern const CHBTraceInfo traceCG3DRendererDoChangeLineStyle __asm__("d_09d8a0e8");
extern const char textCG3DRendererDoChangeLineStyle[] __asm__("s_09a0b4a0");
extern const CHBTraceInfo traceCG3DRendererSleep __asm__("d_09d8a0dc");
extern const char textCG3DRendererSleep[] __asm__("s_09a0b4d8");
extern const CHBTraceInfo traceCG3DRendererCreateRenderTile3Ds __asm__("d_09d8a0d0");
extern const char textCG3DRendererCreateRenderTile3Ds[] __asm__("s_09a0b504");
extern const CHBTraceInfo traceCG3DRendererDialateAndFillArray __asm__("d_09d8a0c4");
extern const char textCG3DRendererDialateAndFillArray[] __asm__("s_09a0b540");
extern const CHBTraceInfo traceCG3DRendererDoTriangulation __asm__("d_09d8a0b8");
extern const char textCG3DRendererDoTriangulation[] __asm__("s_09a0b57c");
extern const CHBTraceInfo traceCG3DRendererSetViewType __asm__("d_09d8a0ac");
extern const char textCG3DRendererSetViewType[] __asm__("s_09a0b5b4");
extern const CHBTraceInfo traceCG3DRendererGetGrid __asm__("d_09d8a0a0");
extern const char textCG3DRendererGetGrid[] __asm__("s_09a0b5e8");
extern const CHBTraceInfo traceCG3DRendererAllocGraphicMem __asm__("d_09d8a094");
extern const char textCG3DRendererAllocGraphicMem[] __asm__("s_09a0b618");
extern const CHBTraceInfo traceCG3DRendererFreeGraphicMem __asm__("d_09d8a088");
extern const char textCG3DRendererFreeGraphicMem[] __asm__("s_09a0b650");
extern const CHBTraceInfo traceCG3DRendererCreatePBufferSurface __asm__("d_09d8a07c");
extern const char textCG3DRendererCreatePBufferSurface[] __asm__("s_09a0b684");
extern const CHBTraceInfo traceCG3DRendererSetupProjection __asm__("d_09d8a070");
extern const char textCG3DRendererSetupProjection[] __asm__("s_09a0b6c0");
extern const CHBTraceInfo traceCG3DRendererSetupLightPosition __asm__("d_09d8a064");
extern const char textCG3DRendererSetupLightPosition[] __asm__("s_09a0b6f8");
extern const CHBTraceInfo traceCG3DRendererDrawTerrain __asm__("d_09d8a058");
extern const char textCG3DRendererDrawTerrain[] __asm__("s_09a0b730");
extern const CHBTraceInfo traceCG3DRendererTriangulateTerrain __asm__("d_09d8a04c");
extern const char textCG3DRendererTriangulateTerrain[] __asm__("s_09a0b764");
extern const CHBTraceInfo traceCG3DRendererCheckDialationForVisibility __asm__("d_09d8a040");
extern const char textCG3DRendererCheckDialationForVisibility[] __asm__("s_09a0b79c");
extern const CHBTraceInfo traceCG3DRendererGetLevelInContainer __asm__("d_09d8a034");
extern const char textCG3DRendererGetLevelInContainer[] __asm__("s_09a0b7e0");
extern const CHBTraceInfo traceCG3DRendererDeleteTile __asm__("d_09d8a028");
extern const char textCG3DRendererDeleteTile[] __asm__("s_09a0b81c");
extern const CHBTraceInfo traceCG3DRendererGetVisibleArea __asm__("d_09d8a01c");
extern const char textCG3DRendererGetVisibleArea[] __asm__("s_09a0b84c");
extern const CHBTraceInfo traceCG3DRendererGetHeightOffset __asm__("d_09d8a010");
extern const char textCG3DRendererGetHeightOffset[] __asm__("s_09a0b880");
extern const CHBTraceInfo traceCG3DRendererCalculateFrustum __asm__("d_09d8a004");
extern const char textCG3DRendererCalculateFrustum[] __asm__("s_09a0b8b8");
extern const CHBTraceInfo traceCG3DRendererDrawTexturedFaces __asm__("d_09d89ff8");
extern const char textCG3DRendererDrawTexturedFaces[] __asm__("s_09a0b8f0");
extern const CHBTraceInfo traceCG3DRendererGetScaleToLoadData __asm__("d_09d89fec");
extern const char textCG3DRendererGetScaleToLoadData[] __asm__("s_09a0b928");
extern const CHBTraceInfo traceCG3DRendererGetHeightXACm __asm__("d_09d89fe0");
extern const char textCG3DRendererGetHeightXACm[] __asm__("s_09a0b960");
extern const CHBTraceInfo traceCG3DRendererCancelRendering __asm__("d_09d89fd4");
extern const char textCG3DRendererCancelRendering[] __asm__("s_09a0b994");
extern const CHBTraceInfo traceCG3DRendererInitTerrain __asm__("d_09d89fc8");
extern const char textCG3DRendererInitTerrain[] __asm__("s_09a0b9cc");
extern const CHBTraceInfo traceCG3DRendererMakeDummyDrawArrays __asm__("d_09d89fbc");
extern const char textCG3DRendererMakeDummyDrawArrays[] __asm__("s_09a0ba00");
extern const CHBTraceInfo traceCG3DRendererSetupFog __asm__("d_09d89fb0");
extern const char textCG3DRendererSetupFog[] __asm__("s_09a0ba3c");
extern const CHBTraceInfo traceCG3DRendererDisableFog __asm__("d_09d89fa4");
extern const char textCG3DRendererDisableFog[] __asm__("s_09a0ba6c");
extern const CHBTraceInfo traceCG3DRendererEnableFog __asm__("d_09d89f98");
extern const char textCG3DRendererEnableFog[] __asm__("s_09a0ba9c");
extern const CHBTraceInfo traceCG3DRendererCalculateHeightOffsetScale __asm__("d_09d89f8c");
extern const char textCG3DRendererCalculateHeightOffsetScale[] __asm__("s_09a0bacc");
extern const CHBTraceInfo traceCG3DRendererMakeNaming __asm__("d_09d89f80");
extern const char textCG3DRendererMakeNaming[] __asm__("s_09a0bb0c");
extern const CHBTraceInfo traceCG3DRendererContinueNaming __asm__("d_09d89f74");
extern const char textCG3DRendererContinueNaming[] __asm__("s_09a0bb3c");
extern CGDistanceRange viewDistance __asm__("d_09d89d50");
extern CRequestInfo requestInfoMapViewer3DSetDbgFlags __asm__("d_09d89f58");
void handleMapViewer3DSetDbgFlags() __asm__("FUN_092f6ed4");
extern const char nameMapViewer3DSetDbgFlags[] __asm__("s_09a0bb70");
extern const char helpMapViewer3DSetDbgFlags[] __asm__("s_09a0bb8c");
extern CParameterInfo parameterInfoMapViewer3DSetDbgFlagsParam __asm__("d_09d89f48");
extern const char textParam[] __asm__("s_09a0bc64");
extern CResultInfo resultInfoMapViewer3DSetDbgFlagsResult __asm__("d_09d89f40");
extern const char textResult[] __asm__("s_09a0bc6c");
extern CRequestInfo requestInfoMapViewer3DSetDepthOffset __asm__("d_09d89f24");
void handleMapViewer3DSetDepthOffset() __asm__("FUN_092f6f20");
extern const char nameMapViewer3DSetDepthOffset[] __asm__("s_09a0bc74");
extern const char helpMapViewer3DSetDepthOffset[] __asm__("s_09a0bc90");
extern CParameterInfo parameterInfoMapViewer3DSetDepthOffsetParam __asm__("d_09d89f14");
extern CResultInfo resultInfoMapViewer3DSetDepthOffsetResult __asm__("d_09d89f0c");
extern CRequestInfo requestInfoMapViewer3DSetHeightScaleParams __asm__("d_09d89ef0");
void handleMapViewer3DSetHeightScaleParams() __asm__("FUN_092f6f6c");
extern const char nameMapViewer3DSetHeightScaleParams[] __asm__("s_09a0bc94");
extern const char helpMapViewer3DSetHeightScaleParams[] __asm__("s_09a0bcb8");
extern CParameterInfo parameterInfoMapViewer3DSetHeightScaleParamsA __asm__("d_09d89ee0");
extern const char textA[] __asm__("s_09a0bce0");
extern CParameterInfo parameterInfoMapViewer3DSetHeightScaleParamsB __asm__("d_09d89ed0");
extern const char textB[] __asm__("s_09a0bce4");
extern CResultInfo resultInfoMapViewer3DSetHeightScaleParamsOldA __asm__("d_09d89ec8");
extern const char textOldA[] __asm__("s_09a0bce8");
extern CResultInfo resultInfoMapViewer3DSetHeightScaleParamsOldB __asm__("d_09d89ec0");
extern const char textOldB[] __asm__("s_09a0bcf0");
extern CRequestInfo requestInfoMapViewer3DSetTerrainShrinkParams __asm__("d_09d89ea4");
void handleMapViewer3DSetTerrainShrinkParams() __asm__("FUN_092f7038");
extern const char nameMapViewer3DSetTerrainShrinkParams[] __asm__("s_09a0bcf8");
extern const char helpMapViewer3DSetTerrainShrinkParams[] __asm__("s_09a0bd1c");
extern CParameterInfo parameterInfoMapViewer3DSetTerrainShrinkParamsTerShrink __asm__("d_09d89e94");
extern const char textTerShrink[] __asm__("s_09a0bd54");
extern CParameterInfo parameterInfoMapViewer3DSetTerrainShrinkParamsTerRaise __asm__("d_09d89e84");
extern const char textTerRaise[] __asm__("s_09a0bd60");
extern CParameterInfo parameterInfoMapViewer3DSetTerrainShrinkParamsTerStep __asm__("d_09d89e74");
extern const char textTerStep[] __asm__("s_09a0bd6c");
extern CResultInfo resultInfoMapViewer3DSetTerrainShrinkParamsOldShrink __asm__("d_09d89e6c");
extern const char textOldShrink[] __asm__("s_09a0bd74");
extern CResultInfo resultInfoMapViewer3DSetTerrainShrinkParamsOldRaise __asm__("d_09d89e64");
extern const char textOldRaise[] __asm__("s_09a0bd80");
extern CResultInfo resultInfoMapViewer3DSetTerrainShrinkParamsOldStep __asm__("d_09d89e5c");
extern const char textOldStep[] __asm__("s_09a0bd8c");
extern CRequestInfo requestInfoMapViewer3DSetLightSrcDir __asm__("d_09d89e40");
void handleMapViewer3DSetLightSrcDir() __asm__("FUN_092f7140");
extern const char nameMapViewer3DSetLightSrcDir[] __asm__("s_09a0bd94");
extern const char helpMapViewer3DSetLightSrcDir[] __asm__("s_09a0bdb0");
extern CParameterInfo parameterInfoMapViewer3DSetLightSrcDirX __asm__("d_09d89e30");
extern const char textX[] __asm__("s_09a0bdd4");
extern CParameterInfo parameterInfoMapViewer3DSetLightSrcDirY __asm__("d_09d89e20");
extern const char textY[] __asm__("s_09a0bdd8");
extern CParameterInfo parameterInfoMapViewer3DSetLightSrcDirZ __asm__("d_09d89e10");
extern const char textZ[] __asm__("s_09a0bddc");
extern CResultInfo resultInfoMapViewer3DSetLightSrcDirOldX __asm__("d_09d89e08");
extern const char textOldX[] __asm__("s_09a0bde0");
extern CResultInfo resultInfoMapViewer3DSetLightSrcDirOldY __asm__("d_09d89e00");
extern const char textOldY[] __asm__("s_09a0bde8");
extern CResultInfo resultInfoMapViewer3DSetLightSrcDirOldZ __asm__("d_09d89df8");
extern const char textOldZ[] __asm__("s_09a0bdf0");
extern CRequestInfo requestInfoMapViewer3DSetLightParams __asm__("d_09d89ddc");
void handleMapViewer3DSetLightParams() __asm__("FUN_092f71e4");
extern const char nameMapViewer3DSetLightParams[] __asm__("s_09a0bdf8");
extern const char helpMapViewer3DSetLightParams[] __asm__("s_09a0be14");
extern CParameterInfo parameterInfoMapViewer3DSetLightParamsDiffuse __asm__("d_09d89dcc");
extern const char textDiffuse[] __asm__("s_09a0be40");
extern CParameterInfo parameterInfoMapViewer3DSetLightParamsAmbient __asm__("d_09d89dbc");
extern const char textAmbient[] __asm__("s_09a0be48");
extern CResultInfo resultInfoMapViewer3DSetLightParamsOldDiffuse __asm__("d_09d89db4");
extern const char textOldDiffuse[] __asm__("s_09a0be50");
extern CResultInfo resultInfoMapViewer3DSetLightParamsOldAmbient __asm__("d_09d89dac");
extern const char textOldAmbient[] __asm__("s_09a0be5c");
extern CRequestInfo requestInfoMapViewer3DSetHeightOffsetScale __asm__("d_09d89d90");
void handleMapViewer3DSetHeightOffsetScale() __asm__("FUN_092f72a8");
extern const char nameMapViewer3DSetHeightOffsetScale[] __asm__("s_09a0be68");
extern const char helpMapViewer3DSetHeightOffsetScale[] __asm__("s_09a0be8c");
extern CParameterInfo parameterInfoMapViewer3DSetHeightOffsetScaleEnable __asm__("d_09d89d80");
extern const char textEnable[] __asm__("s_09a0beb4");
extern CParameterInfo parameterInfoMapViewer3DSetHeightOffsetScaleValue __asm__("d_09d89d70");
extern const char textValue[] __asm__("s_09a0bebc");
extern CResultInfo resultInfoMapViewer3DSetHeightOffsetScaleOldEnable __asm__("d_09d89d68");
extern const char textOldEnable[] __asm__("s_09a0bec4");
extern CResultInfo resultInfoMapViewer3DSetHeightOffsetScaleOldValue __asm__("d_09d89d60");
extern const char textOldValue[] __asm__("s_09a0bed0");
extern long long globeTextureCount __asm__("d_09d89a90");
extern CGGlobeTexture globeTexture __asm__("d_09d89ab0");

void staticInit3DRenderer(int initialize, int priority) __asm__("FUN_09305ff4");

void staticInit3DRenderer(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererDoNaming, textCG3DRendererDoNaming);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererDoRender, textCG3DRendererDoRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererRender, textCG3DRendererRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererFinishRender, textCG3DRendererFinishRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererFillArrays, textCG3DRendererFillArrays);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererMakeDrawArraysFromSoar, textCG3DRendererMakeDrawArraysFromSoar);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererSwitchRenderToBuffer, textCG3DRendererSwitchRenderToBuffer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererInit, textCG3DRendererInit);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererWakeup, textCG3DRendererWakeup);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererDoChangeLineStyle, textCG3DRendererDoChangeLineStyle);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererSleep, textCG3DRendererSleep);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererCreateRenderTile3Ds, textCG3DRendererCreateRenderTile3Ds);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererDialateAndFillArray, textCG3DRendererDialateAndFillArray);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererDoTriangulation, textCG3DRendererDoTriangulation);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererSetViewType, textCG3DRendererSetViewType);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererGetGrid, textCG3DRendererGetGrid);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererAllocGraphicMem, textCG3DRendererAllocGraphicMem);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererFreeGraphicMem, textCG3DRendererFreeGraphicMem);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererCreatePBufferSurface, textCG3DRendererCreatePBufferSurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererSetupProjection, textCG3DRendererSetupProjection);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererSetupLightPosition, textCG3DRendererSetupLightPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererDrawTerrain, textCG3DRendererDrawTerrain);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererTriangulateTerrain, textCG3DRendererTriangulateTerrain);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererCheckDialationForVisibility, textCG3DRendererCheckDialationForVisibility);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererGetLevelInContainer, textCG3DRendererGetLevelInContainer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererDeleteTile, textCG3DRendererDeleteTile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererGetVisibleArea, textCG3DRendererGetVisibleArea);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererGetHeightOffset, textCG3DRendererGetHeightOffset);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererCalculateFrustum, textCG3DRendererCalculateFrustum);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererDrawTexturedFaces, textCG3DRendererDrawTexturedFaces);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererGetScaleToLoadData, textCG3DRendererGetScaleToLoadData);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererGetHeightXACm, textCG3DRendererGetHeightXACm);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererCancelRendering, textCG3DRendererCancelRendering);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererInitTerrain, textCG3DRendererInitTerrain);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererMakeDummyDrawArrays, textCG3DRendererMakeDummyDrawArrays);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererSetupFog, textCG3DRendererSetupFog);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererDisableFog, textCG3DRendererDisableFog);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererEnableFog, textCG3DRendererEnableFog);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererCalculateHeightOffsetScale, textCG3DRendererCalculateHeightOffsetScale);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererMakeNaming, textCG3DRendererMakeNaming);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCG3DRendererContinueNaming, textCG3DRendererContinueNaming);
    if (int now = priority == 0xffff && initialize == 1)
        viewDistance.set(0.0, 900000000.0);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer3DSetDbgFlags, handleMapViewer3DSetDbgFlags, nameMapViewer3DSetDbgFlags, helpMapViewer3DSetDbgFlags);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetDbgFlagsParam, &requestInfoMapViewer3DSetDbgFlags, textParam, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetDbgFlagsResult, &requestInfoMapViewer3DSetDbgFlags, textResult, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer3DSetDepthOffset, handleMapViewer3DSetDepthOffset, nameMapViewer3DSetDepthOffset, helpMapViewer3DSetDepthOffset);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetDepthOffsetParam, &requestInfoMapViewer3DSetDepthOffset, textParam, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetDepthOffsetResult, &requestInfoMapViewer3DSetDepthOffset, textResult, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer3DSetHeightScaleParams, handleMapViewer3DSetHeightScaleParams, nameMapViewer3DSetHeightScaleParams, helpMapViewer3DSetHeightScaleParams);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetHeightScaleParamsA, &requestInfoMapViewer3DSetHeightScaleParams, textA, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetHeightScaleParamsB, &requestInfoMapViewer3DSetHeightScaleParams, textB, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetHeightScaleParamsOldA, &requestInfoMapViewer3DSetHeightScaleParams, textOldA, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetHeightScaleParamsOldB, &requestInfoMapViewer3DSetHeightScaleParams, textOldB, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer3DSetTerrainShrinkParams, handleMapViewer3DSetTerrainShrinkParams, nameMapViewer3DSetTerrainShrinkParams, helpMapViewer3DSetTerrainShrinkParams);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetTerrainShrinkParamsTerShrink, &requestInfoMapViewer3DSetTerrainShrinkParams, textTerShrink, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetTerrainShrinkParamsTerRaise, &requestInfoMapViewer3DSetTerrainShrinkParams, textTerRaise, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetTerrainShrinkParamsTerStep, &requestInfoMapViewer3DSetTerrainShrinkParams, textTerStep, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetTerrainShrinkParamsOldShrink, &requestInfoMapViewer3DSetTerrainShrinkParams, textOldShrink, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetTerrainShrinkParamsOldRaise, &requestInfoMapViewer3DSetTerrainShrinkParams, textOldRaise, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetTerrainShrinkParamsOldStep, &requestInfoMapViewer3DSetTerrainShrinkParams, textOldStep, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer3DSetLightSrcDir, handleMapViewer3DSetLightSrcDir, nameMapViewer3DSetLightSrcDir, helpMapViewer3DSetLightSrcDir);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetLightSrcDirX, &requestInfoMapViewer3DSetLightSrcDir, textX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetLightSrcDirY, &requestInfoMapViewer3DSetLightSrcDir, textY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetLightSrcDirZ, &requestInfoMapViewer3DSetLightSrcDir, textZ, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetLightSrcDirOldX, &requestInfoMapViewer3DSetLightSrcDir, textOldX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetLightSrcDirOldY, &requestInfoMapViewer3DSetLightSrcDir, textOldY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetLightSrcDirOldZ, &requestInfoMapViewer3DSetLightSrcDir, textOldZ, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer3DSetLightParams, handleMapViewer3DSetLightParams, nameMapViewer3DSetLightParams, helpMapViewer3DSetLightParams);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetLightParamsDiffuse, &requestInfoMapViewer3DSetLightParams, textDiffuse, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetLightParamsAmbient, &requestInfoMapViewer3DSetLightParams, textAmbient, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetLightParamsOldDiffuse, &requestInfoMapViewer3DSetLightParams, textOldDiffuse, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetLightParamsOldAmbient, &requestInfoMapViewer3DSetLightParams, textOldAmbient, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer3DSetHeightOffsetScale, handleMapViewer3DSetHeightOffsetScale, nameMapViewer3DSetHeightOffsetScale, helpMapViewer3DSetHeightOffsetScale);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetHeightOffsetScaleEnable, &requestInfoMapViewer3DSetHeightOffsetScale, textEnable, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3DSetHeightOffsetScaleValue, &requestInfoMapViewer3DSetHeightOffsetScale, textValue, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetHeightOffsetScaleOldEnable, &requestInfoMapViewer3DSetHeightOffsetScale, textOldEnable, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3DSetHeightOffsetScaleOldValue, &requestInfoMapViewer3DSetHeightOffsetScale, textOldValue, 1);
    if (int now = priority == 0xffff && initialize == 1)
        if (++globeTextureCount == 1) {
            constructGlobeTexture(&globeTexture);
        }
    if (int now = priority == 0xffff && initialize == 0)
        --globeTextureCount;
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetHeightOffsetScaleOldValue);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetHeightOffsetScaleOldEnable);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetHeightOffsetScaleValue);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetHeightOffsetScaleEnable);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer3DSetHeightOffsetScale);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetLightParamsOldAmbient);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetLightParamsOldDiffuse);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetLightParamsAmbient);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetLightParamsDiffuse);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer3DSetLightParams);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetLightSrcDirOldZ);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetLightSrcDirOldY);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetLightSrcDirOldX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetLightSrcDirZ);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetLightSrcDirY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetLightSrcDirX);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer3DSetLightSrcDir);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetTerrainShrinkParamsOldStep);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetTerrainShrinkParamsOldRaise);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetTerrainShrinkParamsOldShrink);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetTerrainShrinkParamsTerStep);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetTerrainShrinkParamsTerRaise);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetTerrainShrinkParamsTerShrink);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer3DSetTerrainShrinkParams);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetHeightScaleParamsOldB);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetHeightScaleParamsOldA);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetHeightScaleParamsB);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetHeightScaleParamsA);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer3DSetHeightScaleParams);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetDepthOffsetResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetDepthOffsetParam);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer3DSetDepthOffset);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3DSetDbgFlagsResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3DSetDbgFlagsParam);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer3DSetDbgFlags);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererContinueNaming);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererMakeNaming);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererCalculateHeightOffsetScale);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererEnableFog);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererDisableFog);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererSetupFog);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererMakeDummyDrawArrays);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererInitTerrain);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererCancelRendering);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererGetHeightXACm);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererGetScaleToLoadData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererDrawTexturedFaces);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererCalculateFrustum);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererGetHeightOffset);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererGetVisibleArea);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererDeleteTile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererGetLevelInContainer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererCheckDialationForVisibility);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererTriangulateTerrain);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererDrawTerrain);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererSetupLightPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererSetupProjection);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererCreatePBufferSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererFreeGraphicMem);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererAllocGraphicMem);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererGetGrid);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererSetViewType);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererDoTriangulation);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererDialateAndFillArray);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererCreateRenderTile3Ds);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererSleep);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererDoChangeLineStyle);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererWakeup);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererInit);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererSwitchRenderToBuffer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererMakeDrawArraysFromSoar);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererFillArrays);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererFinishRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererDoRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCG3DRendererDoNaming);
}
