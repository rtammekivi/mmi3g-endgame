/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGMapViewCameraC1ERKS_=0x08d30ae8 __fpscr_values=0x09a61230 */
#define CGMAPPOSITION_MEMBER_COPY
#include "CGMapView.h"
#include "CHBTrace.h"

double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");

extern const CHBTraceInfo updateMatrixTrace __asm__("d_09d0d21c");
extern const char cameraText[] __asm__("s_09833bdc");
extern const char positionFormat[] __asm__("s_09833bf4");
extern const char offsetFormat[] __asm__("s_09833c08");
extern const char translationFormat[] __asm__("s_09833c18");

inline double sine(double angle) { return _Sin(angle, 0); }
inline double cosine(double angle) { return _Sin(angle, 1); }

void CGMapView::updateProjection()
{
    enum { AroundCar = 4 };

    const double pi = 3.141592653589793;
    switch (m_viewMode.m_mode) {
    case 0:
    case 4:
        m_carOffset = CGMapPosition(m_projection.viewport().m_width * 0.5, m_projection.viewport().m_height * 0.5);
        break;
    case 1:
    case 2:
    case 3:
    case 5:
        if (m_viewMode.m_orientation == AroundCar) {
            const CGMapPoint &size = m_projection.size();
            const CGMapPoint &offset = m_projection.offset();
            const CGMapPoint &extent = m_projection.viewport().extent();
            int left = extent.x() * m_window.m_width / 100 - size.m_x;
            int right = extent.x() * (100 - m_window.m_width) / 100 - offset.m_x;
            if (right < left)
                left = right;
            int top = extent.y() * m_window.m_height / 100 - size.m_y;
            int bottom = extent.y() * (100 - m_window.m_height) / 100 - offset.m_y;
            if (bottom < top)
                top = bottom;
            CGMapPosition &carOffset = m_carOffset;
            const CGMapCarShift &shift = m_options.m_carShift;
            double x = extent.x() * m_window.m_width / 100.0;
            x -= shift.m_x * sine(m_window.m_carPosition.m_direction * pi / 180.0) * left;
            double y = extent.y() * m_window.m_height / 100.0;
            y -= shift.m_y * cosine(m_window.m_carPosition.m_direction * pi / 180.0) * top;
            carOffset = CGMapPosition(x, y);
        } else
            m_carOffset = CGMapPosition(m_projection.viewport().extent().x() * m_window.m_width / 100.0, m_projection.viewport().extent().y() * m_window.m_height / 100.0);
        break;
    }
}

void CGMapView::updateMatrix()
{
    CHBTrace trace(&updateMatrixTrace);
    CGMapViewCamera camera(m_camera.current());
    int rotation = short(m_projection.camera().m_rotation);
    float scale = m_projection.camera().m_scale;
    m_projection.setRotation(camera.m_rotation);
    m_projection.setScale(camera.m_scale);
    int current = short(m_projection.camera().m_rotation);
    int isChanged = rotation != current;
    if (scale != m_projection.camera().m_scale || m_options.m_reservedState == 1) {
        trace.info(cameraText);
        isChanged = 1;
        updatePerspective();
    }
    if (m_projection.carOffset() != m_carOffset) {
        isChanged = 1;
        m_projection.setCarOffset(m_carOffset);
    }
    double x = camera.center().m_x;
    double y = camera.center().m_y;
    trace.info(positionFormat, x, y);
    if (isChanged) {
        if (unsigned(m_viewMode.m_mode) > 1) {
            m_projection.update();
            const CGMapPosition &offset = m_centerOffset;
            CGMapPosition position(offset.m_x, offset.m_y);
            m_projection.toMap(position, m_options.m_quality == 0);
            m_startOffset = position - m_projection.camera().center();
            const CGMapPosition &startOffset = m_startOffset;
            trace.info(offsetFormat, startOffset.m_x, startOffset.m_y);
        } else
            m_startOffset = CGMapPosition(0, 0);
    }
    m_projection.setCenter(camera.center() - m_startOffset);
    updateProjection();
    m_projection.update();
    const CGMapPosition &translation = m_projection.translation();
    double left = translation.m_x;
    trace.info(translationFormat, left, m_projection.translation().m_y);
}
