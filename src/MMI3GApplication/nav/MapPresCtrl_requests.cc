/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN10SGViewPortC1Ev=0x08d663f4 _ZN10SGPositionC1Ev=0x08340410 _ZN10SGPositionD1Ev=0x0834043a _ZN11CViewFreezeC1Eii=0x08560a88 __fpscr_values=0x09a61230 __sdivsi3_i4=0x08048e3c */
#include "MapPresCtrl.h"

extern const CHBTraceInfo traceSendMapRotation __asm__("d_09ce047c");
extern const CHBTraceInfo traceSetScreenViewport __asm__("d_09ce0704");
extern const CHBTraceInfo traceSetViewType __asm__("d_09ce06bc");
extern const CHBTraceInfo traceSetMapPosition __asm__("d_09ce06a4");
extern const CHBTraceInfo traceSetZoomLevel __asm__("d_09ce0680");
extern const CHBTraceInfo traceSetOrientation __asm__("d_09ce0668");
extern const CHBTraceInfo traceSetCarPosition __asm__("d_09ce0638");
extern const CHBTraceInfo traceSetType3D __asm__("d_09ce05c0");
extern const CHBTraceInfo traceManoeuvreView __asm__("d_09ce059c");
extern const CHBTraceInfo traceBlockSegments __asm__("d_09ce0548");
extern const CHBTraceInfo traceRouteBrowserPosition __asm__("d_09ce04c4");
extern const CHBTraceInfo traceStartScroll __asm__("d_09ce0614");
extern const CHBTraceInfo traceRequestViewFreeze __asm__("d_09ce06ec");
extern const char sMapPresCtrlSendMapRotationI[] __asm__("s_0955de9c");
extern const char sDiffXDDiffYDKordXDKordYD[] __asm__("s_0955df3c");
extern const char sMapPresCtrlRequestSetScreenViewportViewIndexDScreenViewPortS[] __asm__("s_0955df68");
extern const char sMapPresCtrlRequestSetViewTypeViewTypeD[] __asm__("s_0955e06c");
extern const char sMapPresCtrlRequestSetViewTypeUnhandledViewType[] __asm__("s_0955e09c");
extern const char sMapPresCtrlRequestSetMapPositionPositionSWGS84DD[] __asm__("s_0955e0d0");
extern const char sMapPresCtrlRequestSetZoomLevelZoomLevelFZoomIndexI[] __asm__("s_0955e150");
extern const char sMapPresCtrlRequestSetOrientationOrientationHeadingUp[] __asm__("s_0955e1c0");
extern const char sMapPresCtrlRequestSetOrientationOrientationNorthUp[] __asm__("s_0955e1fc");
extern const char sMapPresCtrlRequestSetOrientationOrientationPointUpPointXYDD[] __asm__("s_0955e238");
extern const char sMapPresCtrlRequestSetOrientationOrientationTargetUp[] __asm__("s_0955e288");
extern const char sMapPresCtrlRequestSetOrientationUnknownUnhandledOrientationD[] __asm__("s_0955e2c4");
extern const char sMapPresCtrlRequestSetCarPositionScreenCarPositionDD[] __asm__("s_0955e30c");
extern const char sMapPresCtrlRequestSetType3DEnableD[] __asm__("s_0955e498");
extern const char sMapPresCtrlRequestSetType3DMapTypeDUnknown[] __asm__("s_0955e4c4");
extern const char sMapPresCtrlNoViewAvailableForViewtypeD[] __asm__("s_0955e600");
extern const char sMapPresCtrlRequestHideManoeuvreViewHidesViewD[] __asm__("s_0955e630");
extern const char sMapPresCtrlRequestHideManoeuvreViewNoManeuverviewActive[] __asm__("s_0955e668");
extern const char sMapPresCtrlRequestHideManoeuvreViewWrongTypeForCurrentManoeuvre[] __asm__("s_0955e6a8");
extern const char sMapPresCtrlRequestRBBlockSegmentsBlockTheSelectedSegments[] __asm__("s_0955e860");
extern const char sMapPresCtrlRequestRBBlockSegmentsIgnoredBecauseMapNotInRouteBrowserMode[] __asm__("s_0955e8a4");
extern const char sMapPresCtrlRequestRBSetPositionStartScrollFromDestination[] __asm__("s_0955eb14");
extern const char sMapPresCtrlRequestRBSetPositionStartScrollFromCarPosition[] __asm__("s_0955eb58");
extern const char sMapPresCtrlRequestStartScrollToDirectionCurveScrollDirectionUi[] __asm__("s_0955ed20");
extern const char sMapPresCtrlRequestViewFreezeViewIndexIFreezeI[] __asm__("s_0955fd6c");
extern const char sMapPresCtrlRequestViewFreezeIgnoredOnlyAllowedForMap[] __asm__("s_0955fda8");

