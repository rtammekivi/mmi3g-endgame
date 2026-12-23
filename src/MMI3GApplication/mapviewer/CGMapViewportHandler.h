#ifndef CGMAPVIEWPORTHANDLER_H
#define CGMAPVIEWPORTHANDLER_H

#pragma interface

#include "CHBList.h"
#include "CGMapViewportCamera.h"

class CGMapViewportListener {
public:
    void viewportChanged(int changes, const CGMapViewportCamera &camera) __asm__("FUN_08d3b558");
};

class CGMapViewportController {
public:
    CGMapViewportController();
    virtual ~CGMapViewportController();
    virtual int update(CGMapViewportCamera &camera, const CGMapViewportCamera &target, int elapsed) = 0;
};

struct CGMapViewportControllerEntry {
    unsigned m_id;
    CGMapViewportController *m_controller;
};

struct CGMapViewportControllerList {
    const CGMapViewportControllerEntry &operator[](int index) const __asm__("FUN_08d33974");

    int m_count;
};

struct CGMapSizeInfoData {
    struct Point {
        int isNull() const { return m_x == 0 && m_y == 0; }

        int m_x;
        int m_y;
    };

    int isEmpty() const { return m_min.isNull() && m_max.isNull(); }

    Point m_min;
    Point m_max;
};

class CGMapSizeInfoObserver {
public:
    CGMapSizeInfoObserver();
    virtual ~CGMapSizeInfoObserver();
    virtual void notifyMapSizeInfoData(const CGMapSizeInfoData &size) = 0;
};

class CGMapViewportHandler : public CHBTimerListener, public CGMapSizeInfoObserver {
public:
    CGMapViewportHandler(CGMapViewportListener *listener, const CGMapViewportControllerList &controllers);
    ~CGMapViewportHandler();
    void processTimerEvent() __asm__("FUN_0935ca10");
    void notifyMapSizeInfoData(const CGMapSizeInfoData &size) __asm__("FUN_0935cad0");
    void setViewport(const CGMapViewportCamera &camera, int isNotified, int isForced) __asm__("FUN_0935c8a0");

private:
    enum { ControllerCount = 6 };
    enum { ChangedRotation = 2, ChangedScale = 4, ChangedCenter = 8 };

    void update(int isNotified, int isForced) __asm__("FUN_0935c650");
    CGMapViewportController *controller() const
    {
        int index = isValid(m_profile) ? m_profile : 0;
        return m_controllers[index];
    }
    int isValid(int profile) const { return profile < ControllerCount && m_controllers[profile]; }
    int isAnimating() const { return m_isAnimating != 0; }

    CGMapViewportController *m_controllers[ControllerCount];
    int m_profile;
    CGMapViewportListener *m_listener;
    CGMapViewportCamera m_camera;
    CGMapViewportCamera m_target;
    int m_116;
    int m_updateTime;
    int m_isAnimating;
    CHBTimer m_timer;
    int m_isLimited;
    double m_minX;
    double m_maxX;
    double m_minY;
    double m_maxY;
};

#endif
