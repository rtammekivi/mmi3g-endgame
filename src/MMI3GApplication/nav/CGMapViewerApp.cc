/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN13CNaviPositionC1Ev=0x08340410 _ZN13CNaviPositionD1Ev=0x0834043a _ZN16CMercatorProjectC1ERK13CNaviPosition=0x08d66588 _ZN11CGMapCameraD1Ev=0x0810f6c2 */
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo traceManeuverVisibility __asm__("d_09a6cbf4");
extern const CHBTraceInfo traceSetLocation __asm__("d_09a6cca8");
extern const CHBTraceInfo traceSetOrientation __asm__("d_09a6ccb4");
extern const CHBTraceInfo traceSetZoomLevel __asm__("d_09a6cccc");
extern const CHBTraceInfo traceSetPosition __asm__("d_09a6ccd8");
extern const CHBTraceInfo traceSetViewport __asm__("d_09a6ccf0");
extern const CHBTraceInfo traceManeuverZoom __asm__("d_09a6cd5c");
extern const char sManeuverVisibility[] __asm__("s_093e91cc");
extern const char sManeuverZoomScale[] __asm__("s_093e9130");
extern const char sManeuverZoomDistance[] __asm__("s_093e917c");
extern const char sSetViewport[] __asm__("s_093e9208");
extern const char sSetPosition[] __asm__("s_093e9260");
extern const char sSetZoomLevel[] __asm__("s_093e92ec");
extern const char sSetOrientation[] __asm__("s_093e936c");
extern const char sUpdatePosition[] __asm__("s_093e93ac");
extern const char sSetLocation[] __asm__("s_093e93f0");

enum { LEVEL_DEBUG = 64 };

class CNaviPosition {
public:
    CNaviPosition();
    ~CNaviPosition();
    bool operator==(const CNaviPosition &other) const __asm__("FUN_08340448");
    int operator!=(const CNaviPosition &other) const { return (*this == other) ^ 1; }
    int longitude() const __asm__("FUN_080c0766");
    int latitude() const __asm__("FUN_080c0776");
    CHBString toString() const __asm__("FUN_08340560");

private:
    int m_longitude;
    int m_latitude;
};

struct SGPoint2D {
    SGPoint2D() : m_x(0.0), m_y(0.0) {}
    SGPoint2D &operator=(const SGPoint2D &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    bool operator==(const SGPoint2D &other) const { return m_x == other.m_x && m_y == other.m_y; }
    int operator!=(const SGPoint2D &other) const { return m_x != other.m_x || m_y != other.m_y; }

    double m_x;
    double m_y;
};

struct SGPoint {
    SGPoint(int x, int y) : m_x(x), m_y(y) {}

    int m_x;
    int m_y;
};

class CMercatorProject {
public:
    CMercatorProject(const CNaviPosition &position) { project(position); }
    ~CMercatorProject() {}
    void project(const CNaviPosition &position) __asm__("FUN_08d66588");
    SGPoint2D toPoint() const __asm__("FUN_08d665e4");

private:
    int m_0[2];
};

struct SGMapViewport {
    CNaviPosition m_position;
    short m_rotation;
    float m_scale;
};

class CGMapCamera {
public:
    ~CGMapCamera();

private:
    int m_0[8];
};

CGMapCamera toMapCamera(const SGMapViewport &viewport) __asm__("FUN_08d66760");

class CGMapView {
public:
    virtual void v00();
    virtual void setCamera(const CGMapCamera &camera);
    virtual void v02();
    virtual void setPosition(const SGPoint2D &position);
    virtual void v04();
    virtual void v05();
    virtual void setZoomLevel(const float &zoom, const int &index);
    virtual void v07();
    virtual void setOrientation(const int &orientation);
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void setRotationCenter(const SGPoint &center);
};

class CGMapPositionProvider {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual SGPoint2D carPosition();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual SGPoint2D destinationPosition();
    virtual SGPoint2D stopoverPosition(unsigned char index);
};

class CGMapScroller {
public:
    void scrollTo(const SGPoint2D &position, const int &duration, const unsigned short &steps) __asm__("FUN_08123504");
};

struct CNavManeuverElement {
    int m_0;
    unsigned char m_4;
    bool isVisible() const { return (m_flags >> 4) & 1; }

    unsigned char m_flags;
};

class CNavManeuverList {
public:
    unsigned char id() const __asm__("FUN_080cf574");
    unsigned char validElements() const __asm__("FUN_0810f588");
    const CNavManeuverElement &at(int index) const __asm__("FUN_0833fbf4");
};

class CGMapViewerApp {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void setManeuverZoomActive(int isActive);
    virtual void v30();
    virtual void v31();
    virtual void setZoomMode(const int &mode);
    virtual void setZoomScale(float scale);

