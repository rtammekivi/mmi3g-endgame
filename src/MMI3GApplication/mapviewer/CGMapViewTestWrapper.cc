/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZTV20CGMapViewTestWrapper=0x098388e8 _ZN20CGMapViewTestWrapperC1EP9CGMapView=0x08d4f6f0 */
#include "CGMapViewTestWrapper.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceTimeNeeded __asm__("d_09d0f20c");
extern const char s_timeNeeded[] __asm__("s_098389f8");
extern CGMapViewJumpStatistics jumpStatistics __asm__("d_09d8bcfc");

enum { TIMER_INTERVAL = 5000, ENDLESS = -1 };

CGMapViewTestWrapper::CGMapViewTestWrapper(CGMapView *view)
    : m_view(view), m_14(0), m_angle(0), m_startAngle(0), m_zoomIndex(0), m_isScrollTest(0), m_24(0), m_isZoomTest(0),
      m_isRotationTest(0), m_isZoomRotationTest(0), m_isMultiRotationTest(0), m_isJumpTest(0), m_44(0), m_48(0), m_4c(0),
      m_routeTimer(0), m_scrollTimer(0), m_58(10), m_5c(200000), m_60(0), m_64(0), m_68(0), m_6c(0), m_firstZoom(5000.0),
      m_78(0), m_jumps(4), m_80(0), m_88(0)
{
    m_routeTimer = new CHBTimer(this);
    m_routeTimer->start(TIMER_INTERVAL, ENDLESS);
}

int CGMapViewTestWrapper::doNextStep()
{
    if (m_isScrollTest) {
        doScrollStep(0, 0);
        return 1;
    } else if (m_isZoomTest) {
        doZoomStep(1);
        return 1;
    } else if (m_isZoomRotationTest) {
        doZoomStep(0);
        return 1;
    } else if (m_isRotationTest) {
        doRotationStep(0);
        return 1;
    } else if (m_isMultiRotationTest) {
        doMultiRotationStep();
        return 1;
    } else if (m_isJumpTest) {
        doJumpStep();
        return 1;
    }
    return 0;
}

void CGMapViewTestWrapper::testJump(int jumps)
{
    m_zoomIndex = 0;
    m_isJumpTest = 1;
    m_jumps = jumps;
    m_firstZoom = m_view->zoomLevels()[0];
    jumpStatistics.m_count = 0;
    if (m_view->zoomLevels().count() > 0) {
        if (m_view->zoomLevels()[m_zoomIndex] == m_view->zoom())
            doJumpStep();
        else
            m_view->setZoom(m_view->zoomLevels()[m_zoomIndex]);
    }
}

void CGMapViewTestWrapper::printTimeNeeded(double milliseconds)
{
    CHBTrace trace(&traceTimeNeeded);
    trace.info(s_timeNeeded, milliseconds);
}
