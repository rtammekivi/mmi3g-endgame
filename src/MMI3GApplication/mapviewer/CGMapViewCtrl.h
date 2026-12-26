#ifndef CGMAPVIEWCTRL_H
#define CGMAPVIEWCTRL_H
#pragma interface

#include "CHBList.h"
#include "CHBTrace.h"

struct CHBEventBase {
    char p0[28];
    unsigned m_id;
};

class CHBString;

struct CGMapPoint {
    int m_x;
    int m_y;

    CGMapPoint() : m_x(0), m_y(0) {}
    CGMapPoint(int x, int y) : m_x(x), m_y(y) {}
    CGMapPoint &operator=(const CGMapPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    int x() const { return m_x; }
    int y() const { return m_y; }
    int isEmpty() const { return m_x == 0 || m_y == 0; }
    CHBString toString() const __asm__("FUN_0810f59c");
};

struct CGMapArea {
#ifdef CGMAPAREA_FLAT_ORIGIN
    int m_x;
    int m_y;
#else
    CGMapPoint m_origin;
#endif
    int m_width;
    int m_height;

    CGMapArea() __asm__("FUN_08d663f4");
    CGMapArea(const CGMapArea &other) __asm__("FUN_08d6642a");
    CGMapArea(const CGMapPoint &first, const CGMapPoint &second);
    int operator!=(const CGMapArea &other) const __asm__("FUN_08d664a0");
    CGMapArea &operator=(const CGMapArea &other) __asm__("FUN_080bbd40");
#ifdef CGMAPAREA_FLAT_ORIGIN
    const CGMapPoint &origin() const { return *reinterpret_cast<const CGMapPoint *>(&m_x); }
    void setOrigin(const CGMapPoint &origin)
    {
        m_x = origin.m_x;
        m_y = origin.m_y;
    }
    void setOrigin(int x, int y) { setOrigin(CGMapPoint(x, y)); }
#else
    const CGMapPoint &origin() const { return m_origin; }
    void setOrigin(const CGMapPoint &origin) { m_origin = origin; }
    void setOrigin(int x, int y) { m_origin = CGMapPoint(x, y); }
#endif
    const CGMapPoint &extent() const { return *reinterpret_cast<const CGMapPoint *>(&m_width); }
    const int &width() const { return m_width; }
    const int &height() const { return m_height; }
    int right() const __asm__("FUN_081232cc");
    int bottom() const __asm__("FUN_081233c4");
    void setWidth(int width) __asm__("FUN_08114e80");
    void setHeight(int height) __asm__("FUN_08114e98");
};

struct CGMapViewport {
    CGMapArea m_window;
    CGMapArea m_visibleArea;

    CGMapViewport &operator=(const CGMapViewport &other) __asm__("FUN_08d678c4");
};

struct CGMapWindowSettings {
    CGMapPoint m_position;
    char p8[24];
    int m_zoomState;
    int m_isShown;
    int m_isTransparent;
    int m_isEnabled;
};

struct CGMapWindowState {
    CGMapPoint m_size;
    int m_zoomState;
    int m_isShown;
    int m_isEnabled;

    CGMapWindowState &operator=(const CGMapWindowState &other) __asm__("FUN_08d671ee");
    CGMapWindowState &operator=(const CGMapWindowSettings &other) __asm__("FUN_08d67216");
};

struct CGMapUpdateEvent {
    int m_type;
    int m_instance;
    int m_id;
    unsigned char m_role;

    CGMapUpdateEvent(int type, unsigned char role, int instance, int id) __asm__("FUN_08126c52");
    CGMapUpdateEvent(const CGMapUpdateEvent &other) __asm__("FUN_08126c7a");
    ~CGMapUpdateEvent() __asm__("FUN_08126c6c");
};

class CGMapEventListener;

class CGMapViewCtrl {
public:
    CGMapViewCtrl(int instance, unsigned char role);
    virtual ~CGMapViewCtrl();
    virtual void processEvent(const CHBEventBase &event) = 0;

    void fire(const CGMapUpdateEvent &event) __asm__("FUN_08126af8");
    void notifyWindow(int id) __asm__("FUN_08121a60");
    void notifyMap(int id) __asm__("FUN_081225f8");
    void notify(int id) __asm__("FUN_0811e570");

    void setListener(CGMapEventListener *listener) { m_listener = listener; }

    CGMapEventListener *m_listener;
    int m_instance;
    unsigned char m_role;
};

#endif