    bool checkManeuverVisibilityTrigger(const CNavManeuverList &maneuvers) __asm__("FUN_0810f8d0");
    void handleManeuverZoomCtrlEvents(unsigned event) __asm__("FUN_0810f80c");
    void requestMap_SetViewport(const SGMapViewport &viewport) __asm__("FUN_0810f9c4");
    void requestMap_SetPosition(const CNaviPosition &position) __asm__("FUN_0810fac8");
    void requestMap_SetZoomLevel(const float &zoom, const int &index) __asm__("FUN_0810fc40");
    void requestMap_SetOrientation(const int &orientation, const CNaviPosition &center) __asm__("FUN_0810fd28");
    void updateMapPositioning() __asm__("FUN_0810fe18");
    void requestMap_SetLocation(const int &type, const unsigned char &index, const int &mode, const int &duration,
        const unsigned short &steps) __asm__("FUN_0810ff70");

private:
    int m_4[1077];
    CGMapView *m_mapView;
    int m_4316[7];
    CGMapScroller *m_scroller;
    int m_4348[172];
    CGMapPositionProvider *m_positionProvider;
    int m_5040[26];
    float m_maneuverZoomScale;
    int m_5148[129];
    int m_locationMode;
    int m_locationType;
    int m_locationIndex;
    int m_scrollDuration;
    unsigned short m_scrollSteps;
};

bool CGMapViewerApp::checkManeuverVisibilityTrigger(const CNavManeuverList &maneuvers)
{
    CHBTrace trace(&traceManeuverVisibility);
    bool isTriggered = false;
    if (trace.isEnabled(LEVEL_DEBUG))
        trace.debug(sManeuverVisibility, maneuvers.id(), maneuvers.validElements());
    if (maneuvers.id() && maneuvers.validElements() && maneuvers.at(0).isVisible())
        isTriggered = true;
    if (!maneuvers.id())
        isTriggered = true;
    return isTriggered;
}

void CGMapViewerApp::handleManeuverZoomCtrlEvents(unsigned event)
{
    CHBTrace trace(&traceManeuverZoom);
    switch (event) {
    case 1:
        if (trace.isEnabled(LEVEL_DEBUG))
            trace.debug(sManeuverZoomScale, m_maneuverZoomScale);
        setZoomScale(m_maneuverZoomScale);
        break;
    case 0:
        if (trace.isEnabled(LEVEL_DEBUG))
            trace.debug(sManeuverZoomDistance);
        setZoomMode(3);
        break;
    case 2:
        setManeuverZoomActive(0);
        break;
    }
}

void CGMapViewerApp::requestMap_SetViewport(const SGMapViewport &viewport)
{
    CHBTrace trace(&traceSetViewport);
    if (trace.isEnabled(LEVEL_DEBUG))
        trace.debug(sSetViewport, viewport.m_position.toString().c_str(), viewport.m_rotation, viewport.m_scale);
    if (m_mapView)
        m_mapView->setCamera(toMapCamera(viewport));
}

void CGMapViewerApp::requestMap_SetPosition(const CNaviPosition &position)
{
    CHBTrace trace(&traceSetPosition);
    if (trace.isEnabled(LEVEL_DEBUG))
        trace.debug(sSetPosition, position.longitude(), position.latitude());
    if (m_mapView) {
        SGPoint2D point = CMercatorProject(position).toPoint();
        m_mapView->setPosition(point);
    }
}

void CGMapViewerApp::requestMap_SetZoomLevel(const float &zoom, const int &index)
{
    CHBTrace trace(&traceSetZoomLevel);
    if (trace.isEnabled(LEVEL_DEBUG))
        trace.debug(sSetZoomLevel, zoom, index);
    if (m_mapView)
        m_mapView->setZoomLevel(zoom, index);
}

void CGMapViewerApp::requestMap_SetOrientation(const int &orientation, const CNaviPosition &center)
{
    CHBTrace trace(&traceSetOrientation);
    if (trace.isEnabled(LEVEL_DEBUG))
        trace.debug(sSetOrientation, orientation);
    if (m_mapView) {
        m_mapView->setOrientation(orientation);
        if (CNaviPosition() != center) {
            CMercatorProject projection(center);
            SGPoint2D point = projection.toPoint();
            m_mapView->setRotationCenter(SGPoint((int)point.m_x, (int)point.m_y));
        }
    }
}

void CGMapViewerApp::updateMapPositioning()
{
    CHBTrace trace(&traceSetLocation);
    if (m_scroller && m_positionProvider && m_locationMode == 1) {
        SGPoint2D position;
        switch (m_locationType) {
        case 1:
            position = m_positionProvider->destinationPosition();
            break;
        case 2:
            position = m_positionProvider->stopoverPosition(m_locationIndex);
            break;
        }
        if (position != SGPoint2D()) {
            if (trace.isEnabled(LEVEL_DEBUG))
                trace.debug(sUpdatePosition, m_locationType, position.m_x, position.m_y);
            m_scroller->scrollTo(position, m_scrollDuration, m_scrollSteps);
        }
    }
}

void CGMapViewerApp::requestMap_SetLocation(const int &type, const unsigned char &index, const int &mode,
    const int &duration, const unsigned short &steps)
{
    CHBTrace trace(&traceSetLocation);
    SGPoint2D position;
    if (m_positionProvider) {
        switch (type) {
        case 0:
            position = m_positionProvider->carPosition();
            break;
        case 1:
            position = m_positionProvider->destinationPosition();
            break;
        case 2:
            position = m_positionProvider->stopoverPosition(index);
            break;
        }
    }
    if (trace.isEnabled(LEVEL_DEBUG))
        trace.debug(sSetLocation, type, index, position.m_x, position.m_y);
    m_locationMode = mode;
    m_locationType = type;
    m_locationIndex = index;
    m_scrollDuration = duration;
    m_scrollSteps = steps;
    if (m_scroller && position != SGPoint2D())
        m_scroller->scrollTo(position, duration, steps);
}
