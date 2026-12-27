/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Z18pthread_mutex_lockPi=0x0804c770 _Z20pthread_mutex_unlockPi=0x0804bd28 */
#include "CGMapViewImpl.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char viewportFormat[] __asm__("s_09834e5c");
extern const char scaleFormat[] __asm__("s_09834f9c");
extern const char availableFormat[] __asm__("s_09835008");
extern const char viewportPositionFormat[] __asm__("s_09835070");
extern const char succeededFormat[] __asm__("s_098350f8");
extern const char intervalFormat[] __asm__("s_09835120");
extern const char positionFormat[] __asm__("s_09834dc8");
extern const char perspectiveFormat[] __asm__("s_09834f00");
extern const char mapViewImplFile[] __asm__("s_098349e0");
extern const CHBTraceInfo showAreaTrace __asm__("d_09d0ee00");
extern const CHBTraceInfo setViewportTrace __asm__("d_09d0efec");
extern const CHBTraceInfo showTrace __asm__("d_09d0efbc");
extern const CHBTraceInfo showAnimatedTrace __asm__("d_09d0efb0");
extern const CHBTraceInfo cancelDrawingTrace __asm__("d_09d0efa4");
extern const CHBTraceInfo cameraTrace __asm__("d_09d0ef50");
extern const CHBTraceInfo setThemeTrace __asm__("d_09d0ee6c");
extern const CHBTraceInfo transitionTrace __asm__("d_09d0ef74");
extern const CHBTraceInfo scaleChangedTrace __asm__("d_09d0ed94");
extern const CHBTraceInfo mapAvailableTrace __asm__("d_09d0ed58");
extern const CHBTraceInfo viewportChangedTrace __asm__("d_09d0ed4c");
extern const CHBTraceInfo mapModeChangedTrace __asm__("d_09d0ee24");
extern const CHBTraceInfo insertMarkerTrace __asm__("d_09d0ee30");
extern const CHBTraceInfo setIntervalTrace __asm__("d_09d0edc4");
extern const CHBTraceInfo setPositionTrace __asm__("d_09d0f034");
extern const CHBTraceInfo setPerspectiveTrace __asm__("d_09d0eef0");
extern const CHBTraceInfo showRegionTrace __asm__("d_09d0ee60");

static inline int selectFlag(int isSet, int flag)
{
    return isSet ? flag : 0;
}

static inline int addFlag(int flags, const int &isSet, int flag)
{
    if (isSet)
        flags |= flag;
    return flags;
}

void CGMapViewImpl::requestShowRegion(const int &left, const int &top, const int &size, const int &isLarge, const int &isAnimated)
{
    CHBTrace trace(&showRegionTrace);
    if (!m_server.isConnected())
        hbAssertFailed(1053, mapViewImplFile);
    unsigned flags = selectFlag(isLarge, 64);
    flags = addFlag(flags, isAnimated, 1);
    flags |= isAnimated ? 514 : 512;
    m_view->showArea(left, top, size, flags);
}

void CGMapViewImpl::requestSetMarkerPriority(int id, const int &priority)
{
    if (!m_server.isConnected())
        hbAssertFailed(1065, mapViewImplFile);
    m_view->setMarkerPriority(id, priority);
}

void CGMapViewImpl::requestClearRoutes()
{
    if (!m_server.isConnected())
        hbAssertFailed(1071, mapViewImplFile);
    m_view->clearRoutes();
}

void CGMapViewImpl::requestClearFlags()
{
    if (!m_server.isConnected())
        hbAssertFailed(1077, mapViewImplFile);
    m_view->clearFlags();
}

void CGMapViewImpl::requestShowArea(const int &left, const int &top, const int &size, const int &margin)
{
    CHBTrace trace(&showAreaTrace);
    m_view->showArea(left, top, size, margin);
}

void CGMapViewImpl::requestSetViewport(const CGMapArea &area)
{
    CHBTrace trace(&setViewportTrace);
    int x = area.m_origin.m_x;
    int y = area.m_origin.m_y;
    int height = area.m_height;
    int width = area.m_width;
    trace.info(viewportFormat, x, y, height, width);
    if (!m_server.isConnected())
        hbAssertFailed(1172, mapViewImplFile);
    m_view->setViewport(area, 1);
}

void CGMapViewImpl::requestShow()
{
    CHBTrace trace(&showTrace);
    if (!m_server.isConnected())
        hbAssertFailed(1250, mapViewImplFile);
    if (m_view->isUpdateEnabled())
        hbAssertFailed(1253, mapViewImplFile);
    else
        m_view->show(1, 0);
}

void CGMapViewImpl::requestShowAnimated()
{
    CHBTrace trace(&showAnimatedTrace);
    if (!m_server.isConnected())
        hbAssertFailed(1264, mapViewImplFile);
    if (!m_view->isUpdateEnabled()) {
        m_view->show(1, 1);
    } else {
        hbAssertFailed(1267, mapViewImplFile);
        stateChanged();
    }
}

