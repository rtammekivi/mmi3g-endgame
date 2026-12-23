#ifndef CSGMAPAPPPROXY_H
#define CSGMAPAPPPROXY_H

#pragma interface
#include "CNavLocation.h"

class CSGMapAppListener;
class CSGMapAppRequest;

class CGMapScreenPoint {
public:
    CGMapScreenPoint &operator=(const CGMapScreenPoint &other) __asm__("FUN_08d66378");

private:
    int m_x;
    int m_y;
};

class CGMapGeoPosition {
public:
    CGMapGeoPosition &operator=(const CGMapGeoPosition &other) __asm__("FUN_08340678");

private:
    int m_data[2];
};

class CGMapObjectList {
public:
    CGMapObjectList &operator=(const CGMapObjectList &other) __asm__("FUN_0855d10c");

private:
    int m_data[8];
};

class CGMapSelectionStyleList {
public:
    CGMapSelectionStyleList &operator=(const CGMapSelectionStyleList &other) __asm__("FUN_0811cba0");

private:
    int m_data[3];
};

class CGMapRouteVisibilityList {
public:
    CGMapRouteVisibilityList &operator=(const CGMapRouteVisibilityList &other) __asm__("FUN_08dcb984");

private:
    int m_data[6];
};

class CSGMapAppProxy {
public:
    void setZoomLevel(float scale, int flags) __asm__("FUN_08dcaba4");
    void setRotation(short rotation) __asm__("FUN_08dcac60");
    void setLocation(const int &index, const CGMapGeoPosition &position) __asm__("FUN_08dcac98");
    int selectObject(CSGMapAppListener *listener, const CGMapScreenPoint &point, bool isExact, int diameter, int flags) __asm__("FUN_08dcae68");
    void setManoeuverZoomEnabled(bool isEnabled) __asm__("FUN_08dcb1ac");
    void setAutoZoomEnabled(bool isEnabled) __asm__("FUN_08dcaa20");
    void setRoutePosition(const int &location, bool isVisible, int zoomLevel, int view, short scale) __asm__("FUN_08dcacf0");
    void setZoomToRoute(const CNavLocation &location, int view, short scale) __asm__("FUN_08dcad64");
    void setMapViewport(const CNavLocation &topLeft, const CNavLocation &bottomRight, int flags) __asm__("FUN_08dcabec");
    void setCarPosition(short x, short y) __asm__("FUN_08dcadcc");
    void startScrollAlongRoute(int direction, const int &position, int distance, int flags) __asm__("FUN_08dcafc0");
    void selectManoeuverView(int view, int instance, short scale, int flags) __asm__("FUN_08dcb050");
    void startScroll(short direction, unsigned short speed) __asm__("FUN_08dcaf44");
    void configureSelectionStyles(const CGMapSelectionStyleList &styles, int type) __asm__("FUN_08dcb11c");
    void configureRouteVisibility(const CGMapRouteVisibilityList &routes, int activeIndex, int activeZoom) __asm__("FUN_08dcb9c4");
    int showObjects(CSGMapAppListener *listener, const int &type, const CGMapObjectList &objects) __asm__("FUN_08dcb838");

private:
    CSGMapAppRequest *createRequest(int kind) __asm__("FUN_08dca898");
    void track(unsigned attribute, int id, CSGMapAppListener *listener) __asm__("FUN_08094130");
    void send(CSGMapAppRequest *request) __asm__("FUN_08093164");

    char m_pad0[16];
    int m_requestId;
};

#endif
