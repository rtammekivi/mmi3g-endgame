/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CGMapSubjectC2Ev=0x08d20cbc _ZN20CGCarPositionTimeoutC2Ev=0x0808581c _ZTV17CGCarPositionData=0x098324f4 _ZN13CGCarPositionC1Ev=0x08d203e4 _ZN8CHBTimerC2EP20CGCarPositionTimeout=0x08094968 __fpscr_values=0x09a61230 */
#include "CHBTrace.h"
#include "CGMapViewCtrl.h"
#include "CGMap2DCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo setIntervalTrace __asm__("d_09d0ce30");
extern const CHBTraceInfo setSourceTrace __asm__("d_09d0ce54");
extern const CHBTraceInfo handleEventTrace __asm__("d_09d0ce3c");
extern const char eventArrivedText[] __asm__("s_0983256c");
extern const char noCarPositionText[] __asm__("s_09832594");
extern const char carPositionFormat[] __asm__("s_098325c0");
extern const char carPositionFile[] __asm__("s_09832544");
extern const char intervalFormat[] __asm__("s_0983255c");

class CGCarPositionListener;

struct CGMapTileKey {
    CGMapTileKey() : m_x(0), m_y(0), m_level(0), m_offset(0), m_layer(-18) {}
    void clear()
    {
        m_x = 0;
        m_y = 0;
        m_level = 0;
        m_offset = 0;
        m_layer = -18;
    }
    CGMapTileKey &operator=(const CGMapTileKey &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_level = other.m_level;
        m_offset = other.m_offset;
        m_layer = other.m_layer;
        return *this;
    }

    int m_x;
    int m_y;
    int m_level;
    int m_offset;
    signed char m_layer;
};

struct CGRoadPosition {
    CGRoadPosition() : m_offset(0), m_direction(0) {}
    void clear()
    {
        m_offset = 0;
        m_direction = 0;
    }

    int m_offset;
    int m_direction;
};

struct CGMatchedCarPosition {
    short m_direction;
    int m_reserved[3];
    int m_mapLongitude;
    int m_mapLatitude;
    int m_height;
    int m_carLongitude;
    int m_carLatitude;
    int m_longitude;
    int m_latitude;
    CGMapTileKey m_tile;
    int m_offset;
    int m_index;
    int m_segment;
    CGRoadPosition m_road;
};

struct CGCarPositionEvent {
    int m_type;
    int m_id;
};

class CGMapView {
public:
    void carPositionChanged() __asm__("FUN_08d3b618");
};

class CGCarPositionSource {
public:
    const CGMatchedCarPosition &matchedPosition(int &state) __asm__("FUN_08c84104");
    void setInterval(CGCarPositionListener *listener, const int &interval) __asm__("FUN_08c84dd4");
    void setDistance(CGCarPositionListener *listener, const unsigned &distance) __asm__("FUN_08c83f90");
};

class CGMapSubject {
public:
    CGMapSubject();
    virtual void reserved0();
    virtual void reserved1();
    virtual void changed();

private:
    int m_reserved[6];
};

class CGCarPositionTimeout {
public:
    CGCarPositionTimeout();
    virtual void reserved0();
    virtual void reserved1();
    virtual void timedOut();

private:
    int m_reserved[3];
};

class CGCarPositionListener {
public:
    virtual void positionChanged();
};

class CGCarPositionObserver {
public:
    virtual void observed();
};

class CGCarPosition {
public:
    CGCarPosition();

    CGMapPosition m_car;
    CGMapPosition m_map;
    short m_direction;
    int m_index;
    int m_segment;
    CGRoadPosition m_road;
    CGMapTileKey m_tile;
    int m_offset;
    int m_counter;
};

class CHBTimer {
public:
    CHBTimer(CGCarPositionTimeout *client);

private:
    int m_reserved[4];
};

class CGCarPositionData;

class CGCarPositionTimer : public CHBTimer {
public:
    CGCarPositionTimer(CGCarPositionTimeout *data) : CHBTimer(data) {}
};

class CGCarPositionData : public CGMapSubject, public CGCarPositionTimeout, public CGCarPositionListener, public CGCarPositionObserver {
public:
    CGCarPositionData(CGMapView *view, int interval);
    virtual void timedOut();
    virtual void positionChanged();
    virtual void observed();
    virtual void reset();
    void handleEvent(const CGCarPositionEvent &event) __asm__("FUN_08d205ac");
    void setInterval(const int interval) __asm__("FUN_08d20460");
    void setSource(CGCarPositionSource *const source) __asm__("FUN_08d204f0");

private:
    CGCarPositionData *self() __asm__("FUN_08d20450");
    CGCarPositionTimeout *timeout() { return self(); }

    CGCarPosition m_position;
    float m_distance;
    CGCarPositionTimer m_timer;
    int m_count;
    int m_interval;
    CGMapView *m_view;
    int m_isFirst;
    int m_isActive;
    CGCarPositionSource *m_source;
};

void CGCarPositionData::handleEvent(const CGCarPositionEvent &event)
{
    CHBTrace trace(&handleEventTrace);
    if (!m_isActive)
        return;
    switch (event.m_id) {
    case 0x80000000:
        hbAssertFailed(122, carPositionFile);
        break;
    case 0xc0000001:
        trace.info(eventArrivedText);
        if (event.m_type == 514) {
            if (!m_source) {
                hbAssertFailed(134, carPositionFile);
                break;
            }
            int state;
            const CGMatchedCarPosition &position = m_source->matchedPosition(state);
            if (position.m_longitude || position.m_latitude) {
                m_position.m_car.setX(position.m_longitude * 0.0072);
                m_position.m_car.setY(position.m_latitude / 90.0);
            } else {
                trace.error(noCarPositionText);
                m_position.m_car.setX(position.m_carLongitude);
                m_position.m_car.setY(position.m_carLatitude);
            }
            m_position.m_map.setX(position.m_mapLongitude * 0.0072);
            m_position.m_map.setY(position.m_mapLatitude / 90.0);
            m_position.m_direction = position.m_direction + 90;
            m_position.m_index = position.m_index;
            m_position.m_segment = position.m_segment;
            m_position.m_road = position.m_road;
            m_position.m_tile = position.m_tile;
            m_position.m_offset = position.m_offset;
            m_view->carPositionChanged();
            m_position.m_counter++;
            m_count++;
            trace.info(carPositionFormat, position.m_road.m_offset, position.m_road.m_direction, position.m_index, position.m_direction, m_count);
        } else
            hbAssertFailed(191, carPositionFile);
        break;
    }
}

void CGCarPositionData::setInterval(const int interval)
{
    CHBTrace trace(&setIntervalTrace);
    m_interval = interval;
    if (!m_source)
        hbAssertFailed(98, carPositionFile);
    else {
        trace.info(intervalFormat, interval);
        m_source->setInterval(this, m_interval);
    }
}

void CGCarPositionData::setSource(CGCarPositionSource *const source)
{
    CHBTrace trace(&setSourceTrace);
    m_source = source;
    if (!source)
        hbAssertFailed(84, carPositionFile);
    else {
        setInterval(m_interval);
        m_source->setDistance(this, (unsigned)m_distance);
    }
}
