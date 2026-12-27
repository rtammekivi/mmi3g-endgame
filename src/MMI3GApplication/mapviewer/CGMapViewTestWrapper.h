#ifndef CGMAPVIEWTESTWRAPPER_H
#define CGMAPVIEWTESTWRAPPER_H

#pragma interface

#include "CGMapStatistics.h"

class CHBTimerEvent;

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(const CHBTimerEvent &event) = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    void start(int interval, int count) __asm__("FUN_08094afc");
    int operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");

private:
    int m_0[4];
};

class CHBTimerEvent {
public:
    const CHBTimer &timer() const { return *m_timer; }

private:
    int m_0[5];
    const CHBTimer *m_timer;
};

class CGMapView;

struct CGMapViewJumpStatistics {
    int m_0[7];
    int m_count;
};

class CGMapViewTestWrapper : public CHBTimerListener {
public:
    CGMapViewTestWrapper(CGMapView *view);
    virtual ~CGMapViewTestWrapper();
    virtual void onTimer(const CHBTimerEvent &event) __asm__("FUN_08d4d800");
    int doNextStep() __asm__("FUN_08d4f5a4");
    void testRouteGuide() __asm__("FUN_08d4e494");
    void testZoom() __asm__("FUN_08d4ea0c");
    void testMultiRotation(int steps) __asm__("FUN_08d4efb0");
    void testJump(int jumps) __asm__("FUN_08d4e3cc");
    void printTimeNeeded(double milliseconds) __asm__("FUN_08d4de54");
    void doRotationStep(int step, int isStart) __asm__("FUN_08d4f184");
    void doScrollStep(int isStart) __asm__("FUN_08d4dad0");
    void setRouteDuration(unsigned duration) { m_routeDuration = duration; }
    void setMaximumZoom(unsigned zoom) { m_maximumZoom = zoom; }
    void startJumping()
    {
        m_isJumpingBack = 1;
        m_isJumping = 1;
    }

private:
    void doZoomStep(int isZoomTest) __asm__("FUN_08d4e61c");
    void doMultiRotationStep() __asm__("FUN_08d4ebd4");
    void doJumpStep() __asm__("FUN_08d4dea0");

    CGMapView *m_view;
    int m_angleStep;
    short m_angle;
    short m_startAngle;
    int m_zoomIndex;
    int m_isRotationTest;
    int m_isZoomingIn;
    int m_isZoomTest;
    int m_isScrollTest;
    int m_isZoomRunning;
    int m_34;
    unsigned m_scrollFrames;
    int m_isMultiRotationTest;
    int m_isJumpTest;
    unsigned m_frames;
    unsigned m_totalFrames;
    int m_isRouteTest;
    CHBTimer *m_routeTimer;
    CHBTimer *m_scrollTimer;
    unsigned m_routeDuration;
    unsigned m_maximumZoom;
    int m_delay;
    int m_isJumping;
    int m_isJumpingBack;
    int m_heading;
    double m_zoom;
    int m_isBackAtStart;
    int m_jumps;
    int m_isJumpTimed;
    double m_totalTime;
};

#endif
