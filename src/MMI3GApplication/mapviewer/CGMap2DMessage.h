#ifndef CGMAP2DMESSAGE_H
#define CGMAP2DMESSAGE_H
#pragma interface

#include "CHBProxy.h"
#include "CHBStub.h"

class CHBInputStream;

struct CGMap2DPosition {
    CGMap2DPosition() : m_x(0), m_y(0) {}
    CGMap2DPosition &operator=(const CGMap2DPosition &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    int operator==(const CGMap2DPosition &other) const { return m_x == other.m_x && m_y == other.m_y; }

    double m_x;
    double m_y;
};

struct CGMap2DPoiList {
    CGMap2DPoiList();
    CGMap2DPoiList &operator=(const CGMap2DPoiList &other) __asm__("FUN_08d29cd4");

    int m_data[9];
};

struct CGMap2DSelection {
    CGMap2DSelection();
    CGMap2DSelection &operator=(const CGMap2DSelection &other) __asm__("FUN_08d32858");

    int m_data[32];
};

struct CGMap2DRouteList {
    CGMap2DRouteList();
    CGMap2DRouteList &operator=(const CGMap2DRouteList &other) __asm__("FUN_08d29e24");
    int operator==(const CGMap2DRouteList &other) const __asm__("FUN_08d29140");

    int m_data[8];
};

struct CGMap2DStatus {
    CGMap2DStatus();
    CGMap2DStatus &operator=(const CGMap2DStatus &other) __asm__("FUN_08123e94");

    int m_data[13];
};

struct CGMap2DRestrictionList {
    CGMap2DRestrictionList();
    CGMap2DRestrictionList &operator=(const CGMap2DRestrictionList &other) __asm__("FUN_08d29a3c");

    int m_data[8];
};

struct CGMap2DCameraState {
    CGMap2DCameraState();
    CGMap2DCameraState &operator=(const CGMap2DCameraState &other) __asm__("FUN_08d30b2a");

    int m_data[8];
};

struct CGMap2DRect {
    CGMap2DRect();
    CGMap2DRect &operator=(const CGMap2DRect &other) __asm__("FUN_080bbd40");

    int m_data[4];
};

struct CGMap2DArea {
    CGMap2DArea();
    CGMap2DArea &operator=(const CGMap2DArea &other) __asm__("FUN_08d28ce4");

    CGMap2DPosition m_topLeft;
    CGMap2DPosition m_bottomRight;
    int m_type;
    float m_scale;
    CGMap2DRect m_rect;
    short m_rotation;
    int m_layer;
    int m_offset[2];
};

struct CGMap2DAttributes {
    const float &scale() const { return m_scale; }
    const short &rotation() const { return m_rotation; }
    const int &viewMode() const { return m_viewMode; }
    const int &visibility() const { return m_visibility; }
    const int &zoomState() const { return m_zoomState; }
    const int &windowZoomState() const { return m_windowZoomState; }
    const CGMap2DPosition &center() const { return m_center; }
    const CGMap2DPoiList &pois() const { return m_pois; }
    const CGMap2DSelection &selection() const { return m_selection; }
    const int &selectedId() const { return m_selectedId; }
    const CGMap2DRouteList &routes() const { return m_routes; }
    const CGMap2DStatus &status() const { return m_status; }
    const CGMap2DSelection &highlighted() const { return m_highlighted; }
    const CGMap2DRestrictionList &restrictions() const { return m_restrictions; }

    float m_scale;
    short m_rotation;
    int m_viewMode;
    int m_visibility;
    int m_zoomState;
    int m_windowZoomState;
    CGMap2DPosition m_center;
    CGMap2DPoiList m_pois;
    CGMap2DSelection m_selection;
    int m_selectedId;
    CGMap2DRouteList m_routes;
    CGMap2DStatus m_status;
    CGMap2DSelection m_highlighted;
    CGMap2DRestrictionList m_restrictions;
};

struct CGMap2DPayload : CGMap2DAttributes {
    CGMap2DPayload();
    CGMap2DPayload(CHBInputStream &stream);
    CGMap2DPayload(const CGMap2DPayload &other);

    CGMap2DCameraState m_camera;
    CGMap2DSelection m_pressed;
    CGMap2DSelection m_released;
    CGMap2DPosition m_dragPosition;
    CGMap2DCameraState m_movedCamera;
    int m_requestState;
    int m_language;
    CGMap2DArea m_area;
};

CHBInputStream &operator>>(CHBInputStream &stream, CGMap2DPayload &payload) __asm__("FUN_08d2dc40");

class CGMap2DNotification : public CHBProxyMessage {
public:
    const CGMap2DAttributes &attributes() const { return m_payload; }

    CGMap2DPayload m_payload;
};

class CGMap2DReply : public CHBStubMessage {
public:
    CGMap2DReply(const CHBProcess &receiver, int type, unsigned id);
    CGMap2DAttributes &attributes() { return m_payload; }

    CGMap2DPayload m_payload;
};

#endif
