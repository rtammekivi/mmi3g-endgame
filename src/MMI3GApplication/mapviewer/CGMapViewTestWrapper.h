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

struct CGMapViewPosition {
    CGMapViewPosition(double x, double y) : m_x(x), m_y(y) {}
    CGMapViewPosition(const CGMapViewPosition &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGMapViewPosition &operator=(const CGMapViewPosition &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    double m_x;
    double m_y;
};

class CGMapViewCamera {
public:
    CGMapViewCamera();
    void setPosition(const CGMapViewPosition &position) __asm__("FUN_08d30bc0");
    void setRotation(short rotation) { m_rotation = rotation; }
    void setZoom(float zoom) { m_zoom = zoom; }
    const CGMapViewPosition &position() const { return m_position; }
    const short &rotation() const { return m_rotation; }
    const float &zoom() const { return m_zoom; }

private:
    CGMapViewPosition m_position;
    int m_10[2];
    short m_rotation;
    float m_zoom;
};

class CGMapViewport {
public:
    const CGMapViewCamera &camera() const { return m_camera; }

private:
    char m_0[0x70];
    CGMapViewCamera m_camera;
};

class CGMapViewArea {
public:
    const CGMapViewPosition &center() const { return m_center; }

private:
    int m_0[13];
    CGMapViewPosition m_center;
};

class CGMapView {
public:
    void setZoom(float zoom) __asm__("FUN_08d34380");
    void setHeading(const short &heading) __asm__("FUN_08d34420");
    void update() __asm__("FUN_08d3a118");
    int isLoaded() const { return m_9af0 & 1; }
    void redraw()
    {
        m_9af4 |= 0x400;
        update();
    }
    void setCamera(const CGMapViewCamera &camera, int isAnimated) __asm__("FUN_08d34bbc");
    const CGMapViewPosition &center() const { return m_area.center(); }
    const CGMapViewport &viewport() const { return m_viewport; }
    short rotation() const { return m_viewport.camera().rotation(); }
    const float &zoom() const { return m_viewport.camera().zoom(); }
    const CGMapZoomLevels &zoomLevels() const { return m_zoomLevels; }

private:
    char m_0[0x9984];
    CGMapViewArea m_area;
    char m_99c8[0x128];
    unsigned m_9af0;
    unsigned m_9af4;
    char m_9af8[0xb8];
    CGMapViewport m_viewport;
    char m_9c40[0xa8];
    CGMapZoomLevels m_zoomLevels;
};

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

private:
    void doRotationStep(int step, int isStart) __asm__("FUN_08d4f184");
    void doZoomStep(int isZoomTest) __asm__("FUN_08d4e61c");
    void doScrollStep(int isStart) __asm__("FUN_08d4dad0");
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
