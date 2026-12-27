#ifndef CGMAPVIEWTESTWRAPPERVIEW_H
#define CGMAPVIEWTESTWRAPPERVIEW_H

#pragma interface

#include "CGMapStatistics.h"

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

#endif
