/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSGMapAppProxy.h"

template <class T> static inline const T &argument(const T &value)
{
    return value;
}

struct SSGMapAppParameters {
    char m_pad0[36];
    int m_selectionType;
    char m_pad40[36];
    bool m_isAutoZoomEnabled;
    char m_pad77[59];
    float m_zoomScale;
    int m_zoomFlags;
    char m_pad144[32];
    CNavLocation m_topLeft;
    CNavLocation m_bottomRight;
    int m_viewportFlags;
    short m_rotation;
    int m_locationIndex;
    CGMapGeoPosition m_location;
    int m_routeLocation;
    bool m_isRouteVisible;
    int m_routeZoomLevel;
    int m_routeView;
    short m_routeScale;
    CNavLocation m_routeDestination;
    short m_carX;
    short m_carY;
    char m_pad316[16];
    CGMapScreenPoint m_objectPoint;
    bool m_isExact;
    int m_objectDiameter;
    int m_objectFlags;
    char m_pad352[82];
    short m_scrollDirection;
    unsigned short m_scrollSpeed;
    int m_routeScrollDirection;
    int m_routeScrollPosition;
    int m_routeScrollDistance;
    int m_routeScrollFlags;
    char m_pad456[48];
    int m_objectType;
    CGMapObjectList m_objects;
    char m_pad540[68];
    int m_manoeuverView;
    int m_manoeuverInstance;
    short m_manoeuverScale;
    int m_manoeuverFlags;
    char m_pad624[84];
    CGMapSelectionStyleList m_selectionStyles;
    bool m_isManoeuverZoomEnabled;
    char m_pad721[23];
    CGMapRouteVisibilityList m_visibleRoutes;
    int m_activeIndex;
    int m_activeZoom;
};

class CSGMapAppRequest {
public:
    SSGMapAppParameters &parameters() { return m_parameters; }

private:
    char m_pad0[52];

public:
    int m_id;

private:
    SSGMapAppParameters m_parameters;
};

void CSGMapAppProxy::setZoomLevel(const float scale, const int flags)
{
    CSGMapAppRequest *request = createRequest(0);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_zoomScale = argument(scale);
    parameters.m_zoomFlags = argument(flags);
    send(request);
}

void CSGMapAppProxy::setRotation(const short rotation)
{
    CSGMapAppRequest *request = createRequest(1);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_rotation = argument(rotation);
    send(request);
}

void CSGMapAppProxy::setLocation(const int &index, const CGMapGeoPosition &position)
{
    CSGMapAppRequest *request = createRequest(3);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_locationIndex = argument(index);
    parameters.m_location = argument(position);
    send(request);
}

int CSGMapAppProxy::selectObject(CSGMapAppListener *listener, const CGMapScreenPoint &point, const bool isExact, const int diameter, const int flags)
{
    track(0x80000001, ++m_requestId, listener);
    CSGMapAppRequest *request = createRequest(12);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_objectPoint = argument(point);
    parameters.m_isExact = argument(isExact);
    parameters.m_objectDiameter = argument(diameter);
    parameters.m_objectFlags = argument(flags);
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}

void CSGMapAppProxy::setManoeuverZoomEnabled(const bool isEnabled)
{
    CSGMapAppRequest *request = createRequest(17);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_isManoeuverZoomEnabled = argument(isEnabled);
    send(request);
}

void CSGMapAppProxy::setAutoZoomEnabled(const bool isEnabled)
{
    CSGMapAppRequest *request = createRequest(19);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_isAutoZoomEnabled = argument(isEnabled);
    send(request);
}

void CSGMapAppProxy::setRoutePosition(const int &location, const bool isVisible, const int zoomLevel, const int view, const short scale)
{
    CSGMapAppRequest *request = createRequest(24);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_routeLocation = argument(location);
    parameters.m_isRouteVisible = argument(isVisible);
    parameters.m_routeZoomLevel = argument(zoomLevel);
    parameters.m_routeView = argument(view);
    parameters.m_routeScale = argument(scale);
    send(request);
}

void CSGMapAppProxy::setZoomToRoute(const CNavLocation &location, const int view, const short scale)
{
    CSGMapAppRequest *request = createRequest(26);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_routeDestination = argument(location);
    parameters.m_routeView = argument(view);
    parameters.m_routeScale = argument(scale);
    send(request);
}

void CSGMapAppProxy::setMapViewport(const CNavLocation &topLeft, const CNavLocation &bottomRight, const int flags)
{
    CSGMapAppRequest *request = createRequest(28);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_topLeft = argument(topLeft);
    parameters.m_bottomRight = argument(bottomRight);
    parameters.m_viewportFlags = argument(flags);
    send(request);
}

void CSGMapAppProxy::setCarPosition(const short x, const short y)
{
    CSGMapAppRequest *request = createRequest(30);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_carX = argument(x);
    parameters.m_carY = argument(y);
    send(request);
}

void CSGMapAppProxy::startScrollAlongRoute(const int direction, const int &position, const int distance, const int flags)
{
    CSGMapAppRequest *request = createRequest(36);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_routeScrollDirection = argument(direction);
    parameters.m_routeScrollPosition = argument(position);
    parameters.m_routeScrollDistance = argument(distance);
    parameters.m_routeScrollFlags = argument(flags);
    send(request);
}

void CSGMapAppProxy::selectManoeuverView(const int view, const int instance, const short scale, const int flags)
{
    CSGMapAppRequest *request = createRequest(40);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_manoeuverView = argument(view);
    parameters.m_manoeuverInstance = argument(instance);
    parameters.m_manoeuverScale = argument(scale);
    parameters.m_manoeuverFlags = argument(flags);
    send(request);
}

void CSGMapAppProxy::startScroll(const short direction, const unsigned short speed)
{
    CSGMapAppRequest *request = createRequest(42);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_scrollDirection = argument(direction);
    parameters.m_scrollSpeed = argument(speed);
    send(request);
}

void CSGMapAppProxy::configureSelectionStyles(const CGMapSelectionStyleList &styles, const int type)
{
    CSGMapAppRequest *request = createRequest(45);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_selectionStyles = argument(styles);
    parameters.m_selectionType = argument(type);
    send(request);
}

void CSGMapAppProxy::configureRouteVisibility(const CGMapRouteVisibilityList &routes, const int activeIndex, const int activeZoom)
{
    CSGMapAppRequest *request = createRequest(47);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_visibleRoutes = argument(routes);
    parameters.m_activeIndex = argument(activeIndex);
    parameters.m_activeZoom = argument(activeZoom);
    send(request);
}

int CSGMapAppProxy::showObjects(CSGMapAppListener *listener, const int &type, const CGMapObjectList &objects)
{
    track(0x80000003, ++m_requestId, listener);
    CSGMapAppRequest *request = createRequest(49);
    SSGMapAppParameters &parameters = request->parameters();
    parameters.m_objectType = argument(type);
    parameters.m_objects = argument(objects);
    request->m_id = m_requestId;
    send(request);
    return m_requestId;
}
