/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGMapViewImpl.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char mapViewImplFile[] __asm__("s_098349e0");
extern const char orientationFormat[] __asm__("s_09834ac8");
extern const char startScrollingFormat[] __asm__("s_09834ae4");
extern const char startStyledScrollingFormat[] __asm__("s_09834b28");
extern const char stopScrollingText[] __asm__("s_09834b78");
extern const char attributesFormat[] __asm__("s_09834b98");
extern const char descriptorsFormat[] __asm__("s_09834bdc");
extern const char routeDemoFormat[] __asm__("s_09834c20");
extern const char rotationFormat[] __asm__("s_09834ce4");
extern const char circleFormat[] __asm__("s_09834de4");
extern const char rectangleFormat[] __asm__("s_09834e00");
extern const char noShapeText[] __asm__("s_09834e2c");
extern const char textFormat[] __asm__("s_09834e34");
extern const char viewportFormat[] __asm__("s_09834e5c");
extern const char visibleAreaFormat[] __asm__("s_09834e88");
extern const char circleMarkerFormat[] __asm__("s_09834ebc");
extern const char areaMarkerFormat[] __asm__("s_09834ed8");
extern const char serverStateFormat[] __asm__("s_09834f68");
extern const char trueText[] __asm__("s_09834d0c");
extern const char falseText[] __asm__("s_09834d14");
extern const char propertyFormat[] __asm__("s_09834f88");
extern const CHBTraceInfo setOrientationTrace __asm__("d_09d0f058");
extern const CHBTraceInfo startScrollingTrace __asm__("d_09d0f04c");
extern const CHBTraceInfo startStyledScrollingTrace __asm__("d_09d0edac");
extern const CHBTraceInfo stopScrollingTrace __asm__("d_09d0f040");
extern const CHBTraceInfo setAttributesTrace __asm__("d_09d0eed8");
extern const CHBTraceInfo setDescriptorsTrace __asm__("d_09d0eecc");
extern const CHBTraceInfo startRouteDemoTrace __asm__("d_09d0eec0");
extern const CHBTraceInfo showRouteDemoTrace __asm__("d_09d0eeb4");
extern const CHBTraceInfo stopCurveScrollingTrace __asm__("d_09d0ef80");
extern const CHBTraceInfo startRotationTrace __asm__("d_09d0ef38");
extern const CHBTraceInfo stopRotationTrace __asm__("d_09d0ef2c");
extern const CHBTraceInfo setMarkerStyleTrace __asm__("d_09d0edf4");
extern const CHBTraceInfo insertTextTrace __asm__("d_09d0ee54");
extern const CHBTraceInfo moveViewportTrace __asm__("d_09d0eff8");
extern const CHBTraceInfo setVisibleAreaTrace __asm__("d_09d0efe0");
extern const CHBTraceInfo hideTrace __asm__("d_09d0efc8");
extern const CHBTraceInfo insertCircleTrace __asm__("d_09d0ede8");
extern const CHBTraceInfo insertAreaTrace __asm__("d_09d0eddc");
extern const CHBTraceInfo serverStateTrace __asm__("d_09d0ed1c");
extern const CHBTraceInfo propertyChangedTrace __asm__("d_09d0ece0");

void CGMapViewImpl::requestSetOrientation(const int &orientation)
{
    CHBTrace trace(&setOrientationTrace);
    trace.info(orientationFormat, orientation);
    if (!m_server.isConnected())
        hbAssertFailed(518, mapViewImplFile);
    if (!m_viewMode)
        hbAssertFailed(519, mapViewImplFile);
    orientationUpdated(orientation);
    m_view->setOrientationIfChanged(orientation);
}

