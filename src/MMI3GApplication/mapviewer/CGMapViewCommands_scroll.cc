/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 __fpscr_values=0x09a61230 _ZN14CGMapViewRouteD1Ev=0x08d30690 */
#pragma interface
#include "CGMapViewCommands.h"

extern CMapViewerRequest startAnimationRequest __asm__("d_09d0eb54");
extern const CMapViewerParameter startAnimationRoleName __asm__("d_09d0eb44");
extern const CMapViewerParameter startAnimationTimeToRotate __asm__("d_09d0eb34");
extern const CMapViewerParameter startAnimationTimeToScroll __asm__("d_09d0eb24");
extern const CMapViewerParameter startAnimationScale __asm__("d_09d0eb14");
extern const CMapViewerResult startAnimationResult __asm__("d_09d0eb0c");
extern CMapViewerRequest startAutomaticScrollRequest __asm__("d_09d0e96c");
extern const CMapViewerParameter startAutomaticScrollRoleName __asm__("d_09d0e95c");
extern const CMapViewerParameter startAutomaticScrollX __asm__("d_09d0e94c");
extern const CMapViewerParameter startAutomaticScrollY __asm__("d_09d0e93c");
extern const CMapViewerParameter startAutomaticScrollTimeInterval __asm__("d_09d0e92c");
extern const CMapViewerResult startAutomaticScrollResult __asm__("d_09d0e924");
extern CMapViewerRequest startAutomaticScrollByIndexRequest __asm__("d_09d0e908");
extern const CMapViewerParameter startAutomaticScrollByIndexRoleName __asm__("d_09d0e8f8");
extern const CMapViewerParameter startAutomaticScrollByIndexIndex __asm__("d_09d0e8e8");
extern const CMapViewerParameter startAutomaticScrollByIndexScrollDirX __asm__("d_09d0e8d8");
extern const CMapViewerParameter startAutomaticScrollByIndexScrollDirY __asm__("d_09d0e8c8");
extern const CMapViewerResult startAutomaticScrollByIndexResult __asm__("d_09d0e8c0");
extern CMapViewerRequest startSoftScrollingCurveRequest __asm__("d_09d0e870");
extern const CMapViewerParameter startSoftScrollingCurveRoleName __asm__("d_09d0e860");
extern const CMapViewerParameter startSoftScrollingCurveDirection __asm__("d_09d0e850");
extern const CMapViewerParameter startSoftScrollingCurveCurveScrollingTimeInterval __asm__("d_09d0e840");
extern const CMapViewerParameter startSoftScrollingCurveAutomaticScrollingTimeInterval __asm__("d_09d0e830");
extern const CMapViewerParameter startSoftScrollingCurveMaxScrollSpeed __asm__("d_09d0e820");
extern const CMapViewerResult startSoftScrollingCurveResult __asm__("d_09d0e818");
extern CMapViewerRequest startAutomaticRotationRequest __asm__("d_09d0e7fc");
extern const CMapViewerParameter startAutomaticRotationRoleName __asm__("d_09d0e7ec");
extern const CMapViewerParameter startAutomaticRotationDirection __asm__("d_09d0e7dc");
extern const CMapViewerParameter startAutomaticRotationTimeInterval __asm__("d_09d0e7cc");
extern const CMapViewerResult startAutomaticRotationResult __asm__("d_09d0e7c4");
extern CMapViewerRequest scrollToPositionRequest __asm__("d_09d0e774");
extern const CMapViewerParameter scrollToPositionRoleName __asm__("d_09d0e764");
extern const CMapViewerParameter scrollToPositionDirectionX __asm__("d_09d0e754");
extern const CMapViewerParameter scrollToPositionDirectionY __asm__("d_09d0e744");
extern const CMapViewerParameter scrollToPositionEnableSoftScrolling __asm__("d_09d0e734");
extern const CMapViewerParameter scrollToPositionCurveScrollingTimeInterval __asm__("d_09d0e704");
extern const CMapViewerParameter scrollToPositionAutomaticScrollingTimeInterval __asm__("d_09d0e714");
extern const CMapViewerParameter scrollToPositionScrollingSpeed __asm__("d_09d0e724");
extern const CMapViewerResult scrollToPositionResult __asm__("d_09d0e6fc");
extern CMapViewerRequest scrollToGeoPositionRequest __asm__("d_09d0e6e0");
extern const CMapViewerParameter scrollToGeoPositionRoleName __asm__("d_09d0e6d0");
extern const CMapViewerParameter scrollToGeoPositionDestGeoPosX __asm__("d_09d0e6c0");
extern const CMapViewerParameter scrollToGeoPositionDestGeoPosY __asm__("d_09d0e6b0");
extern const CMapViewerParameter scrollToGeoPositionEnableSoftScrolling __asm__("d_09d0e6a0");
extern const CMapViewerParameter scrollToGeoPositionCurveScrollingTimeInterval __asm__("d_09d0e670");
extern const CMapViewerParameter scrollToGeoPositionAutomaticScrollingTimeInterval __asm__("d_09d0e680");
extern const CMapViewerParameter scrollToGeoPositionScrollingSpeed __asm__("d_09d0e690");
extern const CMapViewerResult scrollToGeoPositionResult __asm__("d_09d0e668");
extern CMapViewerRequest scrollRouteRequest __asm__("d_09d0e64c");
extern const CMapViewerParameter scrollRouteRoleName __asm__("d_09d0e63c");
extern const CMapViewerParameter scrollRouteStartPos __asm__("d_09d0e62c");
extern const CMapViewerParameter scrollRouteDistance __asm__("d_09d0e61c");
extern const CMapViewerParameter scrollRoutePassCarPos __asm__("d_09d0e60c");
extern const CMapViewerResult scrollRouteResult __asm__("d_09d0e604");
extern CMapViewerRequest startScrollRouteRequest __asm__("d_09d0e5e8");
extern const CMapViewerParameter startScrollRouteRoleName __asm__("d_09d0e5d8");
extern const CMapViewerParameter startScrollRouteStartPos __asm__("d_09d0e5c8");
extern const CMapViewerParameter startScrollRouteBackward __asm__("d_09d0e5b8");
extern const CMapViewerParameter startScrollRoutePassCarPos __asm__("d_09d0e5a8");
extern const CMapViewerResult startScrollRouteResult __asm__("d_09d0e5a0");

