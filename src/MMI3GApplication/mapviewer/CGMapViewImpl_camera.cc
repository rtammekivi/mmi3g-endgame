/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-builtin -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CMapPerspectiveC1Efffff=0x08d31520 _ZN9CGMapAreaC1ERKS_=0x08121ba0 __fpscr_values=0x09a61230 */
#include "CGMapViewImpl.h"
#include "CHBTrace.h"

double sqrt(double value) __asm__("FUN_08048dcc");
double atan(double value) __asm__("FUN_0804bee8");
double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
inline double sin(double angle) { return _Sin(angle, 0); }
inline double cos(double angle) { return _Sin(angle, 1); }

extern const char mapViewImplFile[] __asm__("s_098349e0");
extern const char mapModeFormat[] __asm__("s_098349a4");
extern const char scaleFormat[] __asm__("s_098349f4");
extern const char centerOffsetFormat[] __asm__("s_09834a08");
extern const char rotationFormat[] __asm__("s_09834a20");
extern const char cameraFormat[] __asm__("s_09834a2c");
extern const char dragCameraFormat[] __asm__("s_09834a70");
extern const char curveScrollingFormat[] __asm__("s_09834c48");
extern const char scrollToFormat[] __asm__("s_09834d1c");
extern const char trueText[] __asm__("s_09834d0c");
extern const char falseText[] __asm__("s_09834d14");
extern const CHBTraceInfo setMapModeTrace __asm__("d_09d0f094");
extern const CHBTraceInfo setScaleTrace __asm__("d_09d0ee9c");
extern const CHBTraceInfo setCenterOffsetTrace __asm__("d_09d0ee90");
extern const CHBTraceInfo setRotationTrace __asm__("d_09d0f088");
extern const CHBTraceInfo setCameraTrace __asm__("d_09d0f07c");
extern const CHBTraceInfo dragCameraTrace __asm__("d_09d0f070");
extern const CHBTraceInfo startCurveScrollingTrace __asm__("d_09d0ef8c");
extern const CHBTraceInfo scrollToPixelTrace __asm__("d_09d0ef5c");
extern const CHBTraceInfo scrollToPositionTrace __asm__("d_09d0ef68");

void CGMapViewImpl::requestSetMapMode(const int &mode)
{
    CHBTrace trace(&setMapModeTrace);
    trace.info(mapModeFormat, mode);
    if (!m_server.isConnected())
        hbAssertFailed(234, mapViewImplFile);
    if (m_viewMode != mode) {
        switch (mode) {
        case 0:
            if (m_carPosition && m_follower) {
                m_carPosition->setChanged();
                m_view->setCarFollowing(1);
                m_follower->start(1, 0);
            }
            break;
        case 1:
            if (m_carPosition && m_follower) {
                m_carPosition->setChanged();
                m_view->setCarFollowing(0);
                m_follower->stop();
            }
            break;
        case 2:
            if (m_carPosition && m_follower) {
                m_carPosition->setChanged();
                m_view->setCarFollowing(1);
                m_follower->stop();
            }
            break;
        case 3:
            if (m_carPosition && m_follower) {
                m_carPosition->setChanged();
                m_view->setCarFollowing(1);
                m_follower->stop();
            }
            break;
        case 5:
            if (m_carPosition && m_follower) {
                m_carPosition->setChanged();
                m_view->setCarFollowing(1);
                m_follower->stop();
            }
            break;
        }
        m_viewMode = mode;
        m_view->mapModeChanged(m_viewMode);
    }
}

void CGMapViewImpl::requestSetScale(const float &scale)
{
    CHBTrace trace(&setScaleTrace);
    trace.info(scaleFormat, scale);
    if (!m_server.isConnected())
        hbAssertFailed(316, mapViewImplFile);
    if (!m_viewMode)
        hbAssertFailed(317, mapViewImplFile);
    if (scale == 0)
        hbAssertFailed(318, mapViewImplFile);
    m_view->setScale(scale);
}

void CGMapViewImpl::requestSetCenterOffset(const CGMapPosition &offset)
{
    CHBTrace trace(&setCenterOffsetTrace);
    double x = offset.m_x;
    double y = offset.m_y;
    trace.info(centerOffsetFormat, x, y);
    if (!m_server.isConnected())
        hbAssertFailed(335, mapViewImplFile);
    m_view->setCenterOffset(offset);
}

void CGMapViewImpl::requestStorePerspective()
{
    if (m_perspectives) {
        CMapPerspective perspective(m_view->projection().angle(), m_view->projection().distance(), m_view->projection().nearPlane(),
                                    m_view->projection().farPlane(), m_view->projection().range());
        m_perspectives->add(int(m_view->projection().camera().m_scale), perspective);
    }
}

