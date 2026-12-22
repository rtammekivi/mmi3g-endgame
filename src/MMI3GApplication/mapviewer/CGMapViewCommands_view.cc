/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 printf=0x08048fc4 _ZN15CGMapViewCameraC1Ev=0x08d30aa4 _ZN25CGMapViewCameraParametersC1Ev=0x08d314ec __fpscr_values=0x09a61230 */
#pragma interface
#include "CGMapViewCommands.h"

extern CMapViewerRequest zoomToManeuverRequest __asm__("d_09d0eb88");
extern const CMapViewerParameter zoomToManeuverRoleName __asm__("d_09d0eb78");
extern const CMapViewerResult zoomToManeuverResult __asm__("d_09d0eb70");
extern CMapViewerRequest setMapModeRequest __asm__("d_09d0eaf0");
extern const CMapViewerParameter setMapModeRoleName __asm__("d_09d0eae0");
extern const CMapViewerParameter setMapModeMode __asm__("d_09d0ead0");
extern const CMapViewerResult setMapModeResult __asm__("d_09d0eac8");
extern CMapViewerRequest setZoomLevelRequest __asm__("d_09d0eaac");
extern const CMapViewerParameter setZoomLevelRoleName __asm__("d_09d0ea9c");
extern const CMapViewerParameter setZoomLevelScale __asm__("d_09d0ea8c");
extern const CMapViewerResult setZoomLevelResult __asm__("d_09d0ea84");
extern CMapViewerRequest setRotationRequest __asm__("d_09d0ea68");
extern const CMapViewerParameter setRotationRoleName __asm__("d_09d0ea58");
extern const CMapViewerParameter setRotationAngle __asm__("d_09d0ea48");
extern const CMapViewerResult setRotationResult __asm__("d_09d0ea40");
extern CMapViewerRequest setMapViewportRequest __asm__("d_09d0ea24");
extern const CMapViewerParameter setMapViewportRoleName __asm__("d_09d0ea14");
extern const CMapViewerParameter setMapViewportRotation __asm__("d_09d0e9e4");
extern const CMapViewerParameter setMapViewportX __asm__("d_09d0ea04");
extern const CMapViewerParameter setMapViewportY __asm__("d_09d0e9f4");
extern const CMapViewerParameter setMapViewportScale __asm__("d_09d0e9d4");
extern const CMapViewerResult setMapViewportResult __asm__("d_09d0e9cc");
extern CMapViewerRequest setOrientationRequest __asm__("d_09d0e9b0");
extern const CMapViewerParameter setOrientationRoleName __asm__("d_09d0e9a0");
extern const CMapViewerParameter setOrientationOrientation __asm__("d_09d0e990");
extern const CMapViewerResult setOrientationResult __asm__("d_09d0e988");
extern CMapViewerRequest setAntiAliasingRequest __asm__("d_09d0e51c");
extern const CMapViewerParameter setAntiAliasingRoleName __asm__("d_09d0e50c");
extern const CMapViewerResult setAntiAliasingResult __asm__("d_09d0e4e4");
extern CMapViewerRequest setCarsorPositionRequest __asm__("d_09d0e494");
extern const CMapViewerParameter setCarsorPositionRoleName __asm__("d_09d0e484");
extern const CMapViewerParameter setCarsorPositionXPosition __asm__("d_09d0e474");
extern const CMapViewerParameter setCarsorPositionYPosition __asm__("d_09d0e464");
extern const CMapViewerResult setCarsorPositionResult __asm__("d_09d0e45c");
extern CMapViewerRequest setPositionRequest __asm__("d_09d0e440");
extern const CMapViewerParameter setPositionRoleName __asm__("d_09d0e430");
extern const CMapViewerParameter setPositionX __asm__("d_09d0e420");
extern const CMapViewerParameter setPositionY __asm__("d_09d0e410");
extern const CMapViewerResult setPositionResult __asm__("d_09d0e408");
extern CMapViewerRequest setVisibleRequest __asm__("d_09d0e238");
extern const CMapViewerParameter setVisibleRoleName __asm__("d_09d0e228");
extern const CMapViewerResult setVisibleResult __asm__("d_09d0e220");
extern CMapViewerRequest setViewportFrameRequest __asm__("d_09d0e190");
extern const CMapViewerParameter setViewportFrameRoleName __asm__("d_09d0e180");
extern const CMapViewerParameter setViewportFrameLeft __asm__("d_09d0e170");
extern const CMapViewerParameter setViewportFrameTop __asm__("d_09d0e160");
extern const CMapViewerParameter setViewportFrameRight __asm__("d_09d0e150");
extern const CMapViewerParameter setViewportFrameBottom __asm__("d_09d0e140");
extern const CMapViewerResult setViewportFrameResult __asm__("d_09d0e138");
extern CMapViewerRequest setAppearanceRequest __asm__("d_09d0e11c");
extern const CMapViewerParameter setAppearanceRoleName __asm__("d_09d0e10c");
extern const CMapViewerParameter setAppearanceAppearance __asm__("d_09d0e0fc");
extern const CMapViewerParameter setAppearanceShowTMCMap __asm__("d_09d0e0ec");
extern const CMapViewerResult setAppearanceResult __asm__("d_09d0e0e4");
extern CMapViewerRequest setMaxNumberOfManeuverPointsRequest __asm__("d_09d0dff8");
extern const CMapViewerParameter setMaxNumberOfManeuverPointsRoleName __asm__("d_09d0dfe8");
extern const CMapViewerParameter setMaxNumberOfManeuverPointsNumber __asm__("d_09d0dfd8");
extern const CMapViewerResult setMaxNumberOfManeuverPointsResult __asm__("d_09d0dfd0");
extern CMapViewerRequest setStartDestinationViewportRequest __asm__("d_09d0de84");
extern const CMapViewerParameter setStartDestinationViewportRoleName __asm__("d_09d0de74");
extern const CMapViewerParameter setStartDestinationViewportDestPointX __asm__("d_09d0de64");
extern const CMapViewerParameter setStartDestinationViewportDestPointY __asm__("d_09d0de54");
extern const CMapViewerParameter setStartDestinationViewportLeftBorderSize __asm__("d_09d0de44");
extern const CMapViewerResult setStartDestinationViewportResult __asm__("d_09d0de3c");
extern CMapViewerRequest setMapViewportWithTwoPointsRequest __asm__("d_09d0de20");
extern const CMapViewerParameter setMapViewportWithTwoPointsRoleName __asm__("d_09d0de10");
extern const CMapViewerParameter setMapViewportWithTwoPointsFirstPointX __asm__("d_09d0de00");
extern const CMapViewerParameter setMapViewportWithTwoPointsFirstPointY __asm__("d_09d0ddf0");
extern const CMapViewerParameter setMapViewportWithTwoPointsSecondPointX __asm__("d_09d0dde0");
extern const CMapViewerParameter setMapViewportWithTwoPointsSecondPointY __asm__("d_09d0ddd0");
extern const CMapViewerParameter setMapViewportWithTwoPointsLeftBorderSize __asm__("d_09d0ddc0");
extern const CMapViewerParameter setMapViewportWithTwoPointsMinScale __asm__("d_09d0ddb0");
extern const CMapViewerResult setMapViewportWithTwoPointsResult __asm__("d_09d0dda8");
extern CMapViewerRequest setMapViewportWithTwoPoints2Request __asm__("d_09d0dd8c");
extern const CMapViewerParameter setMapViewportWithTwoPoints2RoleName __asm__("d_09d0dd7c");
extern const CMapViewerParameter setMapViewportWithTwoPoints2Index __asm__("d_09d0dd6c");
extern const CMapViewerParameter setMapViewportWithTwoPoints2LeftBorder __asm__("d_09d0dd5c");
extern const CMapViewerParameter setMapViewportWithTwoPoints2MinScale __asm__("d_09d0dd4c");
extern const CMapViewerResult setMapViewportWithTwoPoints2Result __asm__("d_09d0dd44");
extern CMapViewerRequest setMapViewtypeRequest __asm__("d_09d0dc6c");
extern const CMapViewerParameter setMapViewtypeRoleName __asm__("d_09d0dc5c");
extern const CMapViewerParameter setMapViewtypeType __asm__("d_09d0dc4c");
extern const CMapViewerResult setMapViewtypeResult __asm__("d_09d0dc44");
extern CMapViewerRequest adjustCameraParameterRequest __asm__("d_09d0dc28");
extern const CMapViewerParameter adjustCameraParameterRoleName __asm__("d_09d0dc18");
extern const CMapViewerParameter adjustCameraParameterDeltaPitch __asm__("d_09d0dc08");
extern const CMapViewerParameter adjustCameraParameterDeltaFovy __asm__("d_09d0dbf8");
extern const CMapViewerParameter adjustCameraParameterDeltaViewRange __asm__("d_09d0dbe8");
extern const CMapViewerResult adjustCameraParameterResult __asm__("d_09d0dbe0");
extern CMapViewerRequest setCrosshairPosRequest __asm__("d_09d0dac8");
extern const CMapViewerParameter setCrosshairPosRoleName __asm__("d_09d0dab8");
extern const CMapViewerParameter setCrosshairPosPosX __asm__("d_09d0daa8");
extern const CMapViewerParameter setCrosshairPosPosY __asm__("d_09d0da98");
extern const CMapViewerResult setCrosshairPosResult __asm__("d_09d0da90");
extern CMapViewerRequest setObjectVisibilityRequest __asm__("d_09d0da74");
extern const CMapViewerParameter setObjectVisibilityRoleName __asm__("d_09d0da64");
extern const CMapViewerParameter setObjectVisibilityElementType __asm__("d_09d0da54");
extern const CMapViewerParameter setObjectVisibilityElementIndex __asm__("d_09d0da44");
extern const CMapViewerParameter setObjectVisibilityEnable __asm__("d_09d0da34");
extern const CMapViewerResult setObjectVisibilityResult __asm__("d_09d0da2c");
extern CMapViewerRequest setCitymodelVisiblityRequest __asm__("d_09d0d5b8");
extern const CMapViewerParameter setCitymodelVisiblityRoleName __asm__("d_09d0d5a8");
extern const CMapViewerParameter setCitymodelVisiblityVisible __asm__("d_09d0d598");
extern const CMapViewerResult setCitymodelVisiblityResult __asm__("d_09d0d590");
extern const CMapViewerParameter setAntiAliasingSetting __asm__("d_09d0e4fc");
extern const CMapViewerParameter setAntiAliasingState __asm__("d_09d0e4ec");
extern const char textSetVisible[] __asm__("s_098351ec");

