/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CGMapRouteScrollerD0Ev=0x0935d9c8 _ZTV18CGMapRouteScroller=0x09a169b8 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGPathPositionC1Ev=0x08d30fc0 __fpscr_values=0x09a61230 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN9CHBStringD1Ev=0x08077774 _ZN18CGMapRouteScrollerC1EP17CGScrolledMapViewP15CGScrolledRouteii=0x0935da30 */
#pragma interface
#include "CGMapViewportCamera.h"
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo scrollerInfo __asm__("d_09d8bda4");
extern const char msgOriginalPosition[] __asm__("s_09a169cc");
extern const char msgNoNextPosition[] __asm__("s_09a169f8");
extern const char msgUpdatedPosition[] __asm__("s_09a16a38");
extern const char msgCarPosition[] __asm__("s_09a16a60");

extern const CHBTraceInfo traceStop __asm__("d_09d8bd80");
extern const CHBTraceInfo traceStart __asm__("d_09d8bd8c");
extern const CHBTraceInfo traceScroll __asm__("d_09d8bd98");
extern const CHBTraceInfo traceFindStart __asm__("d_09d8bd74");
extern const char msgNoCarPosition[] __asm__("s_09a16a84");
extern const char msgFindingRoute[] __asm__("s_09a16aa8");
extern const char msgNoEndIndex[] __asm__("s_09a16acc");
extern const char msgInvalidStart[] __asm__("s_09a16b04");
extern const char textErrorReturned[] __asm__("s_09a16b18");
extern const char fileCGMapRouteScroller[] __asm__("s_09a16b3c");
extern const char textLine[] __asm__("s_09a16b54");
extern const char msgFindingSegment[] __asm__("s_09a16b58");
extern const char msgNoDescriptor[] __asm__("s_09a16b84");
extern const char msgFound[] __asm__("s_09a16ba0");
extern const char msgInProgress[] __asm__("s_09a16bb4");
extern const char msgNothingToDo[] __asm__("s_09a16be4");
extern const char msgNoScrollPosition[] __asm__("s_09a16bf4");

void hbSyslog(int code, int severity, const char *format, ...) __asm__("FUN_08082e60");
int hbPrintf(const char *format, ...) __asm__("FUN_08048fc4");
float absolute(float value) __asm__("FUN_08049f68");
float arcTangent(float y, float x) __asm__("FUN_0935d948");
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

struct CGMapWorldOffset {
    CGMapWorldOffset(double x, double y) : m_x(x), m_y(y) {}

    double m_x;
    double m_y;
};

struct CGMapGridPoint {
    void convertTo(CGMapWorldPoint &point) const __asm__("FUN_0935d920");

    int m_x;
    int m_y;
};

short headingBetween(const CGMapWorldPoint &from, const CGMapWorldPoint &to) __asm__("FUN_0935db0c");

class CGPathKey {
public:
    CGPathKey() : m_tile(0), m_object(0), m_index(0), m_level(0), m_type(-18) {}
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
    int operator!=(const CGPathKey &other) const
    {
        return (unsigned char)other.m_type != (unsigned char)m_type || other.m_tile != m_tile ||
               other.m_object != m_object || other.m_index != m_index || other.m_level != m_level;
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
    int m_40;
    CGMapGridPoint m_location;
};

class CGCarPosition {
public:
    const CGCarPathState &state() const { return m_state; }

    char m_0[52];
    CGCarPathState m_state;
    CGPathKey m_key;
};

class CGScrolledMapView {
public:
    void setHeading(const short &heading) __asm__("FUN_08d34420");
    void setPosition(const CGMapWorldPoint &point, int offset, const CGPathKey &key, int redraw) __asm__("FUN_08d344e4");

    char m_0[740];
    CGCarPosition *m_car;
    char m_744[0x99d0 - 744];
    short m_heading;
};

class CGScrolledWay {
public:
    CGPathKey segment() const __asm__("FUN_08164ee0");
};

struct CGScrolledWayList {
    const CGScrolledWay &at(int index) const __asm__("FUN_08d46b18");

