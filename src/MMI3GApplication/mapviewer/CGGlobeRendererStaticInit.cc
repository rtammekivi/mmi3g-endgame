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

extern const CHBTraceInfo traceCGGlobeRendererDoNaming __asm__("d_09d89cdc");
extern const char textCGGlobeRendererDoNaming[] __asm__("s_09a098bc");
extern const CHBTraceInfo traceCGGlobeRendererDoRender __asm__("d_09d89cd0");
extern const char textCGGlobeRendererDoRender[] __asm__("s_09a098f0");
extern const CHBTraceInfo traceCGGlobeRendererRender __asm__("d_09d89cc4");
extern const char textCGGlobeRendererRender[] __asm__("s_09a09924");
extern const CHBTraceInfo traceCGGlobeRendererFinishRender __asm__("d_09d89cb8");
extern const char textCGGlobeRendererFinishRender[] __asm__("s_09a09954");
extern const CHBTraceInfo traceCGGlobeRendererMakeDrawArraysFromSoar __asm__("d_09d89cac");
extern const char textCGGlobeRendererMakeDrawArraysFromSoar[] __asm__("s_09a0998c");
extern const CHBTraceInfo traceCGGlobeRendererSwitchRenderToBuffer __asm__("d_09d89ca0");
extern const char textCGGlobeRendererSwitchRenderToBuffer[] __asm__("s_09a099cc");
extern const CHBTraceInfo traceCGGlobeRendererInit __asm__("d_09d89c94");
extern const char textCGGlobeRendererInit[] __asm__("s_09a09a0c");
extern const CHBTraceInfo traceCGGlobeRendererWakeup __asm__("d_09d89c88");
extern const char textCGGlobeRendererWakeup[] __asm__("s_09a09a3c");
extern const CHBTraceInfo traceCGGlobeRendererSwitchRenderToScreen __asm__("d_09d89c7c");
extern const char textCGGlobeRendererSwitchRenderToScreen[] __asm__("s_09a09a6c");
extern const CHBTraceInfo traceCGGlobeRendererDoChangeLineStyle __asm__("d_09d89c70");
extern const char textCGGlobeRendererDoChangeLineStyle[] __asm__("s_09a09aac");
extern const CHBTraceInfo traceCGGlobeRendererSleep __asm__("d_09d89c64");
extern const char textCGGlobeRendererSleep[] __asm__("s_09a09ae8");
extern const CHBTraceInfo traceCGGlobeRendererCreateRenderTile3Ds __asm__("d_09d89c58");
extern const char textCGGlobeRendererCreateRenderTile3Ds[] __asm__("s_09a09b18");
extern const CHBTraceInfo traceCGGlobeRendererDoTriangulation __asm__("d_09d89c4c");
extern const char textCGGlobeRendererDoTriangulation[] __asm__("s_09a09b54");
extern const CHBTraceInfo traceCGGlobeRendererSetViewType __asm__("d_09d89c40");
extern const char textCGGlobeRendererSetViewType[] __asm__("s_09a09b8c");
extern const CHBTraceInfo traceCGGlobeRendererGetGrid __asm__("d_09d89c34");
extern const char textCGGlobeRendererGetGrid[] __asm__("s_09a09bc0");
extern CGDistanceRange viewDistance __asm__("d_09d89a98");
extern CRequestInfo requestInfoMapViewer3GSetDbgFlags __asm__("d_09d89c18");
void handleMapViewer3GSetDbgFlags() __asm__("FUN_092e2260");
extern const char nameMapViewer3GSetDbgFlags[] __asm__("s_09a09bf0");
extern const char helpMapViewer3GSetDbgFlags[] __asm__("s_09a09c0c");
extern CParameterInfo parameterInfoMapViewer3GSetDbgFlagsParam __asm__("d_09d89c08");
extern const char textParam[] __asm__("s_09a09ccc");
extern CResultInfo resultInfoMapViewer3GSetDbgFlagsResult __asm__("d_09d89c00");
extern const char textResult[] __asm__("s_09a09cd4");
extern CRequestInfo requestInfoMapViewer3GSetHeightScaleParams __asm__("d_09d89be4");
void handleMapViewer3GSetHeightScaleParams() __asm__("FUN_092e22ac");
extern const char nameMapViewer3GSetHeightScaleParams[] __asm__("s_09a09cdc");
extern const char helpMapViewer3GSetHeightScaleParams[] __asm__("s_09a09d00");
extern CParameterInfo parameterInfoMapViewer3GSetHeightScaleParamsA __asm__("d_09d89bd4");
extern const char textA[] __asm__("s_09a09d28");
extern CParameterInfo parameterInfoMapViewer3GSetHeightScaleParamsB __asm__("d_09d89bc4");
extern const char textB[] __asm__("s_09a09d2c");
extern CResultInfo resultInfoMapViewer3GSetHeightScaleParamsOldA __asm__("d_09d89bbc");
extern const char textOldA[] __asm__("s_09a09d30");
extern CResultInfo resultInfoMapViewer3GSetHeightScaleParamsOldB __asm__("d_09d89bb4");
extern const char textOldB[] __asm__("s_09a09d38");
extern CRequestInfo requestInfoMapViewer3GSetMipmapOffset __asm__("d_09d89b98");
void handleMapViewer3GSetMipmapOffset() __asm__("FUN_092e2378");
extern const char nameMapViewer3GSetMipmapOffset[] __asm__("s_09a09d40");
extern const char helpMapViewer3GSetMipmapOffset[] __asm__("s_09a09d60");
extern CParameterInfo parameterInfoMapViewer3GSetMipmapOffsetA __asm__("d_09d89b88");
extern CResultInfo resultInfoMapViewer3GSetMipmapOffsetOldA __asm__("d_09d89b80");
extern CRequestInfo requestInfoMapViewer3GSetLightSrcDir __asm__("d_09d89b64");
void handleMapViewer3GSetLightSrcDir() __asm__("FUN_092e23fc");
extern const char nameMapViewer3GSetLightSrcDir[] __asm__("s_09a09d70");
extern const char helpMapViewer3GSetLightSrcDir[] __asm__("s_09a09d8c");
extern CParameterInfo parameterInfoMapViewer3GSetLightSrcDirX __asm__("d_09d89b54");
extern const char textX[] __asm__("s_09a09db0");
extern CParameterInfo parameterInfoMapViewer3GSetLightSrcDirY __asm__("d_09d89b44");
extern const char textY[] __asm__("s_09a09db4");
extern CParameterInfo parameterInfoMapViewer3GSetLightSrcDirZ __asm__("d_09d89b34");
extern const char textZ[] __asm__("s_09a09db8");
extern CResultInfo resultInfoMapViewer3GSetLightSrcDirOldX __asm__("d_09d89b2c");
extern const char textOldX[] __asm__("s_09a09dbc");
extern CResultInfo resultInfoMapViewer3GSetLightSrcDirOldY __asm__("d_09d89b24");
extern const char textOldY[] __asm__("s_09a09dc4");
extern CResultInfo resultInfoMapViewer3GSetLightSrcDirOldZ __asm__("d_09d89b1c");
extern const char textOldZ[] __asm__("s_09a09dcc");
extern CRequestInfo requestInfoMapViewer3GSetLightParams __asm__("d_09d89b00");
void handleMapViewer3GSetLightParams() __asm__("FUN_092e24a0");
extern const char nameMapViewer3GSetLightParams[] __asm__("s_09a09dd4");
extern const char helpMapViewer3GSetLightParams[] __asm__("s_09a09df0");
extern CParameterInfo parameterInfoMapViewer3GSetLightParamsDiffuse __asm__("d_09d89af0");
extern const char textDiffuse[] __asm__("s_09a09e1c");
extern CParameterInfo parameterInfoMapViewer3GSetLightParamsAmbient __asm__("d_09d89ae0");
extern const char textAmbient[] __asm__("s_09a09e24");
extern CResultInfo resultInfoMapViewer3GSetLightParamsOldDiffuse __asm__("d_09d89ad8");
extern const char textOldDiffuse[] __asm__("s_09a09e2c");
extern CResultInfo resultInfoMapViewer3GSetLightParamsOldAmbient __asm__("d_09d89ad0");
extern const char textOldAmbient[] __asm__("s_09a09e38");
extern long long globeTextureCount __asm__("d_09d89a90");
extern CGGlobeTexture globeTexture __asm__("d_09d89ab0");

