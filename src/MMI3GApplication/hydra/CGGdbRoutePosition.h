#ifndef CGGDBROUTEPOSITION_H
#define CGGDBROUTEPOSITION_H

#pragma interface

#include "CGGdbRouteController.h"
#include "CHBTimer.h"

class CGGdbRoutePosition {
public:
    virtual ~CGGdbRoutePosition();
    void setUpdateFrequency(unsigned interval) __asm__("FUN_08c9c030");
    void onClose() __asm__("FUN_08c9bfd8");
    void setSpeed(int speed) __asm__("FUN_08c9c000");

    CGGdbRouteController *m_controller;
    SGRouteKey m_routeKey;
    int m_28[3];
    int m_isActive;
    int m_speed;
    int m_interval;
    int m_distance;
    int m_56[5];
    CHBTimer m_timer;
};

#endif