    int m_count;
};

struct CGScrolledRouteCard {
    int m_0;
    CGScrolledWayList m_ways;
};

struct CGScrolledSectionCard {
    int m_0;
    CGPathKey m_segment;
    int m_24;
    int m_first;
    int m_last;
};

struct CGScrolledDescriptor {
    const CGScrolledRouteCard &routeCard() const __asm__("FUN_08d30710");
    const CGScrolledSectionCard &sectionCard() const __asm__("FUN_08d30722");

    int m_hasRoute;
    int m_hasSection;
};

class CGScrolledRoute {
public:
    int advance(CGPathPosition &position, double distance) __asm__("FUN_0933ed14");
    CGMapGridPoint point(const CGPathKey &key, int index) __asm__("FUN_0933ecbc");
    int lastIndex(const CGPathKey &key) __asm__("FUN_0933f000");
    int visibleRoute(CGPathKey &key) __asm__("FUN_0933ef34");
};

class CGMapRouteScroller : public CHBTimerListener {
public:
    enum StartPosition { StartFirst, StartLast, StartCar, StartCurrent };

    CGMapRouteScroller(CGScrolledMapView *view, CGScrolledRoute *route, int interval, int distance);
    virtual ~CGMapRouteScroller();

    void stop() __asm__("FUN_0935d810");
    int distanceBetween(const CGPathPosition &first, const CGPathPosition &second) __asm__("FUN_0935d85c");
    void step(int distance) __asm__("FUN_0935db80");
    void start(const CGScrolledDescriptor &descriptor, unsigned start, int isBackward, int ignoresCar, int rotates)
        __asm__("FUN_0935e144");
    void scroll(const CGScrolledDescriptor &descriptor, unsigned start, int distance, int ignoresCar)
        __asm__("FUN_0935e25c");

private:
    int findStartPosition(const CGScrolledDescriptor &descriptor, unsigned start, int ignoresCar,
                          CGPathPosition &position) __asm__("FUN_0935dd88");