extern "C" int printf(const char *format, ...);

int handleZoomToManeuver() __asm__("FUN_08d402bc");

int handleZoomToManeuver()
{
    CHBString roleName;
    zoomToManeuverRequest.argument(zoomToManeuverRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->triggerTest(6, 0, 0);
        zoomToManeuverRequest.setResult(zoomToManeuverResult, CHBString(textOk));
    } else {
        zoomToManeuverRequest.setResult(zoomToManeuverResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetMapMode() __asm__("FUN_08d405c0");

int handleSetMapMode()
{
    CHBString roleName;
    setMapModeRequest.argument(setMapModeRoleName, roleName);
    int mode;
    setMapModeRequest.argument(setMapModeMode, mode);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setMapMode((EMapViewMode)mode);
        setMapModeRequest.setResult(setMapModeResult, CHBString(textOk));
    } else {
        setMapModeRequest.setResult(setMapModeResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetZoomLevel() __asm__("FUN_08d40688");

int handleSetZoomLevel()
{
    CHBString roleName;
    setZoomLevelRequest.argument(setZoomLevelRoleName, roleName);
    int scale;
    setZoomLevelRequest.argument(setZoomLevelScale, scale);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setScale(scale);
        setZoomLevelRequest.setResult(setZoomLevelResult, CHBString(textOk));
    } else {
        setZoomLevelRequest.setResult(setZoomLevelResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetRotation() __asm__("FUN_08d4075c");

int handleSetRotation()
{
    CHBString roleName;
    setRotationRequest.argument(setRotationRoleName, roleName);
    int angle;
    setRotationRequest.argument(setRotationAngle, angle);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setRotation(angle);
        setRotationRequest.setResult(setRotationResult, CHBString(textOk));
    } else {
        setRotationRequest.setResult(setRotationResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetMapViewport() __asm__("FUN_08d40820");

int handleSetMapViewport()
{
    CHBString roleName;
    setMapViewportRequest.argument(setMapViewportRoleName, roleName);
    int rotation;
    setMapViewportRequest.argument(setMapViewportRotation, rotation);
    int x;
    setMapViewportRequest.argument(setMapViewportX, x);
    int y;
    setMapViewportRequest.argument(setMapViewportY, y);
    int scale;
    setMapViewportRequest.argument(setMapViewportScale, scale);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CGMapViewCamera camera;
        camera.setPosition(CGMapViewPoint(x, y));
        camera.m_rotation = rotation;
        camera.m_scale = scale;
        view->setCamera(camera);
        setMapViewportRequest.setResult(setMapViewportResult, CHBString(textOk));
    } else {
        setMapViewportRequest.setResult(setMapViewportResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetOrientation() __asm__("FUN_08d40958");

int handleSetOrientation()
{
    CHBString roleName;
    setOrientationRequest.argument(setOrientationRoleName, roleName);
    int orientation;
    setOrientationRequest.argument(setOrientationOrientation, orientation);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setOrientation((EMapViewOrientation)orientation);
        setOrientationRequest.setResult(setOrientationResult, CHBString(textOk));
    } else {
        setOrientationRequest.setResult(setOrientationResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetAntiAliasing() __asm__("FUN_08d41730");

int handleSetAntiAliasing()
{
    CHBString roleName;
    setAntiAliasingRequest.argument(setAntiAliasingRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        int setting = 0;
        int state = 0;
        setAntiAliasingRequest.argument(setAntiAliasingSetting, setting);
        setAntiAliasingRequest.argument(setAntiAliasingState, state);
        view->setAntiAliasing((EMapViewAntiAliasing)setting, state != 0);
        setAntiAliasingRequest.setResult(setAntiAliasingResult, CHBString(textOk));
    } else {
        setAntiAliasingRequest.setResult(setAntiAliasingResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetCarsorPosition() __asm__("FUN_08d418c8");

int handleSetCarsorPosition()
{
    CHBString roleName;
    int x = 0;
    int y = 0;
    setCarsorPositionRequest.argument(setCarsorPositionRoleName, roleName);
    setCarsorPositionRequest.argument(setCarsorPositionXPosition, x);
    setCarsorPositionRequest.argument(setCarsorPositionYPosition, y);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setCarPosition(x, y);
        setCarsorPositionRequest.setResult(setCarsorPositionResult, CHBString(textOk));
    } else {
        setCarsorPositionRequest.setResult(setCarsorPositionResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetPosition() __asm__("FUN_08d419a4");

int handleSetPosition()
{
    CHBString roleName;
    setPositionRequest.argument(setPositionRoleName, roleName);
    int x;
    setPositionRequest.argument(setPositionX, x);
    int y;
    setPositionRequest.argument(setPositionY, y);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setPosition(CGMapViewPosition(x, y));
        setPositionRequest.setResult(setPositionResult, CHBString(textOk));
    } else {
        setPositionRequest.setResult(setPositionResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetVisible(int isVisible) __asm__("FUN_08d41f5c");

int handleSetVisible(int isVisible)
{
    printf(textSetVisible);
    CHBString roleName;
    setVisibleRequest.argument(setVisibleRoleName, roleName);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setVisible(isVisible != 0);
        setVisibleRequest.setResult(setVisibleResult, CHBString(textOk));
    } else {
        setVisibleRequest.setResult(setVisibleResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetViewportFrame() __asm__("FUN_08d42020");

int handleSetViewportFrame()
{
    CHBString roleName;
    setViewportFrameRequest.argument(setViewportFrameRoleName, roleName);
    int left;
    setViewportFrameRequest.argument(setViewportFrameLeft, left);
    int top;
    setViewportFrameRequest.argument(setViewportFrameTop, top);
    int right;
    setViewportFrameRequest.argument(setViewportFrameRight, right);
    int bottom;
    setViewportFrameRequest.argument(setViewportFrameBottom, bottom);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setViewportFrame(CGMapViewPoint(left, top), CGMapViewPoint(right, bottom));
        setViewportFrameRequest.setResult(setViewportFrameResult, CHBString(textOk));
    } else {
        setViewportFrameRequest.setResult(setViewportFrameResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetAppearance() __asm__("FUN_08d42120");

int handleSetAppearance()
{
    CHBString roleName;
    int appearance = 0;
    int isTmcMap = 0;
    setAppearanceRequest.argument(setAppearanceRoleName, roleName);
    setAppearanceRequest.argument(setAppearanceAppearance, appearance);
    setAppearanceRequest.argument(setAppearanceShowTMCMap, isTmcMap);
    if (isTmcMap)
        appearance |= 8;
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setAppearance(appearance);
        setAppearanceRequest.setResult(setAppearanceResult, CHBString(textOk));
    } else {
        setAppearanceRequest.setResult(setAppearanceResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetMaxNumberOfManeuverPoints() __asm__("FUN_08d425b8");

int handleSetMaxNumberOfManeuverPoints()
{
    CHBString roleName;
    int count = 0;
    setMaxNumberOfManeuverPointsRequest.argument(setMaxNumberOfManeuverPointsRoleName, roleName);
    setMaxNumberOfManeuverPointsRequest.argument(setMaxNumberOfManeuverPointsNumber, count);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setMaxManeuverPoints(count);
        setMaxNumberOfManeuverPointsRequest.setResult(setMaxNumberOfManeuverPointsResult, CHBString(textOk));
    } else {
        setMaxNumberOfManeuverPointsRequest.setResult(setMaxNumberOfManeuverPointsResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetStartDestinationViewport() __asm__("FUN_08d42b10");

int handleSetStartDestinationViewport()
{
    CHBString roleName;
    int x = 0;
    int y = 0;
    int border = 0;
    setStartDestinationViewportRequest.argument(setStartDestinationViewportRoleName, roleName);
    setStartDestinationViewportRequest.argument(setStartDestinationViewportDestPointX, x);
    setStartDestinationViewportRequest.argument(setStartDestinationViewportDestPointY, y);
    setStartDestinationViewportRequest.argument(setStartDestinationViewportLeftBorderSize, border);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setStartDestinationViewport(CGMapViewPosition(x, y), border);
        setStartDestinationViewportRequest.setResult(setStartDestinationViewportResult, CHBString(textOk));
    } else {
        setStartDestinationViewportRequest.setResult(setStartDestinationViewportResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetMapViewportWithTwoPoints() __asm__("FUN_08d42c14");

int handleSetMapViewportWithTwoPoints()
{
    CHBString roleName;
    int firstX = 0;
    int firstY = 0;
    int secondX = 0;
    int secondY = 0;
    int border = 0;
    int minScale = 0;
    setMapViewportWithTwoPointsRequest.argument(setMapViewportWithTwoPointsRoleName, roleName);
    setMapViewportWithTwoPointsRequest.argument(setMapViewportWithTwoPointsFirstPointX, firstX);
    setMapViewportWithTwoPointsRequest.argument(setMapViewportWithTwoPointsFirstPointY, firstY);
    setMapViewportWithTwoPointsRequest.argument(setMapViewportWithTwoPointsSecondPointX, secondX);
    setMapViewportWithTwoPointsRequest.argument(setMapViewportWithTwoPointsSecondPointY, secondY);
    setMapViewportWithTwoPointsRequest.argument(setMapViewportWithTwoPointsLeftBorderSize, border);
    setMapViewportWithTwoPointsRequest.argument(setMapViewportWithTwoPointsMinScale, minScale);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setViewportWithTwoPoints(CGMapViewPosition(firstX, firstY), CGMapViewPosition(secondX, secondY), border, minScale);
        setMapViewportWithTwoPointsRequest.setResult(setMapViewportWithTwoPointsResult, CHBString(textOk));
    } else {
        setMapViewportWithTwoPointsRequest.setResult(setMapViewportWithTwoPointsResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetMapViewportWithTwoPoints2() __asm__("FUN_08d42d70");

int handleSetMapViewportWithTwoPoints2()
{
    CHBString roleName;
    int index = 0;
    int border = 0;
    int minScale = 0;
    setMapViewportWithTwoPoints2Request.argument(setMapViewportWithTwoPoints2RoleName, roleName);
    setMapViewportWithTwoPoints2Request.argument(setMapViewportWithTwoPoints2Index, index);
    setMapViewportWithTwoPoints2Request.argument(setMapViewportWithTwoPoints2LeftBorder, border);
    setMapViewportWithTwoPoints2Request.argument(setMapViewportWithTwoPoints2MinScale, minScale);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        int firstX = 0;
        int firstY = 0;
        int secondX = 0;
        int secondY = 0;
        switch (index) {
        case 0:
            firstX = 0x9e687;
            firstY = 0x54c2ee;
            secondX = 0xa12fa;
            secondY = 0x54c17c;
            break;
        case 1:
            firstX = 0x961ed;
            firstY = 0x54d8f1;
            secondX = 0x9945d;
            secondY = 0x54e160;
            break;
        case 2:
            firstX = 0xa331f;
            firstY = 0x5702c5;
            secondX = 0xa5fe7;
            secondY = 0x56eaf3;
            break;
        case 3:
            firstX = 0xae6d8;
            firstY = 0x5addd7;
            secondX = 0xae8be;
            secondY = 0x5ac45f;
            break;
        }
        view->setViewportWithTwoPoints(CGMapViewPosition(firstX, firstY), CGMapViewPosition(secondX, secondY), border, minScale);
        setMapViewportWithTwoPoints2Request.setResult(setMapViewportWithTwoPoints2Result, CHBString(textOk));
    } else {
        setMapViewportWithTwoPoints2Request.setResult(setMapViewportWithTwoPoints2Result, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetMapViewtype() __asm__("FUN_08d43080");

int handleSetMapViewtype()
{
    CHBString roleName;
    setMapViewtypeRequest.argument(setMapViewtypeRoleName, roleName);
    int type;
    setMapViewtypeRequest.argument(setMapViewtypeType, type);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setMapViewType((EMapViewType)type);
        setMapViewtypeRequest.setResult(setMapViewtypeResult, CHBString(textOk));
    } else {
        setMapViewtypeRequest.setResult(setMapViewtypeResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleAdjustCameraParameter() __asm__("FUN_08d43148");

int handleAdjustCameraParameter()
{
    CHBString roleName;
    adjustCameraParameterRequest.argument(adjustCameraParameterRoleName, roleName);
    int pitch;
    adjustCameraParameterRequest.argument(adjustCameraParameterDeltaPitch, pitch);
    int fovy;
    adjustCameraParameterRequest.argument(adjustCameraParameterDeltaFovy, fovy);
    int viewRange;
    adjustCameraParameterRequest.argument(adjustCameraParameterDeltaViewRange, viewRange);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CGMapViewCameraParameters parameters;
        parameters.m_pitch = pitch;
        parameters.m_fovy = fovy;
        parameters.m_viewRange = viewRange;
        view->adjustCamera(parameters);
        adjustCameraParameterRequest.setResult(adjustCameraParameterResult, CHBString(textOk));
    } else {
        adjustCameraParameterRequest.setResult(adjustCameraParameterResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetCrosshairPos() __asm__("FUN_08d43554");

int handleSetCrosshairPos()
{
    CHBString roleName;
    setCrosshairPosRequest.argument(setCrosshairPosRoleName, roleName);
    int x;
    setCrosshairPosRequest.argument(setCrosshairPosPosX, x);
    int y;
    setCrosshairPosRequest.argument(setCrosshairPosPosY, y);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setCrosshair(CGMapViewPosition(x, y));
        setCrosshairPosRequest.setResult(setCrosshairPosResult, CHBString(textOk));
    } else {
        setCrosshairPosRequest.setResult(setCrosshairPosResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetObjectVisibility() __asm__("FUN_08d43640");

int handleSetObjectVisibility()
{
    int isVisible = 0;
    CHBString roleName;
    setObjectVisibilityRequest.argument(setObjectVisibilityRoleName, roleName);
    int type;
    setObjectVisibilityRequest.argument(setObjectVisibilityElementType, type);
    int index;
    setObjectVisibilityRequest.argument(setObjectVisibilityElementIndex, index);
    int enable;
    setObjectVisibilityRequest.argument(setObjectVisibilityEnable, enable);
    if (enable)
        isVisible = 1;
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setObjectVisible((EMapViewElement)type, index, isVisible);
        setObjectVisibilityRequest.setResult(setObjectVisibilityResult, CHBString(textOk));
    } else {
        setObjectVisibilityRequest.setResult(setObjectVisibilityResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleSetCitymodelVisiblity() __asm__("FUN_08d43e60");

int handleSetCitymodelVisiblity()
{
    CHBString roleName;
    int isVisible = 0;
    setCitymodelVisiblityRequest.argument(setCitymodelVisiblityRoleName, roleName);
    setCitymodelVisiblityRequest.argument(setCitymodelVisiblityVisible, isVisible);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->setCityModelVisible(isVisible != 0);
        setCitymodelVisiblityRequest.setResult(setCitymodelVisiblityResult, CHBString(textOk));
    } else {
        setCitymodelVisiblityRequest.setResult(setCitymodelVisiblityResult, CHBString(textWrongRoleName));
    }
    return 0;
}
