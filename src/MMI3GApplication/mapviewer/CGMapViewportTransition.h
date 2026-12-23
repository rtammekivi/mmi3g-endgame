#ifndef CGMAPVIEWPORTTRANSITION_H
#define CGMAPVIEWPORTTRANSITION_H

#pragma interface

#include "CGMapViewportCamera.h"

class CGMapTransitionProfile {
public:
    virtual ~CGMapTransitionProfile();
    virtual float next(int isRemaining) = 0;

    void set(float current, float target, float speed, float offset)
    {
        m_current = current;
        m_target = target;
        m_speed = speed;
        m_offset = offset;
    }
    int isFinished() const { return m_current == m_target; }

private:
    float m_current;
    float m_target;
    float m_speed;
    float m_offset;
};

class CGMapTransitionView {
public:
    void setCamera(const CGMapViewportCamera &camera, int isDragged) __asm__("FUN_08d34bbc");
    void update() __asm__("FUN_08d3a118");
    void startJob()
    {
        if (m_isJobPending == 1)
            return;
        m_isJobPending = 1;
        m_changes |= 512;
    }
    void stopJob()
    {
        if (!m_isJobPending)
            return;
        m_isJobPending = 0;
        m_changes |= 1024;
        update();
    }

private:
    char m_0[0x9950];
    int m_isJobPending;
    char m_9954[0x9af4 - 0x9954];
    unsigned m_changes;
};

class CGMapViewportTransition : public CHBTimerListener {
public:
    void processTimerEvent() __asm__("FUN_0935d430");
    void start(const CGMapViewportCamera &from, const CGMapViewportCamera &to, int interval) __asm__("FUN_0935d27c");
    void stop() __asm__("FUN_0935d21c");

private:
    CGMapTransitionView *m_view;
    CGMapTransitionProfile *m_x;
    CGMapTransitionProfile *m_y;
    CGMapTransitionProfile *m_rotation;
    CGMapTransitionProfile *m_scale;
    CHBTimer m_timer;
    CGMapViewportCamera m_camera;
};

#endif