void MapPresCtrl::sendMapRotation()
{
    m_rotationState = 1;
    setRotation(m_rotation);
    CHBTrace trace(&traceSendMapRotation);
    if (trace.isEnabled(64))
        trace.debug(sMapPresCtrlSendMapRotationI, m_rotation);
    if (!m_rotationTimer.isRunning())
        m_rotationTimer.start(1000, 1);
}

CHBString MapPresCtrl::toString(const ScreenViewPort &viewPort)
{
    CHBString text;
    text.format(sDiffXDDiffYDKordXDKordYD, viewPort.m_width, viewPort.m_height, viewPort.m_x,
                viewPort.m_y);
    return text;
}

void MapPresCtrl::requestSetScreenViewport(const unsigned char &view, const ScreenViewPort &viewPort)
{
    CHBTrace trace(&traceSetScreenViewport);
    if (trace.isEnabled(64))
        trace.debug(sMapPresCtrlRequestSetScreenViewportViewIndexDScreenViewPortS, view,
                    toString(viewPort).c_str());
    SGViewPort target;
    target.m_width = viewPort.m_width;
    target.m_height = viewPort.m_height;
    target.m_x = viewPort.m_x;
    target.m_y = viewPort.m_y;
    setScreenViewPort(view, target, m_viewPort);
}

void MapPresCtrl::requestSetViewType(const int &viewType)
{
    CHBTrace trace(&traceSetViewType);
    trace.info(sMapPresCtrlRequestSetViewTypeViewTypeD, viewType);
    int type;
    switch (viewType) {
    case 0:
        type = 0;
        break;
    case 2:
        type = 2;
        break;
    case 1:
        type = 1;
        break;
    default:
        trace.warning(sMapPresCtrlRequestSetViewTypeUnhandledViewType);
        type = 3;
        break;
    }
    setViewType(type);
}

void MapPresCtrl::requestSetMapPosition(const MapPosition &position)
{
    CHBTrace trace(&traceSetMapPosition);
    SGPosition target;
    target.setLongitude(position.m_longitude);
    target.setLatitude(position.m_latitude);
    if (trace.isEnabled(64))
        trace.debug(sMapPresCtrlRequestSetMapPositionPositionSWGS84DD, target.toString().c_str(),
                    target.longitude(), target.latitude());
    setPosition(target);
}

void MapPresCtrl::requestSetZoomLevel(const float &zoomLevel, const int &zoomIndex)
{
    CHBTrace trace(&traceSetZoomLevel);
    trace.info(sMapPresCtrlRequestSetZoomLevelZoomLevelFZoomIndexI, zoomLevel, zoomIndex);
    setZoomLevel(zoomLevel * 0.6072885f, zoomIndex);
}

void MapPresCtrl::requestSetOrientation(const int &orientation, const ScreenPoint &point)
{
    CHBTrace trace(&traceSetOrientation);
    int mode;
    switch (orientation) {
    case 0:
        trace.info(sMapPresCtrlRequestSetOrientationOrientationHeadingUp);
        mode = 0;
        break;
    case 2:
        trace.info(sMapPresCtrlRequestSetOrientationOrientationNorthUp);
        mode = 2;
        break;
    case 3:
        trace.info(sMapPresCtrlRequestSetOrientationOrientationPointUpPointXYDD, point.m_x, point.m_y);
        mode = 3;
        break;
    case 1:
        trace.info(sMapPresCtrlRequestSetOrientationOrientationTargetUp);
        mode = 1;
        break;
    default:
        trace.warning(sMapPresCtrlRequestSetOrientationUnknownUnhandledOrientationD, orientation);
        mode = 0;
        break;
    }
    setOrientation(mode, SGPosition());
}

