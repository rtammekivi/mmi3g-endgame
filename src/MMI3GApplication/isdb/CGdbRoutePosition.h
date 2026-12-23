#ifndef CGDBROUTEPOSITION_H
#define CGDBROUTEPOSITION_H

#pragma interface

#include "CGdbConvRoute.h"
#include "CGdbRoutePartDescription.h"

class CGdbRouteMatcher;

class CGdbRoutePosition {
public:
    CGdbRoutePosition();

    void set(int rawPos, int rawRouteId, int x, int y) __asm__("FUN_08cc2880");
    bool isOnRoute(const CGdbConvRoutePointer &route) const __asm__("FUN_08cc2894");
    bool findOnRoute(const CGdbConvRoutePointer &route) __asm__("FUN_08cc28c8");
    int checkRoutePart(CGdbRoutePartDescription &part, CGdbRouteMatcher &matcher, const CGdbConvRoutePointer &route, int position,
                       int rawPos, int nextPosition, const CGdbLineRef *references, int referenceAmount,
                       int currentReference, int direction) __asm__("FUN_08cc2aa8");
    void set(int rawPos, int rawRouteId, const TGdbRoutePosition &position)
    {
        set(rawPos, rawRouteId, position.m_matched.m_x, position.m_matched.m_y);
        m_tolerance = 0;
    }
    void setTolerance(int tolerance) { m_tolerance = tolerance; }

    int m_rawPos;
    int m_rawRouteId;
    int m_x;
    int m_y;
    int m_tolerance;
    int m_matchedX;
    int m_matchedY;
    int m_firstReference;
    int m_lastReference;
    int m_36;
    int m_isRawRoute;
    int m_referenceIndex;
    int m_nodeIndex;
};

#endif
