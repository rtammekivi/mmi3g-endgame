/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN17CGMapObjectHandleC1Ev=0x0925a6d4 _ZN17CGMapObjectHandleD1Ev=0x0925a6fc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGMapViewCameraC1ERKS_=0x08d30ae8 */
#define CGMAPPOSITION_MEMBER_COPY
#include "CGMapView.h"
#include "CHBTrace.h"

extern const CHBTraceInfo followCarTrace __asm__("d_09d0d210");
extern const char followCarFormat[] __asm__("s_09833d08");

void CGMapView::followCar()
{
    CHBTrace trace(&followCarTrace);
    CGMapViewCamera camera(m_camera.camera());
    const CGMapPosition &car = m_window.m_carPosition.m_car;
    double x = car.m_x;
    double y = car.m_y;
    trace.info(followCarFormat, x, y, camera.m_scale, m_window.m_carPosition.m_direction);
    CGMapNearbyObject object;
    CGMapRectPoint road(m_window.m_carPosition.m_road.m_offset, m_window.m_carPosition.m_road.m_direction);
    findObject(m_window.m_carPosition.m_tile, m_window.m_carPosition.m_index, road, object.m_object, object.m_index, object.m_position);
    if (m_window.m_surface) {
        m_window.m_surface->setCarObject(object.m_object);
        m_window.m_surface->setCarObjectIndex(object.m_index);
        m_window.m_surface->setCarObjectPosition(object.m_position);
    }
    m_targetState.clear();
    camera.setCenter(m_window.m_carPosition.m_car);
    camera.m_rotation = isNorthUp() ? 180 - m_window.m_carPosition.m_direction : 0;
    m_camera.moveTo(camera, !isEnabled(), 1);
    if (m_viewMode.m_orientation == 4)
        updateProjection();
}

void CGMapView::mapModeChanged(int mode)
{
    int previous = m_viewMode.m_mode;
    m_viewMode.m_mode = mode;
    applyMode();
    CGMapViewCamera camera(m_camera.camera());
    if (unsigned(mode) > 1) {
        if (previous != mode)
            m_drawing.m_changes |= ChangedArea;
        if (previous == 1) {
            const CGMapPosition &offset = m_centerOffset;
            CGMapPosition position(offset.m_x, offset.m_y);
            m_projection.toMap(position, m_options.m_quality == 0);
            m_startOffset = position - m_projection.camera().center();
            camera.setCenter(camera.center() + m_startOffset);
        }
        m_camera.moveTo(camera, 0, 1);
    } else {
        m_startOffset = CGMapPosition(0, 0);
        followCar();
    }
}
