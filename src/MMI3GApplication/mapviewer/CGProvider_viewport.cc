/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV10CGProvider=0x09a10f1c _ZN8CHBMutexC1Eii=0x080847d8 _ZN8CHBMutexD1Ev=0x080847ec _ZN16CGProviderRoutesC1EP15CGRouteListenerP13CGProviderMapP18CGProviderNotifierRK16CGProviderConfig=0x093457fc _ZN15CGProviderLabelC1Ev=0x0925a6d4 _ZN15CGProviderLabelD1Ev=0x0925a6fc _ZN14CGProviderAreaC1Ev=0x080bbd60 _ZN14CGProviderAreaC1ERK15CGProviderPointRK14CGProviderSize=0x080bc2a0 _ZN13CGProviderBoxC1Ev=0x09267b1c _ZN13CGProviderBoxD1Ev=0x09267b44 _ZN16CGProviderCameraC1Ev=0x08d30aa4 _ZN10CGProviderC1EP13CGProviderMapP15CGRouteListenerRK16CGProviderConfig=0x0933e3cc memcpy=0x08049910 memset=0x0804b7cc __fpscr_values=0x09a61230 */
#include "CGProvider.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceSetElement __asm__("d_09d8a9b8");
extern const CHBTraceInfo traceUpdateArea __asm__("d_09d8a9ac");
extern const CHBTraceInfo traceOverviewCamera __asm__("d_09d8a9c4");
extern const CHBTraceInfo traceUpdateViewport __asm__("d_09d8a988");
extern const char s_invalidElement[] __asm__("s_09a10f40");
extern const char s_viewportCenter[] __asm__("s_09a10f80");
extern const char s_overviewScale[] __asm__("s_09a110e8");
extern const char s_viewportScale[] __asm__("s_09a11114");
extern const char s_boxAndSpan[] __asm__("s_09a11148");

CGProvider::CGProvider(CGProviderMap *map, CGRouteListener *listener, const CGProviderConfig &config)
    : m_map(map), m_routes(listener, map, this, config), m_maxScale(config.m_maxScale), m_minScale(config.m_minScale),
      m_position(0.0), m_scale(0.0), m_style(config.m_style), m_fromCar(0), m_isActive(1), m_isChanged(0),
      m_hasNext(0), m_current(0), m_mode(config.m_mode), m_mutex(1, 0)
{
    CGMutexLock lock(&m_mutex);
    m_routes.start();
}

void CGProvider::setElement(const CGProviderPlace &place, int first, int last, const CGProviderPoint &position)
{
    CHBTrace trace(&traceSetElement);
    if (last == -1 || (position.m_x == 0 && position.m_y == 0)) {
        trace.warning(s_invalidElement);
        return;
    }
    if (m_elements[m_current].m_last != last || m_elements[m_current].m_frame.m_x != position.m_x ||
        m_elements[m_current].m_frame.m_y != position.m_y) {
        int index = m_hasNext ? 1 - m_current : m_current;
        m_hasNext = 0;
        CGProviderFrame frame;
        frame.m_x = position.m_x;
        frame.m_y = position.m_y;
        m_elements[index].m_frame = frame;
        m_elements[index].m_last = last;
        m_elements[index].m_place = place;
        m_elements[index].m_first = first;
        m_current = index;
        m_isChanged = 1;
    } else {
        m_isChanged = 0;
    }
}

void CGProvider::updateArea()
{
    CHBTrace trace(&traceUpdateArea);
    CGProviderBox box;
    box.add(CGProviderPoint());
    CGProviderPoint hotspot;
    int i;
    for (i = m_map->bitmaps().count() - 1; i != -1; i--) {
        CGProviderBitmap *bitmap = m_map->bitmaps().at(i, hotspot);
        if (bitmap) {
            CGProviderPoint corner;
            corner.set(-hotspot.x(), -hotspot.y());
            box.add(corner);
            corner.set(bitmap->width() - hotspot.x(), bitmap->height() - hotspot.y());
            box.add(corner);
        }
    }
    CGProviderPoint size;
    {
        CGProviderBitmap *bitmap = m_map->bitmaps().find(6, 0);
        if (bitmap) {
            bitmap->extent(size, hotspot, -1);
            CGProviderPoint corner(-hotspot.m_x, -hotspot.m_y);
            box.add(corner);
            corner.set(size.m_x - hotspot.m_x, size.m_y - hotspot.m_y);
            box.add(corner);
        }
    }
    {
        CGProviderBitmap *bitmap = m_map->bitmaps().find(1, 0);
        if (bitmap) {
            bitmap->extent(size, hotspot, -1);
            CGProviderPoint corner(-hotspot.m_x, -hotspot.m_y);
            box.add(corner);
            corner.set(size.m_x - hotspot.m_x, size.m_y - hotspot.m_y);
            box.add(corner);
        }
    }
    for (i = 19; i != -1; i--) {
        CGProviderBitmap *bitmap = m_map->bitmaps().find(0, i);
        if (bitmap) {
            bitmap->extent(size, hotspot, -1);
            CGProviderPoint corner(-hotspot.m_x, -hotspot.m_y);
            box.add(corner);
            corner.set(size.m_x - hotspot.m_x, size.m_y - hotspot.m_y);
            box.add(corner);
        }
    }
    m_viewport = CGProviderArea(CGProviderPoint(box.minX(), box.minY()),
                                CGProviderSize(box.maxX() - box.minX(), box.maxY() - box.minY()));
    CGProviderArea &vp = m_viewport;
    CGProviderPoint span(-vp.left() - vp.right(), vp.size().y() + vp.top() + vp.top());
    vp.setOrigin(span);
    trace.info(s_boxAndSpan, box.minX(), box.minY(), box.maxX(), box.maxY(), vp.size().x(), vp.size().y(),
               vp.left(), vp.top());
}

const CGProviderCamera &CGProvider::overviewCamera()
{
    CHBTrace trace(&traceOverviewCamera);
    CGMutexLock lock(&m_mutex);
    trace.info(s_overviewScale, m_scale);
    if (m_routes.m_history.count() > 0 && positionOf(m_routes.m_history, 0).m_x < m_scale && m_camera.m_zoom > 1.0f) {
        CGProviderArea box;
        double scale = overviewBoxAndScale(box, 1);
        if (!(positionOf(m_routes.m_history, 0).m_x > scale) && m_scale > scale) {
            updateViewport(box, scale);
            m_scale = scale;
        }
        trace.info(s_viewportScale, m_camera.position().x(), m_camera.position().y(), (double)m_camera.m_zoom);
        return m_camera;
    }
    return m_map->camera();
}

void CGProvider::updateViewport(const CGProviderArea &box, double scale)
{
    CHBTrace trace(&traceUpdateViewport);
    double height = resolution();
    double width = height;
    int rows = m_map->view().topLeft().y() - m_map->view().bottomRight().y() - m_viewport.top();
    height *= rows;
    height *= scale;
    height /= m_map->view().scale();
    int columns = m_map->view().bottomRight().x() - m_map->view().topLeft().x() - m_viewport.left();
    width *= columns;
    width *= scale;
    width /= m_map->view().scale();
    CGProviderCenter center;
    height = (box.top() + box.bottom() + height) * 0.5;
    width = (box.left() + box.right() + width) * 0.5;
    center.m_y = height;
    center.m_x = width;
    m_camera.setCenter(center);
    m_camera.m_zoom = scale;
    const CGProviderCenter &position = m_camera.center();
    trace.info(s_viewportCenter, position.x(), position.y(), (double)m_camera.m_zoom, m_camera.m_24);
}