void CGMapViewImpl::requestStartScrolling(const CGMapPoint &direction, const unsigned &interval)
{
    CHBTrace trace(&startScrollingTrace);
    int x = direction.m_x;
    int y = direction.m_y;
    trace.info(startScrollingFormat, x, y, interval);
    if (!m_server.isConnected())
        hbAssertFailed(537, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(538, mapViewImplFile);
    if (m_scroller)
        m_scroller->start(CGMapPosition(direction.m_x, direction.m_y), interval);
}

void CGMapViewImpl::requestStartStyledScrolling(const int &style, const CGMapPoint &direction)
{
    CHBTrace trace(&startStyledScrollingTrace);
    int x = direction.m_x;
    int y = direction.m_y;
    trace.info(startStyledScrollingFormat, x, y, style);
    if (!m_server.isConnected())
        hbAssertFailed(555, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(556, mapViewImplFile);
    if (m_scroller)
        m_scroller->start(direction, style);
}

void CGMapViewImpl::requestStopScrolling()
{
    CHBTrace trace(&stopScrollingTrace);
    trace.info(stopScrollingText);
    if (!m_server.isConnected())
        hbAssertFailed(571, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(572, mapViewImplFile);
    if (m_scroller)
        m_scroller->stop();
    positionUpdated(m_view->currentCamera().center());
}

void CGMapViewImpl::requestSetAttributes(const int &count, const int &resetOthers, const int &isFromCar, const int &isAutomatic)
{
    CHBTrace trace(&setAttributesTrace);
    int size = count;
    trace.info(attributesFormat, size, resetOthers, isFromCar, isAutomatic);
    if (!m_server.isConnected())
        hbAssertFailed(595, mapViewImplFile);
    m_view->filter().setAttributes(&count, resetOthers, isFromCar, isAutomatic);
}

void CGMapViewImpl::requestSetDescriptors(const int &count, const int &resetOthers, const int &isFromCar, const int &isAutomatic)
{
    CHBTrace trace(&setDescriptorsTrace);
    int size = count;
    trace.info(descriptorsFormat, size, resetOthers, isFromCar, isAutomatic);
    if (!m_server.isConnected())
        hbAssertFailed(615, mapViewImplFile);
    m_view->filter().setDescriptors(&count, resetOthers, isFromCar, isAutomatic);
}

void CGMapViewImpl::requestStartRouteDemo(const void *route, const int &start, const int &distance, const int &isPassingCar)
{
    CHBTrace trace(&startRouteDemoTrace);
    trace.info(routeDemoFormat, start, distance, isPassingCar);
    if (!m_server.isConnected())
        hbAssertFailed(634, mapViewImplFile);
    if (m_viewMode != 5)
        hbAssertFailed(635, mapViewImplFile);
    if (m_routeDemo)
        m_routeDemo->start(route, start, distance, isPassingCar);
}

void CGMapViewImpl::requestShowRouteDemo(const void *route, const int &start, const int &distance, const int &speed)
{
    CHBTrace trace(&showRouteDemoTrace);
    if (!m_server.isConnected())
        hbAssertFailed(653, mapViewImplFile);
    if (m_viewMode != 5)
        hbAssertFailed(654, mapViewImplFile);
    if (m_routeDemo)
        m_routeDemo->show(route, start, distance, speed, m_view->isNorthUp());
}

void CGMapViewImpl::requestStopCurveScrolling()
{
    CHBTrace trace(&stopCurveScrollingTrace);
    if (!m_server.isConnected())
        hbAssertFailed(739, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(740, mapViewImplFile);
    if (m_curveScroller)
        m_curveScroller->stop();
    positionUpdated(m_view->currentCamera().center());
}

void CGMapViewImpl::requestStartRotation(const short &angle, const unsigned &interval)
{
    CHBTrace trace(&startRotationTrace);
    trace.info(rotationFormat, angle, interval);
    if (!m_server.isConnected())
        hbAssertFailed(760, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(761, mapViewImplFile);
    if (m_rotator)
        m_rotator->start(angle, interval);
}

void CGMapViewImpl::requestStopRotation()
{
    CHBTrace trace(&stopRotationTrace);
    if (!m_server.isConnected())
        hbAssertFailed(776, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(777, mapViewImplFile);
    if (m_rotator)
        m_rotator->stop();
    positionUpdated(m_view->currentCamera().center());
}

void CGMapViewImpl::requestSetMarkerStyle(const CGMapShape &shape, const int &style)
{
    CHBTrace trace(&setMarkerStyleTrace);
    if (trace.isEnabled(8)) {
        if (shape.m_type == 0)
            trace.info(circleFormat, shape.m_left, shape.m_top, shape.m_right, style);
        else if (shape.m_type == 1)
            trace.info(rectangleFormat, shape.m_left, shape.m_top, shape.m_right, shape.m_bottom, style);
        else
            trace.info(noShapeText);
    }
    int id = style;
    m_view->setMarkerStyle((int)&shape, (int)&id);
    markerStyleUpdated(id);
}

void CGMapViewImpl::requestInsertText(const int &higherId, const int &lowerId, const CGMapPoint &position, const int &category, const int &width, const int &height, const int &style, const unsigned short &rotation)
{
    CHBTrace trace(&insertTextTrace);
    trace.info(textFormat, higherId, lowerId);
    if (!m_server.isConnected())
        hbAssertFailed(1118, mapViewImplFile);
    m_view->insertText(higherId, lowerId, category, position, width, height, style, rotation);
}

void CGMapViewImpl::requestMoveViewport(const CGMapArea &area)
{
    CHBTrace trace(&moveViewportTrace);
    int x = area.m_origin.m_x;
    int y = area.m_origin.m_y;
    int height = area.m_height;
    int width = area.m_width;
    trace.info(viewportFormat, x, y, height, width);
    if (!m_server.isConnected())
        hbAssertFailed(1186, mapViewImplFile);
    m_view->setViewport(area, 0);
    if (!m_viewMode)
        m_view->filter().update();
}

void CGMapViewImpl::requestSetVisibleArea(const CGMapPoint &origin, const CGMapPoint &corner)
{
    CHBTrace trace(&setVisibleAreaTrace);
    int left = origin.m_x;
    int top = origin.m_y;
    int right = corner.m_x;
    int bottom = corner.m_y;
    trace.info(visibleAreaFormat, left, top, right, bottom);
    if (!m_server.isConnected())
        hbAssertFailed(1207, mapViewImplFile);
    CGMapPoint first(origin.m_x, origin.m_y);
    CGMapPoint last = corner;
    m_view->setArea(first, last);
    if (!m_viewMode)
        m_view->filter().update();
}

void CGMapViewImpl::requestHide()
{
    CHBTrace trace(&hideTrace);
    if (!m_server.isConnected())
        hbAssertFailed(1235, mapViewImplFile);
    if (!m_view->isUpdateEnabled())
        hbAssertFailed(1237, mapViewImplFile);
    m_view->show(0, 0);
    sendHidden(m_view->currentCamera());
}

void CGMapViewImpl::requestInsertCircle(const CGMapPoint &center, const int &y, const int &diameter, const int &color, const int &style)
{
    CHBTrace trace(&insertCircleTrace);
    trace.info(circleMarkerFormat, center.m_x, y, diameter, color, style);
    if (!m_server.isConnected())
        hbAssertFailed(1336, mapViewImplFile);
    int request = newRequest();
    m_view->insertCircle(shapeListener(), request, center.m_x, y, diameter, color, style);
}

void CGMapViewImpl::requestInsertArea(const CGMapArea &area, const int &color, const int &style)
{
    CHBTrace trace(&insertAreaTrace);
    int left = area.m_origin.m_x;
    int top = area.m_origin.m_y;
    int right = left + area.m_width;
    int bottom = top + area.m_height;
    trace.info(areaMarkerFormat, left, top, right, bottom, color, style);
    if (!m_server.isConnected())
        hbAssertFailed(1358, mapViewImplFile);
    int request = newRequest();
    m_view->insertArea(shapeListener(), request, area, color, style);
}

int CGMapViewImpl::serverState() const
{
    CHBTrace trace(&serverStateTrace);
    if (m_follower) {
        trace.info(serverStateFormat, !m_view->isMapDataMissing() ? trueText : falseText, !m_view->isWindowManagerMissing() ? trueText : falseText);
        int isAvailable = 0;
        if (!m_view->isMapDataMissing() && !m_view->isWindowManagerMissing())
            isAvailable = 1;
        return isAvailable;
    }
    return 0;
}

void CGMapViewImpl::viewPropertyChanged(const unsigned &properties)
{
    CHBTrace trace(&propertyChangedTrace);
    trace.info(propertyFormat, properties);
    if (properties >> 2 & 1)
        scaleUpdated(m_view->currentCamera().m_scale);
    if (properties >> 1 & 1)
        rotationUpdated(m_view->currentCamera().m_rotation);
    if (properties & 1)
        enabledUpdated(m_view->isEnabled());
    if (properties >> 3 & 1) {
        if (m_scroller && !m_scroller->isActive() && m_curveScroller && !m_curveScroller->isActive())
            positionUpdated(m_view->currentCamera().center());
    }
}