void CGMapViewImpl::requestCancelDrawing()
{
    CHBTrace trace(&cancelDrawingTrace);
    m_view->setDrawState(2);
    stateChanged();
}

void CGMapViewImpl::requestCamera()
{
    CHBTrace trace(&cameraTrace);
    if (!m_server.isConnected())
        hbAssertFailed(1297, mapViewImplFile);
    sendCamera(m_view->currentCamera());
}

void CGMapViewImpl::requestSetTheme(const int &theme)
{
    CHBTrace trace(&setThemeTrace);
    if (!m_server.isConnected())
        hbAssertFailed(1319, mapViewImplFile);
    m_view->setTheme(theme);
}

void CGMapViewImpl::requestSetMarkerPosition(int)
{
    if (!m_server.isConnected())
        hbAssertFailed(1372, mapViewImplFile);
    int request = newRequest();
    m_view->setMarkerPosition(m_marker, request);
}

void CGMapViewImpl::requestTransition()
{
    CHBTrace trace(&transitionTrace);
    if (!m_server.isConnected())
        hbAssertFailed(1534, mapViewImplFile);
    sendTransition(m_view->currentCamera());
}

void CGMapViewImpl::requestSetStyle(const int &style)
{
    if (!m_server.isConnected())
        hbAssertFailed(1558, mapViewImplFile);
    m_view->setStyle(style);
}

void CGMapViewImpl::requestSetMarkerVisible(int id, const int &isVisible)
{
    if (!m_server.isConnected())
        hbAssertFailed(1566, mapViewImplFile);
    m_view->setMarkerVisible(id, isVisible);
}

void CGMapViewImpl::requestHidePois(const int &id)
{
    if (!m_server.isConnected())
        hbAssertFailed(1575, mapViewImplFile);
    m_view->hidePois(id);
}

void CGMapViewImpl::requestHighlightMarker(int id, const int &state)
{
    if (!m_server.isConnected())
        hbAssertFailed(1585, mapViewImplFile);
    m_view->highlightMarker(id, state);
}

void CGMapViewImpl::checkServerState()
{
    const CGMapViewServerState &server = m_server;
    int state = serverState();
    if (server.isConnected() != state) {
        int state = serverState();
        updateServerState(state);
    }
}

void CGMapViewImpl::scaleChanged(float scale)
{
    CHBTrace trace(&scaleChangedTrace);
    trace.info(scaleFormat, scale);
    sendScale(scale);
}

void CGMapViewImpl::mapAvailable(int isAvailable)
{
    CHBTrace trace(&mapAvailableTrace);
    trace.info(availableFormat, isAvailable);
    if (isAvailable)
        m_isMapAvailable = 1;
    sendMapAvailable(isAvailable);
}

void CGMapViewImpl::viewportChanged(const CGMapPosition &position)
{
    CHBTrace trace(&viewportChangedTrace);
    double x = position.m_x;
    double y = position.m_y;
    trace.info(viewportPositionFormat, x, y);
    sendViewport(position);
}

void CGMapViewImpl::requestSetMarkerMode(int mode)
{
    m_view->setMarkerMode(mode);
}

void CGMapViewImpl::requestTheme()
{
    int theme = m_view->theme();
    sendTheme(theme);
}

void CGMapViewImpl::mapModeChanged(int handle, int isSuccessful, const int &mode)
{
    CHBTrace trace(&mapModeChangedTrace);
    if (isSuccessful)
        m_view->setMapMode(mode);
    trace.info(succeededFormat, isSuccessful);
    resumeRequest(handle);
    sendMapMode(isSuccessful);
}

void CGMapViewImpl::requestInsertMarker(int type)
{
    CHBTrace trace(&insertMarkerTrace);
    if (!m_server.isConnected())
        hbAssertFailed(2705, mapViewImplFile);
    int request = newRequest();
    m_view->insertMarker(m_marker, request, type);
}

void CGMapViewImpl::requestRemoveMarker()
{
    if (!m_server.isConnected())
        hbAssertFailed(2713, mapViewImplFile);
    m_view->removeMarker(m_marker);
}

void CGMapViewImpl::requestSetInterval(const int &interval)
{
    CHBTrace trace(&setIntervalTrace);
    trace.info(intervalFormat, interval);
    m_view->setScrollInterval(interval);
}

void CGMapViewImpl::requestSetPosition(const CGMapPosition &position)
{
    CHBTrace trace(&setPositionTrace);
    double x = position.m_x;
    double y = position.m_y;
    trace.info(positionFormat, x, y);
    if (!m_server.isConnected())
        hbAssertFailed(982, mapViewImplFile);
    if (m_viewMode != 2 && m_viewMode != 3)
        hbAssertFailed(983, mapViewImplFile);
    m_view->setCenter(position, 0);
}

void CGMapViewImpl::requestSetPerspective(const CMapPerspective &perspective)
{
    CHBTrace trace(&setPerspectiveTrace);
    trace.info(perspectiveFormat, perspective.m_farPlane, perspective.m_angle, perspective.m_nearPlane, perspective.m_tilt);
    m_view->setPerspective(perspective);
}
