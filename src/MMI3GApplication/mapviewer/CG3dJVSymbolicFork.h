#ifndef CG3DJVSYMBOLICFORK_H
#define CG3DJVSYMBOLICFORK_H

#pragma interface

#include "CG3dJVSegmentBase.h"

struct CGManeuverTile;

class CG3dJVLaneSelection {
public:
    CG3dJVLaneSelection();
    int find(const CGManeuverTile *tile, int first) __asm__("FUN_080c46dc");

    int m_isSet;
    int m_street;
    int m_streetType;
    int m_next;
    int m_nextType;
    int m_side;
    int m_sideType;
};

class CG3dJVSymbolicDoubleExit {
public:
    CG3dJVSymbolicDoubleExit(int isSecond);
    virtual ~CG3dJVSymbolicDoubleExit();
    virtual void drawFill(const CGMapSymbolicJVStyleDB *style, const void *options) __asm__("FUN_080ca28c");
    virtual void draw(const CGMapSymbolicJVStyleDB *style, const void *options) __asm__("FUN_080ca2b8");
    int calculate(int isRamp, const CGMapSymbolicJVStyleDB *style, const CG3dJVLaneSelection *selection,
                  const CG3dVertex *start, const void *before, const void *after, const void *side, const void *lanes)
        __asm__("FUN_080c86cc");
    void drawTunnel(const CGMapSymbolicJVStyleDB *style, int isBehind, int isDouble) __asm__("FUN_080c8800");
    void setSideStreets(const void *symbol, unsigned char before, unsigned char after, unsigned char side)
        __asm__("FUN_080c6d5c");
    void getPoints(CG3dVertex *leftStart, CG3dVertex *rightStart, CG3dVertex *leftEnd, CG3dVertex *rightEnd,
                   CG3dVertex *leftSide, CG3dVertex *rightSide) const __asm__("FUN_080ca310");
    unsigned char sideStreetsBefore() const { return m_sideStreetsBefore; }
    int isCalculated() const { return m_isCalculated; }
    void getLeftStart(CG3dVertex *vertex) const
    {
        if (vertex)
            m_leftCurveLine.getVertex(0, vertex);
    }

private:
    void drawStreet(const CGMapSymbolicJVStyleDB *style, int isBorder, const void *options) __asm__("FUN_080c8f44");

    enum { CurveAmount = 36, EdgeAmount = 64, CornerAmount = 6, LineAmount = 2 };

    int calculateStreet(int isRamp, const CGMapSymbolicJVStyleDB *style, const CG3dVertex *start, const void *before,
                        const void *after, int isBorder, const void *side, const void *selection)
        __asm__("FUN_080c6db8");

    int m_isSecond;
    CG3dJVLaneSelection m_selection;
    CG3dVertex m_leftCurve[CurveAmount];
    CG3dVertex m_leftEdge[EdgeAmount];
    CG3dVertex m_rightCurve[CurveAmount];
    CG3dVertex m_rightEdge[EdgeAmount];
    CG3dVertex m_end[LineAmount];
    CG3dVertex m_corners[CornerAmount];
    CG3dPolyline m_leftCurveLine;
    CG3dPolyline m_leftEdgeLine;
    CG3dPolyline m_rightCurveLine;
    CG3dPolyline m_rightEdgeLine;
    CG3dPolyline m_endLine;
    CG3dPolyline m_leftSideLine;
    CG3dPolyline m_rightSideLine;
    CG3dVertex m_leftSidePoints[LineAmount];
    CG3dVertex m_rightSidePoints[LineAmount];
    CG3dPolyline m_frontLine;
    CG3dPolyline m_backLine;
    CG3dVertex m_front[LineAmount];
    CG3dVertex m_back[LineAmount];
    CG3dJVSymbolicDoubleExit *m_tunnel;
    float m_widthBefore;
    float m_widthAfter;
    float m_lengthBefore;
    float m_lengthAfter;
    unsigned char m_sideStreetsBefore;
    unsigned char m_sideStreetsAmount;
    unsigned char m_side;
    int m_ba0;
    int m_isCalculated;
    CG3dVertex m_leftStart;
    CG3dVertex m_leftEnd;
    CG3dVertex m_leftSide;
    CG3dVertex m_rightSide;
    CG3dVertex m_rightStart;
    CG3dVertex m_rightEnd;
};

class CG3dJVSymbolicFork : public CG3dJVSegmentBase {
public:
    CG3dJVSymbolicFork(int isSecond);
    virtual void release() __asm__("FUN_080ccf04");
    virtual void draw(const CGMapSymbolicJVStyleDB *style, const void *options) __asm__("FUN_080cc38c");
    virtual void drawBorder(const CGMapSymbolicJVStyleDB *style) __asm__("FUN_080cbd7c");
    int calculate(const CGManeuverTile *tile, int street, int isReversed, const CGMapSymbolicJVStyleDB *style,
                  int isLeft, int isSplit) __asm__("FUN_080cc62c");
    virtual int addTo(CG3dJVDrawList *drawList) const __asm__("FUN_080cbc88");

private:
    void drawTunnel(const CGMapSymbolicJVStyleDB *style, const void *options) __asm__("FUN_080cbe68");

    enum { ArrowAmount = 13, LineAmount = 2, LaneAmount = 20 };

    unsigned short m_amount;
    unsigned short m_leftAmount;
    unsigned short m_rightAmount;
    CG3dVertex m_points[LineAmount];
    CG3dPolyline m_line;
#ifdef CG3DJVSYMBOLICFORK_FLAT_ARROW
    float m_arrow[ArrowAmount][3];
#else
    CG3dVertex m_arrow[ArrowAmount];
#endif
    unsigned m_arrowAmount;
    CG3dJVSymbolicDoubleExit m_leftExit;
    CG3dJVSymbolicDoubleExit m_rightExit;
    CG3dJVLaneSelection m_selection;
    int m_isDouble;
    int m_isSecond;
    CGLineStipple m_lanes[LaneAmount];
    CG3dJVLaneState m_state;
};

#endif
