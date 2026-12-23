/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _Znwj=0x0807e738 _ZN13CGMapScrollerC1EP9CGMapView=0x08d221a0 _ZN38CGMapSoftScrollingCurveProfileParabolaC1Ev=0x0935f790 _ZTV33CGMapSoftScrollingCurveController=0x09a16d30 _ZN33CGMapSoftScrollingCurveControllerC1EP9CGMapView=0x0935e8d0 */
#include "CGMapSoftScrollingCurveProfile.h"
#include "CGMapViewportCamera.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceScroll __asm__("d_09d8bdbc");
extern const CHBTraceInfo traceProcessTimer __asm__("d_09d8bdb0");
extern const char msgScroll[] __asm__("s_09a16d5c");
extern const char msgProcessEvent[] __asm__("s_09a16d88");

class CGMapView;

class CGMapScroller : public CHBTimerListener {
public:
    CGMapScroller(CGMapView *view);
    virtual void processTimerEvent();
    virtual void start(const CGMapScrollOffset &step, const int &interval);
    virtual void stop();
    virtual void scrollBy(const CGMapScrollOffset &step, const double &angle, const double &distance, const int &interval);
    double remaining() const { return m_remaining; }

private:
    CGMapView *m_view;
    int m_timer[4];
    CGMapScrollOffset m_step;
    int m_interval;
    int m_isStepping;
    int m_isLimited;
    double m_remaining;
    double m_angle;
    double m_stepLength;
};

class CGMapSoftScrollingCurveController : public CHBTimerListener {
public:
    CGMapSoftScrollingCurveController(CGMapView *view);
    virtual ~CGMapSoftScrollingCurveController();
    virtual void processTimerEvent() __asm__("FUN_0935e724");
    virtual void configure(const double &angle, const unsigned short &interval, const unsigned short &stepInterval,
                           const double &acceleration, const double &time, const int &isContinued,
                           const unsigned short &speed) __asm__("FUN_0935e48c");
    virtual void scroll() __asm__("FUN_0935e564");
    virtual void scrollBy(const double &distance) __asm__("FUN_0935e600");
    virtual void stop() __asm__("FUN_0935e690");

private:
    CGMapView *m_view;
    CHBTimer m_timer;
    unsigned short m_interval;
    unsigned short m_stepInterval;
    int m_40;
    int m_isScrolling;
    CGMapScroller *m_scroller;
    CGMapSoftScrollingCurveProfile *m_profile;
    int m_isLimited;
};

CGMapSoftScrollingCurveController::CGMapSoftScrollingCurveController(CGMapView *view)
    : m_view(view), m_timer(this), m_interval(1000), m_stepInterval(50), m_isScrolling(0)
{
    m_scroller = new CGMapScroller(m_view);
    m_profile = new CGMapSoftScrollingCurveProfileParabola;
    m_isLimited = 0;
    m_timer.stop();
}

void CGMapSoftScrollingCurveController::configure(const double &angle, const unsigned short &interval,
                                                  const unsigned short &stepInterval, const double &acceleration,
                                                  const double &time, const int &isContinued,
                                                  const unsigned short &speed)
{
    m_isScrolling = 0;
    m_timer.stop();
    m_interval = interval;
    m_stepInterval = stepInterval;
    if (!m_profile)
        return;
    if (!isContinued)
        m_profile->reset();
    m_profile->setAcceleration(acceleration);
    m_profile->setAngle(angle);
    m_profile->setInterval(time);
    m_profile->setSpeed(speed);
}

void CGMapSoftScrollingCurveController::scroll()
{
    CHBTrace trace(&traceScroll);
    trace.info(msgScroll);
    m_isScrolling = 1;
    m_timer.stop();
    m_timer.start(m_interval, -1);
    m_isLimited = 0;
    if (m_profile)
        m_scroller->start(m_profile->getOffset(), m_stepInterval);
}

void CGMapSoftScrollingCurveController::scrollBy(const double &distance)
{
    m_isScrolling = 1;
    m_timer.stop();
    m_timer.start(m_interval, -1);
    m_isLimited = 1;
    if (m_profile)
        m_scroller->scrollBy(m_profile->getOffset(), m_profile->angle(), distance, m_stepInterval);
}

void CGMapSoftScrollingCurveController::stop()
{
    m_timer.stop();
    m_isScrolling = 0;
    if (m_scroller)
        m_scroller->stop();
    if (m_profile)
        m_profile->reset();
}

void CGMapSoftScrollingCurveController::processTimerEvent()
{
    CHBTrace trace(&traceProcessTimer);
    trace.info(msgProcessEvent);
    if (m_profile && m_scroller) {
        m_scroller->stop();
        if (m_isLimited) {
            if (m_scroller->remaining() != 0)
                m_scroller->scrollBy(m_profile->getOffset(), m_profile->angle(), m_scroller->remaining(), m_stepInterval);
            else
                stop();
        } else {
            m_scroller->start(m_profile->getOffset(), m_stepInterval);
        }
    }
}
