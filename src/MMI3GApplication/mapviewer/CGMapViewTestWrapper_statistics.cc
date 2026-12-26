/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN9CHBStringD1Ev=0x08077774 __fpscr_values=0x09a61230 _ZN15CGMapViewCameraC1Ev=0x08d30aa4 __udivdi3=0x0804c428 __sdivsi3_i4=0x08048e3c __udivdi3_i4=0x0804c428 __sdivsi3=0x08048e3c */
#include "CGMapStatistics.h"
#include "CGMapViewTestWrapperView.h"
#include "CGMapViewTestWrapper.h"
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbSleep(int milliseconds) __asm__("FUN_08080784");
int ClockId(int process, int thread) __asm__("FUN_0804ca2c");
int ClockTime(int clock, const unsigned long long *newTime, unsigned long long *oldTime) __asm__("FUN_0804aa74");

extern const CHBTraceInfo traceOnTimer __asm__("d_09d0f284");
extern const CHBTraceInfo traceRouteTimer __asm__("d_09d0f278");
extern const CHBTraceInfo traceTestZoom __asm__("d_09d0f26c");
extern const CHBTraceInfo traceTestRouteGuide __asm__("d_09d0f260");
extern const CHBTraceInfo traceTestMultiRotation __asm__("d_09d0f254");
extern const CHBTraceInfo traceRotationStep __asm__("d_09d0f248");
extern const CHBTraceInfo traceZoomStep __asm__("d_09d0f23c");
extern const CHBTraceInfo traceScrollStep __asm__("d_09d0f230");
extern const CHBTraceInfo traceMultiRotationStep __asm__("d_09d0f224");
extern const CHBTraceInfo traceJumpStep __asm__("d_09d0f218");
extern const char s_file[] __asm__("s_0983893c");
extern const char s_framesPerSecond[] __asm__("s_098388fc");
extern const char s_routeTimerExpired[] __asm__("s_09838914");
extern const char s_testRouteGuide[] __asm__("s_09838958");
extern const char s_averageFramesPerSecond[] __asm__("s_09838968");
extern const char s_averageReport[] __asm__("s_09838988");
extern const char s_empty[] __asm__("s_0983899c");
extern const char s_scrollTestTimer[] __asm__("s_098389a0");
extern const char s_scrollTest[] __asm__("s_098389b0");
extern const char s_testScroll[] __asm__("s_098389bc");
extern const char s_scrollResult[] __asm__("s_098389c8");
extern const char s_zoomTestTimer[] __asm__("s_09838a8c");
extern const char s_zoomTime[] __asm__("s_09838a9c");
extern const char s_zoomTest[] __asm__("s_09838abc");
extern const char s_zoomResult[] __asm__("s_09838ac8");
extern const char s_multiRotationTestTimer[] __asm__("s_09838b84");
extern const char s_multiRotationTest[] __asm__("s_09838b98");
extern const char s_multiRotationResult[] __asm__("s_09838bc0");
extern const char s_rotationTestTimer[] __asm__("s_09838c64");
extern const char s_rotationTest[] __asm__("s_09838c74");
extern const char s_testRotation[] __asm__("s_09838c84");
extern const char s_rotationResult[] __asm__("s_09838c94");
extern const char s_jumpTestTimer[] __asm__("s_09838a0c");
extern const char s_testJump[] __asm__("s_09838a1c");
extern const char s_jumpBackBegin[] __asm__("s_09838a28");
extern const char s_jumpBackEnd[] __asm__("s_09838a38");
extern const char s_currentZoomLevel[] __asm__("s_09838a44");
extern const char s_routeTestStarted[] __asm__("s_09838a5c");
extern const char s_testZoom[] __asm__("s_09838b10");
extern const char s_noZoomLevels[] __asm__("s_09838b1c");
extern const char s_noZoomLevelsReport[] __asm__("s_09838b50");
extern const char s_testMultiRotation[] __asm__("s_09838bac");
extern const char s_noRotationZoomLevels[] __asm__("s_09838c18");

double absolute(double value) __asm__("FUN_08048d78");

enum { FULL_CIRCLE = 360, ROTATION_DELAY = 30 };

static inline unsigned long long clockNow()
{
    unsigned long long now = 0;
    if (ClockTime(ClockId(1, 1), 0, &now) == -1)
        hbAssertFailed(242, s_file);
    return now;
}

inline void CGMapStatistics::start()
{
    m_stopwatch.start();
    m_startTime = clockNow();
}

inline void CGMapStatistics::stop()
{
    m_stopTime = clockNow();
    m_cpuLoad.measureTotal(&m_cpuPercent, 1);
    m_elapsed = m_stopwatch.stop();
}

