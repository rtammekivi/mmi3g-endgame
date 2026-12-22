/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1Ev=0x08077ff4 _ZN15CNavGeoPositionC1ERKiS1_=0x080c0750 _ZN15CNavGeoPositionC1Ev=0x08340410 _ZN16CGMapGeoPositionC1ERK13CGMapPosition=0x08d6654c _ZN16CGMapGeoPositionC1ERK15CNavGeoPosition=0x08d66588 _ZN11CGMapCameraC1Ev=0x08d30aa4 _ZN15CGMapViewCameraC1Ev=0x08d666bc _ZN12CGMapHotspotC1Ev=0x08d66b6c _ZN11CGMapAnchorC1Ev=0x08d672e4 _ZN20CGMapObjectSelectionC1Ev=0x08d32a78 _ZN20CGMapObjectSelectionC1ERKS_=0x08d328bc _ZN18CGMapPickedObjectsC1Ev=0x08d67d90 _ZN18CGMapPickedObjectsC1ERKS_=0x08d67d28 _ZN9CGMapAreaC1Ev=0x080bbd60 _ZN9CGMapAreaC1ERK10CGMapPointS2_=0x080bc2a0 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN12CNavSignpostC1Ev=0x08340e70 _ZN15CGMapObjectInfoC1Ev=0x08d67868 _ZN15CGMapObjectInfoC1ERK19CNavLocationDetails=0x08d677ec _ZN17CNavRoadSegmentIdC1ERKS_=0x081b034c _ZTV20CGMapRouteDescriptor=0x0983cdf4 _ZN20CGMapRouteDescriptorC1ERKS_=0x08d66004 */
#include "CGMapValueTypes.h"

extern const char s_selection[] __asm__("s_0983d1ac");

CGMapRouteDescriptor::CGMapRouteDescriptor(const CGMapRouteDescriptor &other)
    : m_routeId(other.m_routeId), m_segment(other.m_segment), m_offset(other.m_offset), m_length(other.m_length),
      m_state(other.m_state), m_style(other.m_style)
{
}

CGMapGeoPosition::CGMapGeoPosition(const CGMapPosition &position)
{
    convertPosition(COORDINATES_MERCATOR, (int)position.m_x, (int)position.m_y, COORDINATES_WGS84, &m_longitude,
                    &m_latitude);
}

CNavGeoPosition CGMapGeoPosition::toNavPosition() const
{
    return CNavGeoPosition(m_longitude, m_latitude);
}

CGMapPosition CGMapGeoPosition::toPosition() const
{
    int x = 0;
    int y = 0;
    convertPosition(COORDINATES_WGS84, m_longitude, m_latitude, COORDINATES_MERCATOR, &x, &y);
    return CGMapPosition(x, y);
}

CGMapViewCamera::CGMapViewCamera() : m_rotation(0), m_scale(0)
{
}

CGMapCamera CGMapViewCamera::toCamera() const
{
    CGMapCamera camera;
    camera.setPosition(CGMapGeoPosition(m_position).toPosition());
    camera.m_rotation = m_rotation;
    camera.m_scale = m_scale;
    return camera;
}

CGMapViewCamera &CGMapViewCamera::operator=(const CGMapViewCamera &other)
{
    if (&other != this) {
        m_position = other.m_position;
        m_rotation = other.m_rotation;
        m_scale = other.m_scale;
    }
    return *this;
}

CGMapHotspot::CGMapHotspot() : m_id(0), m_distance(0), m_x(0), m_y(0), m_width(0), m_height(0), m_kind(0)
{
}

int CGMapRestrictionInfo::operator==(const CGMapRestrictionInfo &other) const
{
    return m_type == other.m_type && m_position == other.m_position && m_state == other.m_state;
}

CGMapPosition CNavGeoPosition::toPosition() const
{
    int x = 0;
    int y = 0;
    convertPosition(COORDINATES_WGS84, longitude(), latitude(), COORDINATES_MERCATOR, &x, &y);
    return CGMapPosition(x, y);
}

CNavGeoPosition toNavPosition(const CGMapPosition &position)
{
    long longitude = 0;
    long latitude = 0;
    convertPosition(COORDINATES_MERCATOR, (int)position.m_x, (int)position.m_y, COORDINATES_WGS84, (int *)&longitude,
                    (int *)&latitude);
    return CNavGeoPosition(longitude, latitude);
}

CGMapPickedObjects &CGMapPickedObjects::operator=(const CGMapPickedObjects &other)
{
    if (&other != this) {
        m_position = other.m_position;
        m_isSelected = other.m_isSelected;
        m_routeId = other.m_routeId;
        m_selected = other.m_selected;
        m_nearby = other.m_nearby;
        m_route = other.m_route;
    }
    return *this;
}

CGMapPickedObjects::CGMapPickedObjects(const CGMapPickedObjects &other)
    : m_position(other.m_position), m_isSelected(other.m_isSelected), m_routeId(other.m_routeId),
      m_selected(other.m_selected), m_nearby(other.m_nearby), m_route(other.m_route)
{
}

CGMapPickedObjects::CGMapPickedObjects() : m_position(0, 0), m_isSelected(0), m_routeId(0)
{
}

CGMapAnchor::CGMapAnchor() : m_column(0), m_row(0), m_longitude(0), m_latitude(0)
{
}

int CGMapAnchor::operator==(const CGMapAnchor &other) const
{
    return column() == other.column() && row() == other.row() && m_longitude == other.m_longitude &&
           m_latitude == other.m_latitude;
}

CHBString CGMapObjectSelection::toString() const
{
    CHBString text;
    text.format(s_selection, m_x, m_y, m_objects.count());
    return text;
}

CGMapObjectInfo::CGMapObjectInfo(const CNavLocationDetails &details)
    : m_kind(5), m_id(0), m_details(details), m_distance(0), m_isSelected(0)
{
    if (m_details.hasDisplayText() == 1)
        m_type = 1;
    else
        m_type = 0;
}

CGMapObjectInfo::CGMapObjectInfo() : m_type(11), m_kind(5), m_id(0), m_distance(0), m_isSelected(0)
{
}

CGMapWindowInfo &CGMapWindowInfo::operator=(const CGMapWindowInfo &other)
{
    if (&other != this) {
        m_window = other.m_window;
        m_visibleArea = other.m_visibleArea;
        m_visibility = other.m_visibility;
        m_zoomState = other.m_zoomState;
        m_isShown = other.m_isShown;
        m_isEnabled = other.m_isEnabled;
    }
    return *this;
}

int CGMapObjectKey::operator==(const CGMapObjectKey &other) const
{
    if (!other.m_id.isValid() && !m_id.isValid())
        return 1;
    return m_type == other.m_type && m_kind == other.m_kind && m_id == other.m_id;
}

CGMapWindowInfo &CGMapWindowInfo::operator=(const CGMapWindowState &state)
{
    m_window = CGMapArea(state.m_size, CGMapPoint(0, 0));
    m_visibleArea = CGMapArea(state.m_size, CGMapPoint(0, 0));
    m_visibility = state.m_isEnabled;
    m_zoomState = state.m_isShown;
    m_isShown = 0;
    m_isEnabled = state.m_zoomState;
    return *this;
}

CMapTypeScales &CMapTypeScales::operator=(const CMapTypeScales &other)
{
    if (&other != this) {
        m_mapType = other.m_mapType;
        m_scales = other.m_scales;
        m_distance = other.m_distance;
        m_steps = other.m_steps;
    }
    return *this;
}
