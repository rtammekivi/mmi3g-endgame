/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */

class CParameterInfo;
class CRequestInfo;
class CResultInfo;

void requestArgument(const CRequestInfo *request, const CParameterInfo *parameter, int *value) __asm__("FUN_0807c07c");
void setRequestResult(const CRequestInfo *request, const CResultInfo *result, int value) __asm__("FUN_0807c330");

extern CRequestInfo requestInfoMapViewer3GSetHeightScaleParams __asm__("d_09d89be4");
extern CParameterInfo parameterInfoMapViewer3GSetHeightScaleParamsA __asm__("d_09d89bd4");
extern CParameterInfo parameterInfoMapViewer3GSetHeightScaleParamsB __asm__("d_09d89bc4");
extern CResultInfo resultInfoMapViewer3GSetHeightScaleParamsOldA __asm__("d_09d89bbc");
extern CResultInfo resultInfoMapViewer3GSetHeightScaleParamsOldB __asm__("d_09d89bb4");
extern CRequestInfo requestInfoMapViewer3GSetMipmapOffset __asm__("d_09d89b98");
extern CParameterInfo parameterInfoMapViewer3GSetMipmapOffsetA __asm__("d_09d89b88");
extern CResultInfo resultInfoMapViewer3GSetMipmapOffsetOldA __asm__("d_09d89b80");
extern CRequestInfo requestInfoMapViewer3GSetLightParams __asm__("d_09d89b00");
extern CParameterInfo parameterInfoMapViewer3GSetLightParamsDiffuse __asm__("d_09d89af0");
extern CParameterInfo parameterInfoMapViewer3GSetLightParamsAmbient __asm__("d_09d89ae0");
extern CResultInfo resultInfoMapViewer3GSetLightParamsOldDiffuse __asm__("d_09d89ad8");
extern CResultInfo resultInfoMapViewer3GSetLightParamsOldAmbient __asm__("d_09d89ad0");

extern float globeHeightScaleA __asm__("d_09a5f648");
extern float globeHeightScaleB __asm__("d_09a5f644");
extern float globeMipmapOffset __asm__("d_09a5f640");
extern float globeDiffuseLight __asm__("d_09a5f630");
extern float globeAmbientLight __asm__("d_09a5f62c");

int handleMapViewer3GSetHeightScaleParams() __asm__("FUN_092e22ac");
int handleMapViewer3GSetMipmapOffset() __asm__("FUN_092e2378");
int handleMapViewer3GSetLightParams() __asm__("FUN_092e24a0");

int handleMapViewer3GSetHeightScaleParams()
{
    int a;
    int b;
    requestArgument(&requestInfoMapViewer3GSetHeightScaleParams, &parameterInfoMapViewer3GSetHeightScaleParamsA, &a);
    requestArgument(&requestInfoMapViewer3GSetHeightScaleParams, &parameterInfoMapViewer3GSetHeightScaleParamsB, &b);
    setRequestResult(&requestInfoMapViewer3GSetHeightScaleParams, &resultInfoMapViewer3GSetHeightScaleParamsOldA,
                     (int)(globeHeightScaleA * 10000.0f));
    setRequestResult(&requestInfoMapViewer3GSetHeightScaleParams, &resultInfoMapViewer3GSetHeightScaleParamsOldB,
                     (int)(globeHeightScaleB * 10000.0f));
    globeHeightScaleA = a * 0.0001f;
    globeHeightScaleB = b * 0.0001f;
    return 0;
}

int handleMapViewer3GSetMipmapOffset()
{
    int a;
    requestArgument(&requestInfoMapViewer3GSetMipmapOffset, &parameterInfoMapViewer3GSetMipmapOffsetA, &a);
    setRequestResult(&requestInfoMapViewer3GSetMipmapOffset, &resultInfoMapViewer3GSetMipmapOffsetOldA,
                     (int)(globeMipmapOffset * 100.0f));
    globeMipmapOffset = a * 0.01f;
    return 0;
}

int handleMapViewer3GSetLightParams()
{
    int diffuse;
    int ambient;
    requestArgument(&requestInfoMapViewer3GSetLightParams, &parameterInfoMapViewer3GSetLightParamsDiffuse, &diffuse);
    requestArgument(&requestInfoMapViewer3GSetLightParams, &parameterInfoMapViewer3GSetLightParamsAmbient, &ambient);
    setRequestResult(&requestInfoMapViewer3GSetLightParams, &resultInfoMapViewer3GSetLightParamsOldDiffuse,
                     (int)(globeDiffuseLight * 255.0f));
    setRequestResult(&requestInfoMapViewer3GSetLightParams, &resultInfoMapViewer3GSetLightParamsOldAmbient,
                     (int)(globeAmbientLight * 255.0f));
    globeDiffuseLight = diffuse / 255.0f;
    globeAmbientLight = ambient / 255.0f;
    return 0;
}