void CGMapViewTestWrapper::onTimer(const CHBTimerEvent &event)
{
    const CHBTimer &timer = event.timer();
    if (*m_routeTimer == timer) {
        CHBTrace trace(&traceOnTimer);
        if (m_view->isLoaded()) {
            trace.info(s_framesPerSecond, (float)m_frames / 5.0f);
            if (m_isRouteTest)
                m_totalFrames += m_frames;
        }
        m_frames = 0;
    }
    if (m_scrollTimer && *m_scrollTimer == timer) {
        CHBTrace trace(&traceRouteTimer);
        trace.info(s_routeTimerExpired, m_routeDuration);
        mapStatistics.stop();
        mapStatistics.print(0, 1, 1, s_testRouteGuide);
        trace.info(s_averageFramesPerSecond, (float)m_totalFrames / ((float)m_routeDuration / 1000.0f));
        CHBString text;
        mapTestReport.begin(s_testRouteGuide);
        text.format(s_averageReport, (float)m_totalFrames / ((float)m_routeDuration / 1000.0f));
        mapTestReport.add(text.c_str());
        mapTestReport.end(1);
        mapStatistics.start();
        m_isRouteTest = 0;
    }
}

void CGMapViewTestWrapper::testRouteGuide()
{
    CHBTrace trace(&traceTestRouteGuide);
    signed char level = -1;
    do {
        level++;
    } while (m_maximumZoom > m_view->zoomLevels()[level]);
    trace.info(s_routeTestStarted, m_routeDuration, m_view->zoomLevels()[level]);
    if (m_view->zoomLevels().count() >= level) {
        m_view->setZoom(m_view->zoomLevels()[level]);
        mapStatistics.setZoomLevel(level);
        hbSleep(5000);
        m_totalFrames = 0;
        m_isRouteTest = 1;
        if (!m_scrollTimer) {
            m_scrollTimer = new CHBTimer(this);
            if (m_scrollTimer)
                m_scrollTimer->start(m_routeDuration, -1);
        }
        mapStatistics.start();
        mapStatistics.clear();
    }
}

void CGMapViewTestWrapper::testZoom()
{
    CHBTrace trace(&traceTestZoom);
    m_isZoomTest = 1;
    m_zoomIndex = 0;
    m_totalTime = 0;
    mapStatistics.start();
    mapStatistics.stop();
    if (m_view->zoomLevels().count() > 0) {
        if (m_view->zoomLevels()[m_zoomIndex] == m_view->zoom())
            doZoomStep(1);
        else
            m_view->setZoom(m_view->zoomLevels()[m_zoomIndex]);
    } else {
        m_isZoomTest = 0;
        trace.info(s_noZoomLevels);
        mapTestReport.begin(s_testZoom);
        mapTestReport.add(s_noZoomLevelsReport);
        mapTestReport.end(1);
    }
}

void CGMapViewTestWrapper::testMultiRotation(int step)
{
    CHBTrace trace(&traceTestMultiRotation);
    m_zoomIndex = 0;
    m_angleStep = step;
    m_isMultiRotationTest = 1;
    const short &angle = m_view->viewport().camera().rotation();
    m_startAngle = angle;
    m_angle = m_startAngle;
    m_heading = m_startAngle;
    m_delay = ROTATION_DELAY;
    mapStatistics.start();
    mapStatistics.stop();
    if (m_view->zoomLevels().count() > 0) {
        if (m_view->zoomLevels()[m_zoomIndex] == m_view->zoom())
            doMultiRotationStep();
        else
            m_view->setZoom(m_view->zoomLevels()[m_zoomIndex]);
    } else {
        m_isMultiRotationTest = 0;
        trace.info(s_noRotationZoomLevels);
        mapTestReport.begin(s_testMultiRotation);
        mapTestReport.add(s_noRotationZoomLevels);
        mapTestReport.end(1);
    }
}

void CGMapViewTestWrapper::doScrollStep(int isStart)
{
    CHBTrace trace(&traceScrollStep);
    const CGMapViewPosition destination(697214.20345396, 5282879.4143168);
    if (isStart) {
        m_isScrollTest = 1;
        m_scrollFrames = 0;
        mapStatistics.start();
        mapStatistics.stop();
        mapStatistics.print(1, 0, 1, s_empty);
        mapStatistics.start();
        mapTestTimers.start(s_scrollTestTimer, s_file, s_scrollTest, 514, 1);
    } else {
        const CGMapViewPosition position(m_view->viewport().camera().position());
        if (absolute(position.m_x - destination.m_x) < 10.0 || absolute(position.m_y - destination.m_y) < 10.0) {
            const double seconds = mapTestTimers.stopMilliseconds(s_scrollTestTimer) / 1000.0;
            mapStatistics.stop();
            mapStatistics.print(0, 1, 1, s_testScroll);
            trace.info(s_scrollResult, seconds, m_scrollFrames, m_scrollFrames / seconds);
            mapTestReport.begin(s_testScroll);
            mapTestReport.end(1);
            m_isScrollTest = 0;
            m_scrollFrames = 0;
        } else {
            m_scrollFrames++;
        }
    }
}

