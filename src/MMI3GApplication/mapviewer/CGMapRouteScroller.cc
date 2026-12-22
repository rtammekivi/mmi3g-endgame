/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CGMapEventListenerD2Ev=0x080857fc _ZN16CGMapScrollTimerD1Ev=0x08094ab4 _ZN18CGMapRouteScrollerD0Ev=0x0935d9c8 _ZTV18CGMapRouteScroller=0x09a169b8 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGPathPositionC1Ev=0x08d30fc0 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo scrollerInfo __asm__("d_09d8bda4");
extern const char msgOriginalPosition[] __asm__("s_09a169cc");
extern const char msgNoNextPosition[] __asm__("s_09a169f8");
extern const char msgUpdatedPosition[] __asm__("s_09a16a38");
extern const char msgCarPosition[] __asm__("s_09a16a60");

int absValue(int value) __asm__("FUN_0804cdac");

class CGMapWorldPoint {
public:
    CGMapWorldPoint(const CGMapWorldPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGMapWorldPoint &operator=(const CGMapWorldPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    double m_x;
    double m_y;
};

short headingBetween(const CGMapWorldPoint &from, const CGMapWorldPoint &to) __asm__("FUN_0935db0c");

class CGPathKey {
public:
    CGPathKey(const CGPathKey &other)
        : m_type(other.m_type)
    {
        m_tile = other.m_tile;
        m_object = other.m_object;
        m_index = other.m_index;
        m_level = other.m_level;
    }
    CGPathKey &operator=(const CGPathKey &other)
    {
        m_tile = other.m_tile;
        m_object = other.m_object;
        m_index = other.m_index;
        m_level = other.m_level;
        m_type = other.m_type;
        return *this;
    }

    int m_tile;
    int m_object;
    int m_index;
    int m_level;
    signed char m_type;
};

class CGPathPosition {
public:
    CGPathPosition();
    CGPathKey key() const { return m_key; }
    CGPathPosition &operator=(const CGPathPosition &other) __asm__("FUN_08d31004");

    CGPathKey m_key;
    int m_offset;
    CGMapWorldPoint m_point;
};

struct CGCarPathState {
    CGMapWorldPoint m_point;
    int m_16[5];
    int m_offset;
};

class CGCarPosition {
public:
    const CGCarPathState &state() const { return m_state; }

    char m_0[52];
    CGCarPathState m_state;
    int m_92[3];
    CGPathKey m_key;
};

class CGScrolledMapView {
public:
    void setHeading(const short &heading) __asm__("FUN_08d34420");
    void setPosition(const CGMapWorldPoint &point, int offset, const CGPathKey &key, int redraw) __asm__("FUN_08d344e4");

    char m_0[740];
    CGCarPosition *m_car;
};

class CGScrolledRoute {
public:
    int advance(CGPathPosition &position, double distance) __asm__("FUN_0933ed14");
};

class CGMapEventListener {
public:
    virtual ~CGMapEventListener();

protected:
    int m_4[3];
    CGScrolledMapView *m_view;
    CGScrolledRoute *m_route;
};

class CGMapScrollTimer {
public:
    ~CGMapScrollTimer();

private:
    int m_timer[5];
};

class CGMapRouteScroller : public CGMapEventListener {
public:
    virtual ~CGMapRouteScroller();

    void stop() __asm__("FUN_0935d810");
    int distanceBetween(const CGPathPosition &first, const CGPathPosition &second) __asm__("FUN_0935d85c");
    void step(int distance) __asm__("FUN_0935db80");

private:
    CGMapScrollTimer m_timer;
    int m_distance;
    int m_ignoresCar;
    int m_rotates;
    CGPathPosition m_position;
    short m_heading;
};

CGMapRouteScroller::~CGMapRouteScroller()
{
}

void CGMapRouteScroller::step(int distance)
{
    CHBTrace trace(&scrollerInfo);
    CGMapWorldPoint original(m_position.m_point);
    trace.info(msgOriginalPosition, original.m_x, original.m_y);
    if (!m_route->advance(m_position, distance)) {
        trace.info(msgNoNextPosition);
        stop();
        return;
    }
    trace.info(msgUpdatedPosition, m_position.m_point.m_x, m_position.m_point.m_y);
    if (!m_ignoresCar) {
        CGCarPosition *car = m_view->m_car;
        if (car) {
            const CGCarPathState &state = car->state();
            CGPathPosition carPosition;
            carPosition.m_key = car->m_key;
            carPosition.m_offset = state.m_offset;
            carPosition.m_point = state.m_point;
            trace.info(msgCarPosition, carPosition.m_point.m_x, carPosition.m_point.m_y);
            if (distanceBetween(m_position, carPosition) < 0) {
                m_position = carPosition;
                stop();
            }
        }
    }
    if (m_rotates) {
        short heading = headingBetween(original, m_position.m_point);
        if (absValue(m_heading - heading) > 1) {
            m_view->setHeading(headingBetween(original, m_position.m_point));
            m_heading = heading;
        }
    }
    m_view->setPosition(m_position.m_point, m_position.m_offset, m_position.key(), 1);
}