void MapPresCtrl::requestSetCarPosition(const ScreenPoint &position)
{
    CHBTrace trace(&traceSetCarPosition);
    trace.info(sMapPresCtrlRequestSetCarPositionScreenCarPositionDD, position.m_x, position.m_y);
    unsigned short x = position.m_x * 100 / m_screenWidth;
    unsigned short y = position.m_y * 100 / m_screenHeight;
    setCarPosition(x, y);
}

void MapPresCtrl::requestSetType3D(const int &mapType)
{
    CHBTrace trace(&traceSetType3D);
    trace.info(sMapPresCtrlRequestSetType3DEnableD, mapType);
    int type;
    switch (mapType) {
    case 1:
        type = 1;
        break;
    case 0:
        type = 0;
        break;
    case 3:
        type = 3;
        break;
    case 2:
        type = 2;
        break;
    default:
        trace.warning(sMapPresCtrlRequestSetType3DMapTypeDUnknown, mapType);
        type = 1;
        break;
    }
    setMapType(type);
}

void MapPresCtrl::showView(int viewType, int visible)
{
    CHBTrace trace(&traceManoeuvreView);
    if (m_viewIndices[viewType] != -1)
        setVisible(m_viewIndices[viewType], visible);
    else
        trace.error(sMapPresCtrlNoViewAvailableForViewtypeD, viewType);
}

void MapPresCtrl::requestHideManoeuvreView()
{
    CHBTrace trace(&traceManoeuvreView);
    trace.info(sMapPresCtrlRequestHideManoeuvreViewHidesViewD, m_manoeuvreView);
    switch (m_manoeuvreView) {
    case MANOEUVRE_VIEW_NONE:
        trace.warning(sMapPresCtrlRequestHideManoeuvreViewNoManeuverviewActive);
        break;
    case MANOEUVRE_VIEW_FIRST:
        showView(1, 0);
        break;
    case MANOEUVRE_VIEW_SECOND:
        showView(2, 0);
        break;
    case MANOEUVRE_VIEW_THIRD:
        showView(3, 0);
        break;
    default:
        trace.warning(sMapPresCtrlRequestHideManoeuvreViewWrongTypeForCurrentManoeuvre);
        break;
    }
    m_manoeuvreView = MANOEUVRE_VIEW_NONE;
}

void MapPresCtrl::requestRBBlockSegments()
{
    CHBTrace trace(&traceBlockSegments);
    if (m_mode == 8) {
        if (trace.isEnabled(64))
            trace.debug(sMapPresCtrlRequestRBBlockSegmentsBlockTheSelectedSegments);
        m_locations.block(&m_browser.state()->m_segments);
    } else {
        if (trace.isEnabled(64))
            trace.debug(sMapPresCtrlRequestRBBlockSegmentsIgnoredBecauseMapNotInRouteBrowserMode);
    }
}

void MapPresCtrl::requestRBSetPosition(const int &origin)
{
    CHBTrace trace(&traceRouteBrowserPosition);
    if (origin == 0) {
        trace.info(sMapPresCtrlRequestRBSetPositionStartScrollFromDestination);
        scrollRoute(-1, 1, 0, 0);
    } else {
        trace.info(sMapPresCtrlRequestRBSetPositionStartScrollFromCarPosition);
        scrollRoute(1, 2, 0, 0);
    }
}

void MapPresCtrl::requestStartScrollToDirection(const unsigned short &direction)
{
    CHBTrace trace(&traceStartScroll);
    trace.info(sMapPresCtrlRequestStartScrollToDirectionCurveScrollDirectionUi, direction);
    m_scrollDirection = direction;
    scroll();
    if (!m_scrollTimer.isRunning())
        m_scrollTimer.start(m_scrollSettings.m_delay, 2);
}

void MapPresCtrl::requestViewFreeze(const unsigned char &view, const int &freeze)
{
    CHBTrace trace(&traceRequestViewFreeze);
    trace.info(sMapPresCtrlRequestViewFreezeViewIndexIFreezeI, view, freeze);
    if (view == m_viewIndices[0]) {
        m_viewFreezes.append(CViewFreeze(freeze, 0));
        setFrozen(view, freeze);
    } else {
        trace.warning(sMapPresCtrlRequestViewFreezeIgnoredOnlyAllowedForMap);
    }
}