void CGMapViewTestWrapper::doRotationStep(int step, int isStart)
{
    CHBTrace trace(&traceRotationStep);
    if (isStart) {
        m_angleStep = step;
        const short angle = m_view->rotation();
        m_angle = angle - step;
        m_startAngle = angle;
        m_heading = angle;
        m_isRotationTest = 1;
        mapStatistics.setZoomLevel(0);
        mapStatistics.start();
        mapStatistics.stop();
        mapStatistics.print(1, 0, 1, s_empty);
        mapStatistics.start();
        mapTestTimers.start(s_rotationTestTimer, s_file, s_rotationTest, 152, 1);
        m_view->setHeading(m_angle);
    } else if (m_angle > m_startAngle - FULL_CIRCLE) {
        m_angle -= m_angleStep;
        if (!m_isJumping) {
            m_view->setHeading(m_angle);
        } else {
            if (m_isJumpingBack == 1) {
                m_heading += m_angleStep;
                m_isJumpingBack = 0;
            } else {
                m_heading -= m_angleStep;
                m_isJumpingBack = 1;
            }
            m_view->setHeading(m_heading);
        }
    } else {
        m_isJumping = 0;
        m_isJumpingBack = 1;
        const double seconds = mapTestTimers.stopMilliseconds(s_rotationTestTimer) / 1000.0;
        mapStatistics.stop();
        mapStatistics.setZoomLevel(0);
        mapStatistics.print(0, 1, 1, s_testRotation);
        trace.info(s_rotationResult, (m_angle - m_startAngle) / -m_angleStep, seconds,
                   (m_angle - m_startAngle) / (-m_angleStep * seconds));
        mapTestReport.begin(s_testRotation);
        mapTestReport.addFrames(mapStatistics.zoom(), (m_angle - m_startAngle) / -m_angleStep, seconds,
                                (m_angle - m_startAngle) / (-m_angleStep * seconds));
        mapTestReport.end(1);
        m_isRotationTest = 0;
    }
}

void CGMapViewTestWrapper::doMultiRotationStep()
{
    CHBTrace trace(&traceMultiRotationStep);
    if (m_delay > 0) {
        m_delay--;
        if (!m_delay) {
            mapStatistics.setZoomLevel(m_zoomIndex);
            mapStatistics.start();
            mapTestTimers.start(s_multiRotationTestTimer, s_file, s_multiRotationTest, 274, 1);
        } else {
            hbSleep(100);
            m_view->redraw();
        }
    }
    if (!m_delay) {
        if (m_angle > m_startAngle - FULL_CIRCLE) {
            m_angle -= m_angleStep;
            if (!m_isJumping) {
                m_view->setHeading(m_angle);
            } else {
                if (m_isJumpingBack == 1) {
                    m_heading += m_angleStep;
                    m_isJumpingBack = 0;
                } else {
                    m_heading -= m_angleStep;
                    m_isJumpingBack = 1;
                }
                m_view->setHeading(m_heading);
            }
        } else {
            const double seconds = mapTestTimers.stopMilliseconds(s_multiRotationTestTimer) / 1000.0;
            mapStatistics.stop();
            mapStatistics.print(0, 1, 1, s_testMultiRotation);
            mapTestReport.begin(s_testMultiRotation);
            if (seconds != 0.0 && m_angleStep) {
                trace.info(s_multiRotationResult, m_view->zoomLevels()[m_zoomIndex], (m_angle - m_startAngle) / -m_angleStep,
                           seconds, (m_angle - m_startAngle) / (-m_angleStep * seconds));
                mapTestReport.addFrames(m_view->zoomLevels()[m_zoomIndex], (m_angle - m_startAngle) / -m_angleStep, seconds,
                                        (m_angle - m_startAngle) / (-m_angleStep * seconds));
            }
            m_zoomIndex++;
            if (m_view->zoomLevels().count() > m_zoomIndex) {
                mapTestReport.end(0);
                m_view->setZoom(m_view->zoomLevels()[m_zoomIndex]);
                m_angle = m_startAngle;
                m_delay = ROTATION_DELAY;
            } else {
                m_isJumping = 0;
                m_isJumpingBack = 1;
                m_isMultiRotationTest = 0;
                mapTestReport.end(1);
            }
        }
    }
}

