/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-builtin -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZTV13CGMapScroller=0x09832874 _ZN13CGMapScrollerC1EP9CGMapView=0x08d221a0 abs=0x0804cdac __sdivsi3_i4=0x08048e3c __fpscr_values=0x09a61230 */
#include "CGMapView.h"

extern "C" int abs(int value);
double sqrt(double value) __asm__("FUN_08048dcc");
double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
inline double sin(double angle) { return _Sin(angle, 0); }
inline double cos(double angle) { return _Sin(angle, 1); }

extern const CHBTraceInfo doStepTrace __asm__("d_09d0cff0");
extern const CHBTraceInfo startDirectionTrace __asm__("d_09d0cfe4");
extern const CHBTraceInfo startStepTrace __asm__("d_09d0d014");
extern const char scrollingFormat[] __asm__("s_098328a0");
extern const char lastStepText[] __asm__("s_098328b0");

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void timerExpired();

private:
    int m_reserved[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);

private:
    int m_timer[4];
};

class CGMapScrollObserver {
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void reserved29();
    virtual void reserved30();
    virtual void reserved31();
    virtual void reserved32();
    virtual void reserved33();
    virtual void reserved34();
    virtual void reserved35();
    virtual void reserved36();
    virtual void reserved37();
    virtual void reserved38();
    virtual void reserved39();
    virtual void reserved40();
    virtual void reserved41();
    virtual void reserved42();
    virtual void reserved43();
    virtual void reserved44();
    virtual void reserved45();
    virtual void reserved46();
    virtual void reserved47();
    virtual void reserved48();
    virtual void reserved49();
    virtual void reserved50();
    virtual void scrollStateChanged(const int &state, const int &x, const int &y);
};

struct CGMapScrollRegistry {
    char m_reserved[28];
    int m_isActive;
    CGMapScrollObserver *m_observer;
};

extern CGMapScrollRegistry scrollRegistry __asm__("d_09d8bcfc");

class CGMapScroller : public CHBTimerListener {
public:
    CGMapScroller(CGMapView *view);
    virtual void start(const CGMapPosition &step, const int &interval);
    virtual void stop();
    virtual void reserved5();
    virtual void reserved6();
    virtual void moved();
    void scrollInDirection(const CGMapPoint &direction, const unsigned &speed) __asm__("FUN_08d21c44");
    void scrollBy(const CGMapPosition &step, const double &angle, const double &distance, const int &interval) __asm__("FUN_08d21e98");
    void doStep() __asm__("FUN_08d21fd4");

private:
    void doFirstStep() __asm__("FUN_08d21d8c");

    CGMapView *m_view;
    CHBTimer m_timer;
    CGMapPosition m_step;
    int m_interval;
    int m_isStepping;
    int m_isLimited;
    double m_remaining;
    double m_angle;
    double m_stepLength;
};

CGMapScroller::CGMapScroller(CGMapView *view) : m_view(view), m_timer(this), m_step(0, 0), m_interval(0), m_isStepping(0), m_isLimited(0)
{
}

void CGMapScroller::scrollInDirection(const CGMapPoint &direction, const unsigned &speed)
{
    CHBTrace trace(&startDirectionTrace);
    CGMapPosition step(0, 0);
    const int x = direction.m_x;
    if (x)
        step.setX(x / abs(x));
    const int y = direction.m_y;
    if (y)
        step.setY(y / abs(y));
    double length = m_view->styles().scrollSpeeds().length(speed);
    step.m_x *= length;
    step.m_y *= length;
    trace.info(scrollingFormat, step.m_x, step.m_x);
    start(step, m_view->styles().scrollSpeeds().interval(speed));
}

void CGMapScroller::doFirstStep()
{
    CHBTrace trace(&startStepTrace);
    m_view->requestJob();
    if (m_isLimited) {
        if (m_remaining <= m_stepLength) {
            m_step.setX(m_remaining * sin(m_angle));
            m_step.setY(m_remaining * cos(m_angle));
            m_isStepping = 1;
            m_view->dragCenter(m_step);
            m_isStepping = 0;
            m_remaining = 0;
            return;
        }
        m_remaining -= m_stepLength;
    }
    m_isStepping = 1;
    m_view->dragCenter(m_step);
}

void CGMapScroller::scrollBy(const CGMapPosition &step, const double &angle, const double &distance, const int &interval)
{
    m_isLimited = 1;
    m_stepLength = sqrt(step.m_x * step.m_x + step.m_y * step.m_y);
    m_interval = interval;
    m_remaining = distance;
    m_angle = angle;
    m_step = step;
    doFirstStep();
    moved();
}

void CGMapScroller::doStep()
{
    CHBTrace trace(&doStepTrace);
    if (m_isLimited) {
        if (m_remaining <= m_stepLength) {
            trace.info(lastStepText);
            m_step.setX(m_remaining * sin(m_angle));
            m_step.setY(m_remaining * cos(m_angle));
            m_isStepping = 1;
            m_view->dragCenter(m_step);
            m_remaining = 0;
            stop();
            if (scrollRegistry.m_observer && scrollRegistry.m_isActive)
                scrollRegistry.m_observer->scrollStateChanged(6, 0, 0);
            return;
        }
        m_remaining -= m_stepLength;
    }
    m_view->dragCenter(m_step);
}