void hbSleep(int milliseconds) __asm__("FUN_08080784");

int handleStartAnimation() __asm__("FUN_08d4036c");

int handleStartAnimation()
{
    CHBString roleName;
    startAnimationRequest.argument(startAnimationRoleName, roleName);
    int timeToRotate;
    startAnimationRequest.argument(startAnimationTimeToRotate, timeToRotate);
    int timeToScroll;
    startAnimationRequest.argument(startAnimationTimeToScroll, timeToScroll);
    int scale;
    startAnimationRequest.argument(startAnimationScale, scale);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        int angle = 0;
        view->setScale(scale);
        view->startSoftScrolling(270, 1000, 50, 30, 0.2, 0.8);
        hbSleep(timeToScroll);
        view->stopSoftScrolling();
        for (; angle < 360; angle += 5) {
            view->setRotation(angle + 10);
            hbSleep(timeToRotate);
        }
        for (int factor = 2; factor <= 10; factor += 2) {
            view->setScale(scale * factor);
            hbSleep(500);
        }
        view->startSoftScrolling(90, 1000, 50, 30, 0.2, 0.8);
        hbSleep(timeToScroll);
        view->stopSoftScrolling();
        for (angle = 0; angle > -360; angle -= 5) {
            view->setRotation(angle + 10);
            hbSleep(timeToRotate);
        }
        view->setScale(scale * 100);
        view->startSoftScrolling(180, 1000, 50, 30, 0.2, 0.8);
        hbSleep(timeToScroll);
        view->stopSoftScrolling();
        view->setScale(scale * 1000);
        view->startSoftScrolling(0, 1000, 50, 30, 0.2, 0.8);
        hbSleep(timeToScroll);
        view->stopSoftScrolling();
        startAnimationRequest.setResult(startAnimationResult, CHBString(textOk));
    } else {
        startAnimationRequest.setResult(startAnimationResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleStartAutomaticScroll() __asm__("FUN_08d40a20");

int handleStartAutomaticScroll()
{
    CHBString roleName;
    startAutomaticScrollRequest.argument(startAutomaticScrollRoleName, roleName);
    int x;
    startAutomaticScrollRequest.argument(startAutomaticScrollX, x);
    int y;
    startAutomaticScrollRequest.argument(startAutomaticScrollY, y);
    int interval;
    startAutomaticScrollRequest.argument(startAutomaticScrollTimeInterval, interval);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->startAutomaticScroll(CGMapViewPoint(x, y), interval);
        startAutomaticScrollRequest.setResult(startAutomaticScrollResult, CHBString(textOk));
    } else {
        startAutomaticScrollRequest.setResult(startAutomaticScrollResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleStartAutomaticScrollByIndex() __asm__("FUN_08d40b08");

int handleStartAutomaticScrollByIndex()
{
    CHBString roleName;
    int index = 0;
    int x = 0;
    int y = 0;
    startAutomaticScrollByIndexRequest.argument(startAutomaticScrollByIndexRoleName, roleName);
    startAutomaticScrollByIndexRequest.argument(startAutomaticScrollByIndexIndex, index);
    startAutomaticScrollByIndexRequest.argument(startAutomaticScrollByIndexScrollDirX, x);
    startAutomaticScrollByIndexRequest.argument(startAutomaticScrollByIndexScrollDirY, y);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->startAutomaticScroll(index, CGMapViewPoint(x, y));
        startAutomaticScrollByIndexRequest.setResult(startAutomaticScrollByIndexResult, CHBString(textOk));
    } else {
        startAutomaticScrollByIndexRequest.setResult(startAutomaticScrollByIndexResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleStartSoftScrollingCurve() __asm__("FUN_08d40ca4");

int handleStartSoftScrollingCurve()
{
    CHBString roleName;
    int direction = 0;
    int curveInterval = 0;
    int interval = 0;
    int maxSpeed = 0;
    startSoftScrollingCurveRequest.argument(startSoftScrollingCurveRoleName, roleName);
    startSoftScrollingCurveRequest.argument(startSoftScrollingCurveDirection, direction);
    startSoftScrollingCurveRequest.argument(startSoftScrollingCurveCurveScrollingTimeInterval, curveInterval);
    startSoftScrollingCurveRequest.argument(startSoftScrollingCurveAutomaticScrollingTimeInterval, interval);
    startSoftScrollingCurveRequest.argument(startSoftScrollingCurveMaxScrollSpeed, maxSpeed);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->startSoftScrolling(direction, curveInterval, interval, maxSpeed, 0.2, 0.8);
        startSoftScrollingCurveRequest.setResult(startSoftScrollingCurveResult, CHBString(textOk));
    } else {
        startSoftScrollingCurveRequest.setResult(startSoftScrollingCurveResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleStartAutomaticRotation() __asm__("FUN_08d40dc8");

int handleStartAutomaticRotation()
{
    CHBString roleName;
    int direction = 0;
    int interval = 0;
    startAutomaticRotationRequest.argument(startAutomaticRotationRoleName, roleName);
    startAutomaticRotationRequest.argument(startAutomaticRotationDirection, direction);
    startAutomaticRotationRequest.argument(startAutomaticRotationTimeInterval, interval);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        view->startAutomaticRotation(direction, interval);
        startAutomaticRotationRequest.setResult(startAutomaticRotationResult, CHBString(textOk));
    } else {
        startAutomaticRotationRequest.setResult(startAutomaticRotationResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleScrollToPosition() __asm__("FUN_08d40f4c");

int handleScrollToPosition()
{
    CHBString roleName;
    int x = 0;
    int y = 0;
    int curveInterval = 0;
    int interval = 0;
    int speed = 0;
    int isSoft = 0;
    scrollToPositionRequest.argument(scrollToPositionRoleName, roleName);
    scrollToPositionRequest.argument(scrollToPositionDirectionX, x);
    scrollToPositionRequest.argument(scrollToPositionDirectionY, y);
    scrollToPositionRequest.argument(scrollToPositionEnableSoftScrolling, isSoft);
    scrollToPositionRequest.argument(scrollToPositionCurveScrollingTimeInterval, curveInterval);
    scrollToPositionRequest.argument(scrollToPositionAutomaticScrollingTimeInterval, interval);
    scrollToPositionRequest.argument(scrollToPositionScrollingSpeed, speed);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        if (isSoft != 1)
            view->scrollToPosition(CGMapViewPosition(x, y), 0, speed, interval, curveInterval, 0.2, 0.8);
        else
            view->scrollToPosition(CGMapViewPosition(x, y), 1, speed, interval, curveInterval, 0.2, 0.8);
        scrollToPositionRequest.setResult(scrollToPositionResult, CHBString(textOk));
    } else {
        scrollToPositionRequest.setResult(scrollToPositionResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleScrollToGeoPosition() __asm__("FUN_08d410f0");

int handleScrollToGeoPosition()
{
    CHBString roleName;
    int x = 0;
    int y = 0;
    int curveInterval = 0;
    int interval = 0;
    int speed = 0;
    int isSoft = 0;
    scrollToGeoPositionRequest.argument(scrollToGeoPositionRoleName, roleName);
    scrollToGeoPositionRequest.argument(scrollToGeoPositionDestGeoPosX, x);
    scrollToGeoPositionRequest.argument(scrollToGeoPositionDestGeoPosY, y);
    scrollToGeoPositionRequest.argument(scrollToGeoPositionEnableSoftScrolling, isSoft);
    scrollToGeoPositionRequest.argument(scrollToGeoPositionCurveScrollingTimeInterval, curveInterval);
    scrollToGeoPositionRequest.argument(scrollToGeoPositionAutomaticScrollingTimeInterval, interval);
    scrollToGeoPositionRequest.argument(scrollToGeoPositionScrollingSpeed, speed);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        if (isSoft != 1)
            view->scrollToGeoPosition(CGMapViewPosition(x, y), 0, speed, interval, curveInterval, 0.2, 0.8);
        else
            view->scrollToGeoPosition(CGMapViewPosition(x, y), 1, speed, interval, curveInterval, 0.2, 0.8);
        scrollToGeoPositionRequest.setResult(scrollToGeoPositionResult, CHBString(textOk));
    } else {
        scrollToGeoPositionRequest.setResult(scrollToGeoPositionResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleScrollRoute() __asm__("FUN_08d41294");

int handleScrollRoute()
{
    CHBString roleName;
    int distance = 0;
    int start = 0;
    int isPassingCar = 0;
    scrollRouteRequest.argument(scrollRouteRoleName, roleName);
    scrollRouteRequest.argument(scrollRouteStartPos, start);
    scrollRouteRequest.argument(scrollRouteDistance, distance);
    scrollRouteRequest.argument(scrollRoutePassCarPos, isPassingCar);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CGMapViewRoute route = CGMapViewRoute::create(1);
        view->setMapMode(eMapViewModeRoute);
        view->scrollRoute(route, (EMapViewRouteIndex)start, distance, isPassingCar != 0);
        scrollRouteRequest.setResult(scrollRouteResult, CHBString(textOk));
    } else {
        scrollRouteRequest.setResult(scrollRouteResult, CHBString(textWrongRoleName));
    }
    return 0;
}

int handleStartScrollRoute() __asm__("FUN_08d413dc");

int handleStartScrollRoute()
{
    CHBString roleName;
    int isBackward = 0;
    int start = 0;
    int isPassingCar = 0;
    startScrollRouteRequest.argument(startScrollRouteRoleName, roleName);
    startScrollRouteRequest.argument(startScrollRouteStartPos, start);
    startScrollRouteRequest.argument(startScrollRouteBackward, isBackward);
    startScrollRouteRequest.argument(startScrollRoutePassCarPos, isPassingCar);
    CGMapViewProxy *view = CGMapViewProxy::find(roleName.c_str());
    if (view) {
        CGMapViewRoute route = CGMapViewRoute::create(1);
        view->setMapMode(eMapViewModeRoute);
        view->startScrollRoute(route, (EMapViewRouteIndex)start, isBackward != 0, isPassingCar != 0);
        startScrollRouteRequest.setResult(startScrollRouteResult, CHBString(textOk));
    } else {
        startScrollRouteRequest.setResult(startScrollRouteResult, CHBString(textWrongRoleName));
    }
    return 0;
}