    CGScrolledMapView *m_view;
    CGScrolledRoute *m_route;
    CHBTimer m_timer;
    int m_interval;
    int m_distance;
    int m_ignoresCar;
    int m_rotates;
    CGPathPosition m_position;
    short m_heading;
};

void CGMapRouteScroller::stop()
{
    CHBTrace trace(&traceStop);
    if (m_timer.isRunning())
        m_timer.stop();
}

int CGMapRouteScroller::distanceBetween(const CGPathPosition &first, const CGPathPosition &second)
{
    if (first.m_key != second.m_key)
        return 0x7fffffff;
    if (first.m_offset != second.m_offset)
        return first.m_offset - second.m_offset;
    CGMapGridPoint point = m_route->point(first.m_key, first.m_offset);
    int firstX = (int)first.m_point.m_x - point.m_x;
    int firstY = (int)first.m_point.m_y - point.m_y;
    int secondX = (int)second.m_point.m_x - point.m_x;
    int secondY = (int)second.m_point.m_y - point.m_y;
    return firstX * firstX + firstY * firstY - secondX * secondX - secondY * secondY;
}

float arcTangent(float y, float x)
{
    const float height = absolute(y) + 0.0001220703125f;
    float angle;
    if (x >= 0.0f) {
        const float ratio = (x - height) / (x + height);
        angle = 0.7853981852531433f - 0.7853981852531433f * ratio;
    } else {
        const float ratio = (x + height) / (height - x);
        angle = 2.356194496154785f - 0.7853981852531433f * ratio;
    }
    if (y < 0.0f)
        return -angle;
    return angle;
}

CGMapRouteScroller::~CGMapRouteScroller()
{
}

CGMapRouteScroller::CGMapRouteScroller(CGScrolledMapView *view, CGScrolledRoute *route, int interval, int distance)
    : m_view(view), m_route(route), m_timer(this), m_interval(interval), m_distance(distance), m_ignoresCar(1),
      m_rotates(0)
{
    m_heading = view->m_heading;
    m_position.m_offset = 0;
    m_route->visibleRoute(m_position.m_key);
    if (m_position.m_key != CGPathKey())
        m_route->point(m_position.m_key, 0).convertTo(m_position.m_point);
}

short headingBetween(const CGMapWorldPoint &from, const CGMapWorldPoint &to)
{
    const CGMapWorldOffset offset(to.m_x - from.m_x, to.m_y - from.m_y);
    return (short)(arcTangent(-(float)offset.m_y, (float)offset.m_x) * 57.295780181884766f) + 90;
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

int CGMapRouteScroller::findStartPosition(const CGScrolledDescriptor &descriptor, unsigned start, int ignoresCar,
                                          CGPathPosition &position)
{
    CHBTrace trace(&traceFindStart);
    CGCarPosition *car = m_view->m_car;
    if (!car) {
        trace.info(msgNoCarPosition);
        return 0;
    }
    const CGCarPathState &state = car->state();
    if (descriptor.m_hasRoute) {
        trace.info(msgFindingRoute);
        const CGScrolledWayList &ways = descriptor.routeCard().m_ways;
        switch (start) {
        case StartFirst:
            position.m_offset = 0;
            position.m_key = ways.at(0).segment();
            m_route->point(position.m_key, 0).convertTo(position.m_point);
            break;
        case StartLast: {
            position.m_key = ways.at(ways.m_count - 1).segment();
            int index = m_route->lastIndex(position.m_key);
            if (index < 0) {
                trace.info(msgNoEndIndex);
                return 0;
            }
            position.m_offset = index;
            m_route->point(position.m_key, index).convertTo(position.m_point);
            break;
        }
        case StartCar:
            position.m_key = ways.at(0).segment();
            position.m_offset = state.m_offset;
            state.m_location.convertTo(position.m_point);
            break;
        case StartCurrent:
            break;
        default: {
            CHBString text;
            text.format(textErrorReturned, fileCGMapRouteScroller, 304, msgInvalidStart);
            hbSyslog(0, 1, text.c_str());
            hbPrintf(textLine, text.c_str());
        }
        }
    } else if (descriptor.m_hasSection) {
        trace.info(msgFindingSegment);
        const CGScrolledSectionCard &section = descriptor.sectionCard();
        switch (start) {
        case StartFirst:
            position.m_offset = section.m_first;
            position.m_key = section.m_segment;
            m_route->point(position.m_key, position.m_offset).convertTo(position.m_point);
            break;
        case StartLast:
            position.m_offset = section.m_last;
            position.m_key = section.m_segment;
            m_route->point(position.m_key, position.m_offset).convertTo(position.m_point);
            break;
        case StartCar:
            position.m_offset = state.m_offset;
            position.m_key = section.m_segment;
            state.m_location.convertTo(position.m_point);
            break;
        case StartCurrent:
            break;
        default: {
            CHBString text;
            text.format(textErrorReturned, fileCGMapRouteScroller, 335, msgInvalidStart);
            hbSyslog(0, 1, text.c_str());
            hbPrintf(textLine, text.c_str());
        }
        }
    } else {
        trace.info(msgNoDescriptor);
    }
    trace.info(msgFound, position.m_point.m_x, position.m_point.m_y);
    return 1;
}

void CGMapRouteScroller::start(const CGScrolledDescriptor &descriptor, unsigned start, int isBackward, int ignoresCar,
                               int rotates)
{
    CHBTrace trace(&traceStart);
    if (m_timer.isRunning()) {
        trace.info(msgInProgress);
        return;
    }
    if (!findStartPosition(descriptor, start, ignoresCar, m_position)) {
        trace.info(msgNothingToDo);
        return;
    }
    const int distance = m_distance;
    if (isBackward ? -distance < 0 : distance < 0)
        m_distance = -distance;
    m_ignoresCar = ignoresCar;
    m_rotates = rotates;
    m_view->setPosition(m_position.m_point, m_position.m_offset, m_position.key(), 1);
    m_timer.start(m_interval, -1);
}

void CGMapRouteScroller::scroll(const CGScrolledDescriptor &descriptor, unsigned start, int distance, int ignoresCar)
{
    CHBTrace trace(&traceScroll);
    if (m_timer.isRunning()) {
        trace.info(msgInProgress);
        return;
    }
    if (!findStartPosition(descriptor, start, ignoresCar, m_position)) {
        trace.info(msgNoScrollPosition);
        return;
    }
    m_ignoresCar = ignoresCar;
    step(distance);
}
