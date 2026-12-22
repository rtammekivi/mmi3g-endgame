/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CGMapSubjectC2Ev=0x08d20cbc _ZN20CGCarPositionTimeoutC2Ev=0x0808581c _ZTV17CGCarPositionData=0x098324f4 _ZN13CGCarPositionC1Ev=0x08d203e4 _ZN18CGCarPositionTimerC1EP20CGCarPositionTimeout=0x08094968 __fpscr_values=0x09a61230 */
#include "CHBTrace.h"
#include "CGMapViewCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo setIntervalTrace __asm__("d_09d0ce30");
extern const CHBTraceInfo setSourceTrace __asm__("d_09d0ce54");
extern const char carPositionFile[] __asm__("s_09832544");
extern const char intervalFormat[] __asm__("s_0983255c");

class CGCarPositionListener;

class CGCarPositionSource {
public:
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
    virtual void timedOut();

private:
    int m_reserved[3];
};

class CGCarPositionListener {
public:
    virtual void positionChanged();
};

class CGCarPosition {
public:
    CGCarPosition() __asm__("FUN_08d203e4");
    double m_heading[2];
    double m_reserved[2];
    unsigned short m_direction;
    int m_state[9];
    signed char m_level;
    int m_offset;
    int m_index;
};

class CGCarPositionTimer {
public:
    CGCarPositionTimer(CGCarPositionTimeout *client);

private:
    int m_reserved[4];
};

class CGCarPositionData : public CGMapSubject, public CGCarPositionTimeout, public CGCarPositionListener {
public:
    void setInterval(const int interval) __asm__("FUN_08d20460");
    void setSource(CGCarPositionSource *const source) __asm__("FUN_08d204f0");

private:
    int m_reservedPosition;
    char m_position[80];
    float m_distance;
    CGCarPositionTimer m_timer;
    int m_count;
    int m_interval;
    void *m_view;
    int m_isFirst;
    int m_isActive;
    CGCarPositionSource *m_source;
};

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
