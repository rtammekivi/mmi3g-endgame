#ifndef CGMAPVIEWPORTTRANSITION_H
#define CGMAPVIEWPORTTRANSITION_H

#pragma interface

#include "CGMapTransitionProfile.h"
#include "CGMapViewportCamera.h"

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