void staticInitGlobeRenderer(int initialize, int priority) __asm__("FUN_092ec3ec");

void staticInitGlobeRenderer(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererDoNaming, textCGGlobeRendererDoNaming);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererDoRender, textCGGlobeRendererDoRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererRender, textCGGlobeRendererRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererFinishRender, textCGGlobeRendererFinishRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererMakeDrawArraysFromSoar, textCGGlobeRendererMakeDrawArraysFromSoar);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererSwitchRenderToBuffer, textCGGlobeRendererSwitchRenderToBuffer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererInit, textCGGlobeRendererInit);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererWakeup, textCGGlobeRendererWakeup);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererSwitchRenderToScreen, textCGGlobeRendererSwitchRenderToScreen);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererDoChangeLineStyle, textCGGlobeRendererDoChangeLineStyle);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererSleep, textCGGlobeRendererSleep);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererCreateRenderTile3Ds, textCGGlobeRendererCreateRenderTile3Ds);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererDoTriangulation, textCGGlobeRendererDoTriangulation);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererSetViewType, textCGGlobeRendererSetViewType);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobeRendererGetGrid, textCGGlobeRendererGetGrid);
    if (int now = priority == 0xffff && initialize == 1)
        viewDistance.set(0.0, 900000000.0);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer3GSetDbgFlags, handleMapViewer3GSetDbgFlags, nameMapViewer3GSetDbgFlags, helpMapViewer3GSetDbgFlags);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3GSetDbgFlagsParam, &requestInfoMapViewer3GSetDbgFlags, textParam, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3GSetDbgFlagsResult, &requestInfoMapViewer3GSetDbgFlags, textResult, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer3GSetHeightScaleParams, handleMapViewer3GSetHeightScaleParams, nameMapViewer3GSetHeightScaleParams, helpMapViewer3GSetHeightScaleParams);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3GSetHeightScaleParamsA, &requestInfoMapViewer3GSetHeightScaleParams, textA, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3GSetHeightScaleParamsB, &requestInfoMapViewer3GSetHeightScaleParams, textB, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3GSetHeightScaleParamsOldA, &requestInfoMapViewer3GSetHeightScaleParams, textOldA, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3GSetHeightScaleParamsOldB, &requestInfoMapViewer3GSetHeightScaleParams, textOldB, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer3GSetMipmapOffset, handleMapViewer3GSetMipmapOffset, nameMapViewer3GSetMipmapOffset, helpMapViewer3GSetMipmapOffset);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3GSetMipmapOffsetA, &requestInfoMapViewer3GSetMipmapOffset, textA, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3GSetMipmapOffsetOldA, &requestInfoMapViewer3GSetMipmapOffset, textOldA, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer3GSetLightSrcDir, handleMapViewer3GSetLightSrcDir, nameMapViewer3GSetLightSrcDir, helpMapViewer3GSetLightSrcDir);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3GSetLightSrcDirX, &requestInfoMapViewer3GSetLightSrcDir, textX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3GSetLightSrcDirY, &requestInfoMapViewer3GSetLightSrcDir, textY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3GSetLightSrcDirZ, &requestInfoMapViewer3GSetLightSrcDir, textZ, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3GSetLightSrcDirOldX, &requestInfoMapViewer3GSetLightSrcDir, textOldX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3GSetLightSrcDirOldY, &requestInfoMapViewer3GSetLightSrcDir, textOldY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3GSetLightSrcDirOldZ, &requestInfoMapViewer3GSetLightSrcDir, textOldZ, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer3GSetLightParams, handleMapViewer3GSetLightParams, nameMapViewer3GSetLightParams, helpMapViewer3GSetLightParams);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3GSetLightParamsDiffuse, &requestInfoMapViewer3GSetLightParams, textDiffuse, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer3GSetLightParamsAmbient, &requestInfoMapViewer3GSetLightParams, textAmbient, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3GSetLightParamsOldDiffuse, &requestInfoMapViewer3GSetLightParams, textOldDiffuse, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer3GSetLightParamsOldAmbient, &requestInfoMapViewer3GSetLightParams, textOldAmbient, 1);
    if (int now = priority == 0xffff && initialize == 1)
        if (++globeTextureCount == 1) {
            constructGlobeTexture(&globeTexture);
        }
    if (int now = priority == 0xffff && initialize == 0)
        --globeTextureCount;
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3GSetLightParamsOldAmbient);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3GSetLightParamsOldDiffuse);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3GSetLightParamsAmbient);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3GSetLightParamsDiffuse);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer3GSetLightParams);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3GSetLightSrcDirOldZ);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3GSetLightSrcDirOldY);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3GSetLightSrcDirOldX);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3GSetLightSrcDirZ);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3GSetLightSrcDirY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3GSetLightSrcDirX);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer3GSetLightSrcDir);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3GSetMipmapOffsetOldA);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3GSetMipmapOffsetA);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer3GSetMipmapOffset);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3GSetHeightScaleParamsOldB);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3GSetHeightScaleParamsOldA);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3GSetHeightScaleParamsB);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3GSetHeightScaleParamsA);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer3GSetHeightScaleParams);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer3GSetDbgFlagsResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer3GSetDbgFlagsParam);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer3GSetDbgFlags);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererGetGrid);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererSetViewType);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererDoTriangulation);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererCreateRenderTile3Ds);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererSleep);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererDoChangeLineStyle);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererSwitchRenderToScreen);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererWakeup);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererInit);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererSwitchRenderToBuffer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererMakeDrawArraysFromSoar);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererFinishRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererDoRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobeRendererDoNaming);
}