void CGMapViewTestWrapper::doZoomStep(int isZoomTest)
{
    CHBTrace trace(&traceZoomStep);
    if (m_isZoomRunning == 1) {
        const double milliseconds = mapTestTimers.stopMilliseconds(s_zoomTestTimer);
        m_totalTime += milliseconds;
        mapStatistics.stop();
        mapStatistics.setZoomLevel(m_zoomIndex);
        trace.info(s_zoomTime, m_zoom, milliseconds);
        mapStatistics.print(0, 1, 1, s_zoomTest);
        mapTestReport.begin(s_zoomTest);
        mapTestReport.addZoom(m_zoom, milliseconds);
    }
    if (isZoomTest == 1 || m_zoomIndex) {
        mapStatistics.setZoomLevel(m_zoomIndex);
        mapStatistics.print(1, 0, 1, s_empty);
        mapStatistics.start();
        mapTestTimers.start(s_zoomTestTimer, s_file, s_zoomTest, 428, 1);
    }
    if (isZoomTest) {
        m_isZoomingIn = 1;
        m_isZoomTest = 0;
        m_isZoomRunning = 1;
        if (m_view->zoomLevels().count() >= ++m_zoomIndex + 1) {
            m_zoom = m_view->zoomLevels()[m_zoomIndex];
            m_view->setZoom(m_zoom);
        }
    } else if (m_isZoomingIn) {
        if (m_view->zoomLevels().count() >= ++m_zoomIndex + 1) {
            m_zoom = m_view->zoomLevels()[m_zoomIndex];
            m_view->setZoom(m_zoom);
        } else {
            m_isZoomingIn = 0;
            m_zoomIndex -= 2;
            m_zoom = m_view->zoomLevels()[m_zoomIndex];
            m_view->setZoom(m_zoom);
        }
    } else {
        m_zoomIndex--;
        if (m_zoomIndex >= 0) {
            m_zoom = m_view->zoomLevels()[m_zoomIndex];
            m_view->setZoom(m_zoom);
        } else {
            m_isZoomRunning = 0;
        }
    }
    if (!m_isZoomRunning) {
        trace.info(s_zoomResult, m_view->zoomLevels().count() * 2 - 2, m_totalTime / 1000.0,
                   (m_view->zoomLevels().count() * 2 - 2) / (m_totalTime / 1000.0));
        mapTestReport.begin(s_testZoom);
        mapTestReport.addZoomSummary(m_view->zoomLevels().count() * 2 - 2, m_totalTime / 1000.0,
                                     (m_view->zoomLevels().count() * 2 - 2) / (m_totalTime / 1000.0));
        m_totalTime = 0;
        mapTestReport.end(1);
    }
}

void CGMapViewTestWrapper::doJumpStep()
{
    CHBTrace trace(&traceJumpStep);
    CGMapViewPosition position(m_view->center());
    CGMapViewCamera camera;
    if (!m_isBackAtStart) {
        if (m_isJumpTimed == 1) {
            printTimeNeeded(mapTestTimers.stopMilliseconds(s_jumpTestTimer));
            mapStatistics.stop();
            mapStatistics.setZoomLevel(0);
            mapStatistics.print(0, 1, 1, s_testJump);
            m_isJumpTimed = 0;
        }
        m_zoomIndex++;
        if (m_view->zoomLevels().count() > m_zoomIndex)
            m_zoom = m_view->zoomLevels()[m_zoomIndex];
        else
            m_isJumpTest = 0;
        trace.info(s_jumpBackBegin);
        m_isBackAtStart = 1;
        position = CGMapViewPosition(1707645.0, 4217822.0);
        camera.setPosition(position);
        camera.setRotation(0);
        camera.setZoom(1822.0f);
        m_view->setCamera(camera, 0);
    } else {
        trace.info(s_jumpBackEnd);
        trace.info(s_currentZoomLevel, m_zoom);
        switch (m_jumps) {
        case 2:
            position = CGMapViewPosition(168463.23, 5428613.2);
            camera.setPosition(position);
            camera.setRotation(0);
            camera.setZoom(m_zoom);
            break;
        case 3:
            position = CGMapViewPosition(833447.996, 5348304.01);
            camera.setPosition(position);
            camera.setRotation(0);
            camera.setZoom(m_zoom);
            break;
        case 4:
            position = CGMapViewPosition(686233.0, 5205575.0);
            camera.setPosition(position);
            camera.setRotation(0);
            camera.setZoom(m_zoom);
            break;
        }
        mapStatistics.setZoomLevel(0);
        m_isJumpTimed = 1;
        mapStatistics.start();
        mapStatistics.stop();
        mapStatistics.print(1, 0, 1, s_empty);
        mapStatistics.start();
        mapTestTimers.start(s_jumpTestTimer, s_file, s_testJump, 765, 1);
        m_view->setCamera(camera, 0);
        m_isBackAtStart = 0;
    }
}
