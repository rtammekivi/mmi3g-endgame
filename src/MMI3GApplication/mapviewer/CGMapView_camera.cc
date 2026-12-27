/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGMapViewCameraC1ERKS_=0x08d30ae8 __fpscr_values=0x09a61230 */
#include "CGMapView.h"
#include "CHBTrace.h"

extern const CHBTraceInfo setScaleTrace __asm__("d_09d0d27c");
extern const CHBTraceInfo setCameraTrace __asm__("d_09d0d2dc");
extern const CHBTraceInfo frameCompleteTrace __asm__("d_09d0d234");
extern const char frameCompleteFormat[] __asm__("s_09834038");
int traceEvent(int kind, int code, int value, int state) __asm__("FUN_0804b9c4");
const char *jobName(int job) __asm__("FUN_09336948");

void CGMapView::setRotation(const short &rotation)
{
    CGMapViewCamera camera(m_camera.camera());
    camera.m_rotation = rotation;
    m_camera.moveTo(camera, 0, 1);
}

void CGMapView::setCenter(const CGMapPosition &center, int isUserMotion)
{
    if (m_mode == 1 & isUserMotion == 1)
        m_isUserMotion = 1;
    m_targetState.m_isSet = 0;
    CGMapViewCamera camera(m_camera.camera());
    camera.setCenter(center);
    m_camera.moveTo(camera, 0, 1);
}

void CGMapView::setScale(float scale)
{
    CHBTrace trace(&setScaleTrace);
    CGMapViewCamera camera(m_camera.camera());
    if (camera.m_scale == scale)
        return;
    m_isUserMotion = 1;
    camera.m_scale = scale;
    m_camera.moveTo(camera, 0, 1);
}

void CGMapView::stopScrolling(int reason)
{
    if (!reason) {
        hbAssertFailed(1893, mapViewFile);
        return;
    }
    CGMapResponseContainer *scroll = m_drawing.m_isDrawing ? m_scrolling.active() : m_scrolling.idle();
    scroll->stop(reason);
}

void CGMapView::setCamera(const CGMapViewCamera &camera, int isDragged)
{
    CHBTrace trace(&setCameraTrace);
    m_isUserMotion = 1;
    if (isDragged)
        stopScrolling(4);
    m_camera.moveTo(camera, 0, 1);
}

void CGMapView::notifySelection()
{
    CGMapSelectionListener *listener = m_scrolling.listener();
    if (listener)
        listener->selectionChanged(*(const CGMapSegmentList *)&m_selected);
}

void CGMapView::setOrientation(int orientation)
{
    m_viewMode.m_orientation = orientation;
    applyMode();
    carPositionChanged();
    if (m_mode == 1)
        m_isUserMotion = 1;
    if (m_viewMode.m_mode != 1) {
        CGMapViewCamera camera(m_camera.camera());
        camera.m_rotation = isNorthUp() ? 180 - m_window.m_carPosition.m_direction : 0;
        m_camera.moveTo(camera, isEnabled() ^ 1, 1);
    } else {
        update();
    }
}

void CGMapView::frameComplete(const CGMapFrameEvent &event)
{
    CHBTrace trace(&frameCompleteTrace);
    const CGMapFrameResult &result = event.m_result;
    if (result.isFor(this)) {
        CGMapView *view = result.m_view;
        if (result.m_isCancelled)
            view->m_isInterrupted = 1;
        if (!result.m_isIncomplete)
            m_frameCount++;
        traceEvent(0x4000001e, 207, result.m_job, 0);
        trace.info(frameCompleteFormat, jobName(result.m_job));
        if (m_scrolling.listener()) {
            m_scrolling.listener()->visibleRouteChanged(m_changedRoute);
            updateVisibleRoute();
        }
        view->jobFinished(result.m_isIncomplete);
    }
}

void CGMapView::setTarget(const CGMapPosition &target, int route, const CGMapTileId *tile, int isUserMotion)
{
    if (m_mode == 1 & isUserMotion == 1)
        m_isUserMotion = 1;
    CGMapViewCamera camera(m_camera.camera());
    m_targetState.m_isSet = 1;
    m_targetState.m_position = target;
    m_targetState.m_route = route;
    m_targetState.m_tile = *tile;
    camera.setCenter(target);
    m_camera.moveTo(camera, 1, 1);
}
