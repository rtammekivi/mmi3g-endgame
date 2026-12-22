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
void resultInfoFini(CResultInfo *info) __asm__("FUN_0807b710");
void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceRequestSetVisible __asm__("d_09a6c500");
extern const char textRequestSetVisible[] __asm__("s_093e05f0");
extern const CHBTraceInfo traceRequestSetVisibleConfirmed __asm__("d_09a6c4f4");
extern const char textRequestSetVisibleConfirmed[] __asm__("s_093e0624");
extern const CHBTraceInfo traceRequestSetAppearance __asm__("d_09a6c4e8");
extern const char textRequestSetAppearance[] __asm__("s_093e0660");
extern const CHBTraceInfo traceRequestSelectDisplayManeuver __asm__("d_09a6c4dc");
extern const char textRequestSelectDisplayManeuver[] __asm__("s_093e0694");
extern const CHBTraceInfo traceRequestSetUp __asm__("d_09a6c4d0");
extern const char textRequestSetUp[] __asm__("s_093e06d0");
extern const CHBTraceInfo traceSetActualManeuverIDD __asm__("d_09a6c4c4");
extern const char textSetActualManeuverIDD[] __asm__("s_093e06fc");
extern const CHBTraceInfo traceSetAvailableManeuver __asm__("d_09a6c4b8");
extern const char textSetAvailableManeuver[] __asm__("s_093e0730");
extern const CHBTraceInfo traceSetReadyState __asm__("d_09a6c4ac");
extern const char textSetReadyState[] __asm__("s_093e0764");
extern const CHBTraceInfo traceRequestSetDemo __asm__("d_09a6c4a0");
extern const char textRequestSetDemo[] __asm__("s_093e0794");
extern const CHBTraceInfo traceRequestSetPosition __asm__("d_09a6c494");
extern const char textRequestSetPosition[] __asm__("s_093e07c4");
extern const CHBTraceInfo traceRequestSetDemoByFilename __asm__("d_09a6c488");
extern const char textRequestSetDemoByFilename[] __asm__("s_093e07f8");
extern const CHBTraceInfo traceRequestSetRotation __asm__("d_09a6c47c");
extern const char textRequestSetRotation[] __asm__("s_093e0830");
extern const CHBTraceInfo traceRequestSetScale __asm__("d_09a6c470");
extern const char textRequestSetScale[] __asm__("s_093e0864");
extern const CHBTraceInfo traceRequestSetTestParameter __asm__("d_09a6c464");
extern const char textRequestSetTestParameter[] __asm__("s_093e0894");
extern const CHBTraceInfo traceRequestSetTranslation __asm__("d_09a6c458");
extern const char textRequestSetTranslation[] __asm__("s_093e08cc");
extern const CHBTraceInfo traceRequestSetMetricSystem __asm__("d_09a6c44c");
extern const char textRequestSetMetricSystem[] __asm__("s_093e0904");
extern const CHBTraceInfo traceRequestSetDistanceToNextManeuver __asm__("d_09a6c440");
extern const char textRequestSetDistanceToNextManeuver[] __asm__("s_093e093c");
extern const CHBTraceInfo traceUnblockRequestPublic __asm__("d_09a6c434");
extern const char textUnblockRequestPublic[] __asm__("s_093e097c");
extern const CHBTraceInfo tracePrepareResponsePublic __asm__("d_09a6c428");
extern const char textPrepareResponsePublic[] __asm__("s_093e09b0");
extern const CHBTraceInfo traceResponseSetVisiblePublic __asm__("d_09a6c41c");
extern const char textResponseSetVisiblePublic[] __asm__("s_093e09e8");
extern const CHBTraceInfo traceResponseSetScreenViewportPublic __asm__("d_09a6c410");
extern const char textResponseSetScreenViewportPublic[] __asm__("s_093e0a20");
extern const CHBTraceInfo traceResponseSetMapViewportConfirmedPublic __asm__("d_09a6c404");
extern const char textResponseSetMapViewportConfirmedPublic[] __asm__("s_093e0a60");
extern const CHBTraceInfo traceResponseUnfreezeConfirmedPublic __asm__("d_09a6c3f8");
extern const char textResponseUnfreezeConfirmedPublic[] __asm__("s_093e0aa8");
extern CRequestInfo requestInfoMapViewerJVSetAngle __asm__("d_09a6c3dc");
void handleMapViewerJVSetAngle() __asm__("FUN_080ba3e4");
extern const char nameMapViewerJVSetAngle[] __asm__("s_093e0ae8");
extern const char helpMapViewerJVSetAngle[] __asm__("s_093e0b00");
extern CParameterInfo parameterInfoMapViewerJVSetAngleAngle __asm__("d_09a6c3cc");
extern const char textAngle[] __asm__("s_093e0b14");
extern CResultInfo resultInfoMapViewerJVSetAngleResult __asm__("d_09a6c3c4");
extern const char textResult[] __asm__("s_093e0b1c");
extern CRequestInfo requestInfoMapViewerJVSetCameraPos __asm__("d_09a6c3a8");
void handleMapViewerJVSetCameraPos() __asm__("FUN_080ba458");
extern const char nameMapViewerJVSetCameraPos[] __asm__("s_093e0b24");
extern const char helpMapViewerJVSetCameraPos[] __asm__("s_093e0b40");
extern CParameterInfo parameterInfoMapViewerJVSetCameraPosX __asm__("d_09a6c398");
extern const char textX[] __asm__("s_093e0b50");
extern CParameterInfo parameterInfoMapViewerJVSetCameraPosY __asm__("d_09a6c388");
extern const char textY[] __asm__("s_093e0b54");
extern CParameterInfo parameterInfoMapViewerJVSetCameraPosZ __asm__("d_09a6c378");
extern const char textZ[] __asm__("s_093e0b58");
extern CResultInfo resultInfoMapViewerJVSetCameraPosResult __asm__("d_09a6c370");
extern CRequestInfo requestInfoMapViewerJVSetScale __asm__("d_09a6c354");
void handleMapViewerJVSetScale() __asm__("FUN_080ba518");
extern const char nameMapViewerJVSetScale[] __asm__("s_093e0b5c");
extern const char helpMapViewerJVSetScale[] __asm__("s_093e0b74");
extern CParameterInfo parameterInfoMapViewerJVSetScaleScale __asm__("d_09a6c344");
extern const char textScale[] __asm__("s_093e0b88");
extern CResultInfo resultInfoMapViewerJVSetScaleResult __asm__("d_09a6c33c");
extern CRequestInfo requestInfoMapViewerJVDemo __asm__("d_09a6c320");
void handleMapViewerJVDemo() __asm__("FUN_080ba584");
extern const char nameMapViewerJVDemo[] __asm__("s_093e0b90");
extern const char helpMapViewerJVDemo[] __asm__("s_093e0ba4");
extern CParameterInfo parameterInfoMapViewerJVDemoFilename __asm__("d_09a6c310");
extern const char textFilename[] __asm__("s_093e0bb4");
extern CParameterInfo parameterInfoMapViewerJVDemoRoleName __asm__("d_09a6c300");
extern const char textRoleName[] __asm__("s_093e0bc0");
extern CRequestInfo requestInfoMapViewerJVSelectManeuver __asm__("d_09a6c2e4");
void handleMapViewerJVSelectManeuver() __asm__("FUN_080ba64c");
extern const char nameMapViewerJVSelectManeuver[] __asm__("s_093e0bcc");
extern const char helpMapViewerJVSelectManeuver[] __asm__("s_093e0be8");
extern CParameterInfo parameterInfoMapViewerJVSelectManeuverManID __asm__("d_09a6c2d4");
extern const char textManID[] __asm__("s_093e0bec");
extern CResultInfo resultInfoMapViewerJVSelectManeuverResult __asm__("d_09a6c2cc");
extern CRequestInfo requestInfoMapViewerJVSelectConfiguration __asm__("d_09a6c2b0");
void handleMapViewerJVSelectConfiguration() __asm__("FUN_080ba6a0");
extern const char nameMapViewerJVSelectConfiguration[] __asm__("s_093e0bf4");
extern CParameterInfo parameterInfoMapViewerJVSelectConfigurationConfig __asm__("d_09a6c2a0");
extern const char textConfig[] __asm__("s_093e0c18");
extern CResultInfo resultInfoMapViewerJVSelectConfigurationResult __asm__("d_09a6c298");
extern CRequestInfo requestInfoMapViewerJVSetPosition __asm__("d_09a6c27c");
void handleMapViewerJVSetPosition() __asm__("FUN_080ba6f4");
extern const char nameMapViewerJVSetPosition[] __asm__("s_093e0c20");
extern CParameterInfo parameterInfoMapViewerJVSetPositionX __asm__("d_09a6c26c");
extern CParameterInfo parameterInfoMapViewerJVSetPositionY __asm__("d_09a6c25c");
extern CResultInfo resultInfoMapViewerJVSetPositionResult __asm__("d_09a6c254");

