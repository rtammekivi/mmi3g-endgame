/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGMapViewCameraC1ERKS_=0x08d30ae8 __fpscr_values=0x09a61230 */
#include "CGMapView.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char mapViewFile[] __asm__("s_09833bcc");
extern const CHBTraceInfo setScaleTrace __asm__("d_09d0d27c");
extern const CHBTraceInfo setCameraTrace __asm__("d_09d0d2dc");

void CGMapView::setRotation(const unsigned short &rotation)
{
    CGMapViewCamera camera(m_camera.camera());
    camera.m_rotation = rotation;
    m_camera.moveTo(camera, 0, 1);
}

void CGMapView::setCenter(const CGMapPosition &center, int isUserMotion)
{
    if (m_mode == 1 & isUserMotion == 1)
        m_isUserMotion = 1;
    m_isTargetSet = 0;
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
    CGMapScroll *scroll = m_drawing.m_isDrawing ? m_scrolling.active() : m_scrolling.idle();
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
        listener->selectionChanged(*(const CGMapSegmentList *)m_selected);
}
