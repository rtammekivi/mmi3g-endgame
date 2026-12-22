/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN17CNavRoadSegmentIdC1Ev=0x081b030c _ZN17CNavRoadSegmentIdD1Ev=0x081b0388 _ZN20CGMapSelectedSegmentC1Ev=0x08d316c8 _Z18pthread_mutex_lockPi=0x0804c770 _Z20pthread_mutex_unlockPi=0x0804bd28 __fpscr_values=0x09a61230 */
#include "CHBTrace.h"
#include "CGMapView.h"

extern const CHBTraceInfo routesTrace __asm__("d_09d0d24c");
extern const CHBTraceInfo visibleTilesTrace __asm__("d_09d0d2d0");
extern const char routeFormat[] __asm__("s_09833cd0");
extern const char routeAddedFormat[] __asm__("s_09833df0");
extern const char routeRemovedFormat[] __asm__("s_09833e0c");
extern const char visibleAreaText[] __asm__("s_09833cac");
extern const char visibleTileFormat[] __asm__("s_09833cbc");

CNavRoadSegmentId CGMapView::toRoadSegment(const CGMapSegmentAddress &address) const
{
    int tile = address.m_tile;
    int segment = address.m_segment;
    int level = address.m_level;
    int offset = address.m_offset;
    CNavRoadSegmentId result;
    result.set(tile, segment, level, offset);
    return result;
}

void CGMapView::updateVisibleRoute()
{
    CHBTrace trace(&routesTrace);
    if (trace.isEnabled(8)) {
        CHBString text;
        for (int i = 0; i < m_changedRoute.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(routeFormat, m_changedRoute[i].toString(text).c_str());
        }
    }
}

void CGMapView::showRoute(int isPrimary, const CGMapSegmentAddress &address)
{
    CNavRoadSegmentId segment = toRoadSegment(address);
    if (m_visibleRoute.indexOf(segment) < 0) {
        m_visibleRoute.append(segment);
        CHBTrace trace(&routesTrace);
        if (trace.isEnabled(8)) {
            CHBString text;
            if (trace.isEnabled(64))
                trace.debug(routeAddedFormat, segment.toString(text).c_str());
        }
    }
    if (isPrimary == 1)
        m_isPrimaryRouteVisible = isPrimary;
}

void CGMapView::hideRoute(int isPrimary, const CGMapSegmentAddress &address)
{
    m_visibleRoute.remove(toRoadSegment(address));
    m_changedRoute = m_visibleRoute;
    if (isPrimary == 1)
        m_isPrimaryRouteVisible = 0;
    CHBTrace trace(&routesTrace);
    if (trace.isEnabled(8)) {
        CHBString text;
        if (trace.isEnabled(64))
            trace.debug(routeRemovedFormat, toRoadSegment(address).toString(text).c_str());
    }
}

extern "C" int abs(int value);

void CGMapView::deselect(const CGMapSegmentAddress &segment, int id)
{
    CGMapSelectedSegment selected;
    int index = findSelected(selected, 0, segment, id, 0);
    if (index >= 0) {
        m_selected.remove(index, index);
        notifySelection();
    }
}

void CGMapView::select(int tile, const CGMapSegmentAddress &segment, int id)
{
    CGMapSelectedSegment selected;
    if (findSelected(selected, tile, segment, id, 1) < 0) {
        CGMapSelectedList &list = m_selected;
        list.insert(list.count(), 1, &selected);
        notifySelection();
    }
}

int CGMapView::findSelected(CGMapSelectedSegment &selected, int tile, const CGMapSegmentAddress &segment, int first, int last)
{
    selected.m_tile = tile;
    selected.m_level = segment.m_layer;
    selected.m_segment = toRoadSegment(segment);
    selected.m_first = first;
    selected.m_last = last;
    int index;
    for (index = m_selected.count() - 1; index != -1; index--) {
        if (m_selected[index] == selected)
            break;
    }
    return index;
}

void CGMapView::updateLongitudeScale(const CGMapArea &area)
{
    int first = area.m_origin.m_y;
    int last = area.m_height;
    int isFirstNorth = first >= 0;
    int isLastNorth = last >= 0;
    if (isFirstNorth != isLastNorth) {
        int north = abs(first);
        int south = abs(last);
        if (!(north > south))
            north = south;
        first = north;
        last = 0;
    }
    if (!m_client->m_isLongitudeScaleFixed)
        m_projection.updateLongitudeScale((first + last) / 2);
}

void CGMapView::updateVisibleTiles()
{
    CHBTrace trace(&visibleTilesTrace);
    updateMatrix();
    m_client->visibleTilesChanged(m_visibleTiles, &m_visibleArea, m_projection, m_styles.density(), m_drawing.m_changes);
    if (trace.isEnabled(8)) {
        trace.info(visibleAreaText);
        for (int i = 0; i < m_visibleTiles.count(); i++) {
            int x = m_visibleTiles[i].m_x;
            int y = m_visibleTiles[i].m_y;
            float scale = m_visibleTiles[i].m_scale;
            trace.info(visibleTileFormat, x, y, scale);
        }
    }
}

void CGMapView::insertText(int higherId, int lowerId, int category, CGMapPoint position, int width, int height, int style, unsigned short rotation)
{
    if (m_window.m_surface) {
        if (m_scene.insertText(m_window.m_surface->id(), higherId, lowerId, position, category, width, height, style, rotation)) {
            updateMarkers(0);
            m_drawing.m_changes |= ChangedArea;
            update();
        }
    }
}

void CGMapView::showArea(int left, int top, int size, int margin)
{
    if (m_window.m_surface) {
        CGMapPosition position(left - size / 2, top - size / 2);
        updateMatrix();
        m_projection.toMap(position, m_options.m_quality == 0);
        CGMapPoint point((int)position.m_x, (int)position.m_y);
        CGMapViewSurface *surface = m_window.m_surface;
        if (m_scene.showArea(surface, point, size, margin))
            contentChanged(0);
    }
}