void CGMapViewImpl::requestSetRotation(const short &rotation)
{
    CHBTrace trace(&setRotationTrace);
    trace.info(rotationFormat, rotation);
    if (!m_server.isConnected())
        hbAssertFailed(365, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(366, mapViewImplFile);
    m_view->setRotation(rotation);
}

void CGMapViewImpl::requestSetCamera(const CGMapViewCamera &camera)
{
    CHBTrace trace(&setCameraTrace);
    double x = camera.m_center.m_x;
    double y = camera.m_center.m_y;
    short rotation = camera.m_rotation;
    trace.info(cameraFormat, x, y, rotation, camera.m_scale);
    if (!m_server.isConnected())
        hbAssertFailed(380, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(381, mapViewImplFile);
    if (camera.m_scale == 0)
        hbAssertFailed(382, mapViewImplFile);
    m_view->setCamera(camera, 0);
}

void CGMapViewImpl::requestDragCamera(const CGMapViewCamera &camera)
{
    CHBTrace trace(&dragCameraTrace);
    double x = camera.m_center.m_x;
    double y = camera.m_center.m_y;
    short rotation = camera.m_rotation;
    trace.info(dragCameraFormat, x, y, rotation, camera.m_scale);
    if (!m_server.isConnected())
        hbAssertFailed(400, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(401, mapViewImplFile);
    if (camera.m_scale == 0)
        hbAssertFailed(402, mapViewImplFile);
    m_view->setCamera(camera, 1);
}

void CGMapViewImpl::requestStartCurveScrolling(const unsigned short &angle, const unsigned short &interval, const unsigned short &automaticInterval, const double &curveFactor, const double &stepSize, const unsigned short &maximumSpeed)
{
    CHBTrace trace(&startCurveScrollingTrace);
    trace.info(curveScrollingFormat, angle, interval, automaticInterval, curveFactor, stepSize, maximumSpeed);
    if (!m_server.isConnected())
        hbAssertFailed(698, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(699, mapViewImplFile);
    if (m_curveScroller) {
        if (m_curveScroller->isActive()) {
            m_curveScroller->cancel();
            m_curveScroller->start(angle * atan(1) / 45, interval, automaticInterval, curveFactor, stepSize, 1, maximumSpeed);
        } else
            m_curveScroller->start(angle * atan(1) / 45, interval, automaticInterval, curveFactor, stepSize, 0, maximumSpeed);
        m_curveScroller->run();
    }
}

void CGMapViewImpl::requestScrollToPixel(const CGMapPosition &position, const int &isSoft, const unsigned short &speed, const unsigned short &automaticInterval, const unsigned short &interval, const double &curveFactor, const double &stepSize)
{
    CHBTrace trace(&scrollToPixelTrace);
    double left = position.m_x;
    double top = position.m_y;
    trace.info(scrollToFormat, left, top, isSoft == 1 ? trueText : falseText, speed, automaticInterval, interval, curveFactor, stepSize);
    if (!m_server.isConnected())
        hbAssertFailed(807, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(808, mapViewImplFile);
    double x = position.m_x;
    const CGMapArea &viewport = m_view->projection().viewport();
    x -= viewport.m_width * 0.5;
    double y = position.m_y;
    y -= viewport.m_height * 0.5;
    double distance = sqrt(x * x + y * y);
    double angle = 0;
    if (distance == 0)
        return;
    if (y == 0 && x > 0)
        angle = atan(1) * 2;
    else if (y == 0 && x < 0)
        angle = atan(1) * 6;
    else if (x == 0 && y > 0)
        angle = atan(1) * 4;
    else if (x == 0 && y < 0)
        angle = 0;
    else if (x < 0 && y <= 0)
        angle = atan(1) * 6 + atan(y / x);
    else if (x > 0 && y <= 0)
        angle = atan(1) * 2 - atan(-y / x);
    else if (x > 0 && y > 0)
        angle = atan(1) * 2 + atan(y / x);
    else if (x < 0 && y > 0)
        angle = atan(1) * 6 - atan(y / -x);
    else if (x == 0 && y <= 0)
        angle = 0;
    if (isSoft && m_curveScroller) {
        m_curveScroller->start(angle, interval, automaticInterval, curveFactor, stepSize, m_curveScroller == 0, speed);
        m_curveScroller->setDistance(distance);
    } else {
        CGMapPosition direction(0, 0);
        direction.setX(sin(angle) * speed);
        direction.setY(cos(angle) * speed);
        if (m_scroller)
            m_scroller->scroll(direction, angle, distance, automaticInterval);
    }
}

void CGMapViewImpl::requestScrollToPosition(const CGMapPosition &position, const int &isSoft, const unsigned short &speed, const unsigned short &automaticInterval, const unsigned short &interval, const double &curveFactor, const double &stepSize)
{
    CHBTrace trace(&scrollToPositionTrace);
    double x = position.m_x;
    double y = position.m_y;
    trace.info(scrollToFormat, x, y, isSoft == 1 ? trueText : falseText, speed, automaticInterval, interval, curveFactor, stepSize);
    if (!m_server.isConnected())
        hbAssertFailed(911, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(912, mapViewImplFile);
    const CGMapViewCamera &camera = m_view->currentCamera();
    CGMapPosition offset(position.m_x - camera.m_center.m_x, position.m_y - camera.m_center.m_y);
    double scale = m_view->projection().toPixels(camera.m_scale);
    offset.m_x *= scale;
    offset.m_y = -(offset.m_y * scale);
    CGMapArea viewport(m_view->projection().viewport());
    double left = offset.m_x;
    left += viewport.m_width * 0.5;
    offset.setX(left);
    double top = offset.m_y;
    top += viewport.m_height * 0.5;
    offset.setY(top);
    requestScrollTo(offset, isSoft, speed, automaticInterval, interval, curveFactor, stepSize);
}

void CGMapViewImpl::requestShowFlags(const int &isVisible)
{
    if (!m_server.isConnected())
        hbAssertFailed(1592, mapViewImplFile);
    m_view->setFlagsVisible(isVisible);
}

void CGMapViewImpl::setVisibleNameCount(const unsigned short &count)
{
    if (count != m_visibleNameCount) {
        m_visibleNameCount = count;
        unsigned visible = m_nameCount;
        if (visible > m_visibleNameCount)
            visible = m_visibleNameCount;
        m_view->showNames(m_names, visible);
    }
}