void staticInitGMapJVImpl(int initialize, int priority) __asm__("FUN_080bb16c");

void staticInitGMapJVImpl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetVisible, textRequestSetVisible);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetVisibleConfirmed, textRequestSetVisibleConfirmed);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetAppearance, textRequestSetAppearance);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSelectDisplayManeuver, textRequestSelectDisplayManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetUp, textRequestSetUp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetActualManeuverIDD, textSetActualManeuverIDD);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetAvailableManeuver, textSetAvailableManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetReadyState, textSetReadyState);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetDemo, textRequestSetDemo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetPosition, textRequestSetPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetDemoByFilename, textRequestSetDemoByFilename);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetRotation, textRequestSetRotation);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetScale, textRequestSetScale);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetTestParameter, textRequestSetTestParameter);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetTranslation, textRequestSetTranslation);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetMetricSystem, textRequestSetMetricSystem);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSetDistanceToNextManeuver, textRequestSetDistanceToNextManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUnblockRequestPublic, textUnblockRequestPublic);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&tracePrepareResponsePublic, textPrepareResponsePublic);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseSetVisiblePublic, textResponseSetVisiblePublic);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseSetScreenViewportPublic, textResponseSetScreenViewportPublic);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseSetMapViewportConfirmedPublic, textResponseSetMapViewportConfirmedPublic);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseUnfreezeConfirmedPublic, textResponseUnfreezeConfirmedPublic);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerJVSetAngle, handleMapViewerJVSetAngle, nameMapViewerJVSetAngle, helpMapViewerJVSetAngle);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVSetAngleAngle, &requestInfoMapViewerJVSetAngle, textAngle, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerJVSetAngleResult, &requestInfoMapViewerJVSetAngle, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerJVSetCameraPos, handleMapViewerJVSetCameraPos, nameMapViewerJVSetCameraPos, helpMapViewerJVSetCameraPos);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVSetCameraPosX, &requestInfoMapViewerJVSetCameraPos, textX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVSetCameraPosY, &requestInfoMapViewerJVSetCameraPos, textY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVSetCameraPosZ, &requestInfoMapViewerJVSetCameraPos, textZ, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerJVSetCameraPosResult, &requestInfoMapViewerJVSetCameraPos, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerJVSetScale, handleMapViewerJVSetScale, nameMapViewerJVSetScale, helpMapViewerJVSetScale);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVSetScaleScale, &requestInfoMapViewerJVSetScale, textScale, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerJVSetScaleResult, &requestInfoMapViewerJVSetScale, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerJVDemo, handleMapViewerJVDemo, nameMapViewerJVDemo, helpMapViewerJVDemo);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVDemoFilename, &requestInfoMapViewerJVDemo, textFilename, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVDemoRoleName, &requestInfoMapViewerJVDemo, textRoleName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerJVSelectManeuver, handleMapViewerJVSelectManeuver, nameMapViewerJVSelectManeuver, helpMapViewerJVSelectManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVSelectManeuverManID, &requestInfoMapViewerJVSelectManeuver, textManID, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerJVSelectManeuverResult, &requestInfoMapViewerJVSelectManeuver, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerJVSelectConfiguration, handleMapViewerJVSelectConfiguration, nameMapViewerJVSelectConfiguration, helpMapViewerJVSelectManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVSelectConfigurationConfig, &requestInfoMapViewerJVSelectConfiguration, textConfig, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerJVSelectConfigurationResult, &requestInfoMapViewerJVSelectConfiguration, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerJVSetPosition, handleMapViewerJVSetPosition, nameMapViewerJVSetPosition, helpMapViewerJVSelectManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVSetPositionX, &requestInfoMapViewerJVSetPosition, textX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVSetPositionY, &requestInfoMapViewerJVSetPosition, textY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerJVSetPositionResult, &requestInfoMapViewerJVSetPosition, textResult, 2);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerJVSetPositionResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVSetPositionY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVSetPositionX);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerJVSetPosition);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerJVSelectConfigurationResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVSelectConfigurationConfig);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerJVSelectConfiguration);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerJVSelectManeuverResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVSelectManeuverManID);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerJVSelectManeuver);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVDemoRoleName);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVDemoFilename);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerJVDemo);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerJVSetScaleResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVSetScaleScale);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerJVSetScale);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerJVSetCameraPosResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVSetCameraPosZ);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVSetCameraPosY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVSetCameraPosX);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerJVSetCameraPos);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerJVSetAngleResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVSetAngleAngle);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerJVSetAngle);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseUnfreezeConfirmedPublic);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseSetMapViewportConfirmedPublic);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseSetScreenViewportPublic);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseSetVisiblePublic);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&tracePrepareResponsePublic);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUnblockRequestPublic);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetDistanceToNextManeuver);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetMetricSystem);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetTranslation);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetTestParameter);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetScale);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetRotation);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetDemoByFilename);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetDemo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetReadyState);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetAvailableManeuver);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetActualManeuverIDD);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetUp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSelectDisplayManeuver);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetAppearance);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetVisibleConfirmed);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSetVisible);
}
