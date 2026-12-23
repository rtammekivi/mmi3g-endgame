/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */

class CParameterInfo;
class CRequestInfo;
class CResultInfo;

void requestArgument(const CRequestInfo *request, const CParameterInfo *parameter, int *value) __asm__("FUN_0807c07c");
void setRequestResult(const CRequestInfo *request, const CResultInfo *result, int value) __asm__("FUN_0807c330");

extern CRequestInfo requestInfoMapViewer3DSetHeightScaleParams __asm__("d_09d89ef0");
extern CParameterInfo parameterInfoMapViewer3DSetHeightScaleParamsA __asm__("d_09d89ee0");
extern CParameterInfo parameterInfoMapViewer3DSetHeightScaleParamsB __asm__("d_09d89ed0");
extern CResultInfo resultInfoMapViewer3DSetHeightScaleParamsOldA __asm__("d_09d89ec8");
extern CResultInfo resultInfoMapViewer3DSetHeightScaleParamsOldB __asm__("d_09d89ec0");
extern CRequestInfo requestInfoMapViewer3DSetTerrainShrinkParams __asm__("d_09d89ea4");
extern CParameterInfo parameterInfoMapViewer3DSetTerrainShrinkParamsTerShrink __asm__("d_09d89e94");
extern CParameterInfo parameterInfoMapViewer3DSetTerrainShrinkParamsTerRaise __asm__("d_09d89e84");
extern CParameterInfo parameterInfoMapViewer3DSetTerrainShrinkParamsTerStep __asm__("d_09d89e74");
extern CResultInfo resultInfoMapViewer3DSetTerrainShrinkParamsOldShrink __asm__("d_09d89e6c");
extern CResultInfo resultInfoMapViewer3DSetTerrainShrinkParamsOldRaise __asm__("d_09d89e64");
extern CResultInfo resultInfoMapViewer3DSetTerrainShrinkParamsOldStep __asm__("d_09d89e5c");
extern CRequestInfo requestInfoMapViewer3DSetLightParams __asm__("d_09d89ddc");
extern CParameterInfo parameterInfoMapViewer3DSetLightParamsDiffuse __asm__("d_09d89dcc");
extern CParameterInfo parameterInfoMapViewer3DSetLightParamsAmbient __asm__("d_09d89dbc");
extern CResultInfo resultInfoMapViewer3DSetLightParamsOldDiffuse __asm__("d_09d89db4");
extern CResultInfo resultInfoMapViewer3DSetLightParamsOldAmbient __asm__("d_09d89dac");

extern float terrainHeightScaleA __asm__("d_09a5f674");
extern float terrainHeightScaleB __asm__("d_09a5f670");
extern float terrainShrink __asm__("d_09a5f66c");
extern float terrainRaise __asm__("d_09a5f668");
extern float terrainStep __asm__("d_09a5f664");
extern float terrainDiffuseLight __asm__("d_09a5f654");
extern float terrainAmbientLight __asm__("d_09a5f650");

int handleMapViewer3DSetHeightScaleParams() __asm__("FUN_092f6f6c");
int handleMapViewer3DSetTerrainShrinkParams() __asm__("FUN_092f7038");
int handleMapViewer3DSetLightParams() __asm__("FUN_092f71e4");

int handleMapViewer3DSetHeightScaleParams()
{
    int a;
    int b;
    requestArgument(&requestInfoMapViewer3DSetHeightScaleParams, &parameterInfoMapViewer3DSetHeightScaleParamsA, &a);
    requestArgument(&requestInfoMapViewer3DSetHeightScaleParams, &parameterInfoMapViewer3DSetHeightScaleParamsB, &b);
    setRequestResult(&requestInfoMapViewer3DSetHeightScaleParams, &resultInfoMapViewer3DSetHeightScaleParamsOldA,
                     (int)(terrainHeightScaleA * 10000.0f));
    setRequestResult(&requestInfoMapViewer3DSetHeightScaleParams, &resultInfoMapViewer3DSetHeightScaleParamsOldB,
                     (int)(terrainHeightScaleB * 10000.0f));
    terrainHeightScaleA = a * 0.0001f;
    terrainHeightScaleB = b * 0.0001f;
    return 0;
}

int handleMapViewer3DSetTerrainShrinkParams()
{
    int shrink;
    int raise;
    int step;
    requestArgument(&requestInfoMapViewer3DSetTerrainShrinkParams, &parameterInfoMapViewer3DSetTerrainShrinkParamsTerShrink, &shrink);
    requestArgument(&requestInfoMapViewer3DSetTerrainShrinkParams, &parameterInfoMapViewer3DSetTerrainShrinkParamsTerRaise, &raise);
    requestArgument(&requestInfoMapViewer3DSetTerrainShrinkParams, &parameterInfoMapViewer3DSetTerrainShrinkParamsTerStep, &step);
    setRequestResult(&requestInfoMapViewer3DSetTerrainShrinkParams, &resultInfoMapViewer3DSetTerrainShrinkParamsOldShrink, (int)terrainShrink);
    setRequestResult(&requestInfoMapViewer3DSetTerrainShrinkParams, &resultInfoMapViewer3DSetTerrainShrinkParamsOldRaise, (int)terrainRaise);
    setRequestResult(&requestInfoMapViewer3DSetTerrainShrinkParams, &resultInfoMapViewer3DSetTerrainShrinkParamsOldStep,
                     (int)(terrainStep * 1000.0f));
    terrainShrink = shrink;
    terrainRaise = raise;
    terrainStep = step * 0.001;
    return 0;
}

int handleMapViewer3DSetLightParams()
{
    int diffuse;
    int ambient;
    requestArgument(&requestInfoMapViewer3DSetLightParams, &parameterInfoMapViewer3DSetLightParamsDiffuse, &diffuse);
    requestArgument(&requestInfoMapViewer3DSetLightParams, &parameterInfoMapViewer3DSetLightParamsAmbient, &ambient);
    setRequestResult(&requestInfoMapViewer3DSetLightParams, &resultInfoMapViewer3DSetLightParamsOldDiffuse,
                     (int)(terrainDiffuseLight * 255.0f));
    setRequestResult(&requestInfoMapViewer3DSetLightParams, &resultInfoMapViewer3DSetLightParamsOldAmbient,
                     (int)(terrainAmbientLight * 255.0f));
    terrainDiffuseLight = diffuse / 255.0f;
    terrainAmbientLight = ambient / 255.0f;
    return 0;
}
