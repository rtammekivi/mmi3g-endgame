#ifndef CG3DJVSYMBOLICEXIT_H
#define CG3DJVSYMBOLICEXIT_H

#pragma interface

#include "CG3dJVSymbolicFork.h"

class CGManeuverSymbol;

class CG3dJVSymbolicExit : public CG3dJVSegmentBase {
public:
    CG3dJVSymbolicExit(int isSecond);
    virtual void release() __asm__("FUN_080c6a50");
    virtual void draw(const CGMapSymbolicJVStyleDB *style, const void *options) __asm__("FUN_080c6098");
    virtual int addTo(CG3dJVDrawList *drawList) const __asm__("FUN_080c6068");
    int calculate(const CGManeuverTile *tile, int street, int isReversed, const CGMapSymbolicJVStyleDB *style)
        __asm__("FUN_080c6880");

private:
    enum { LineAmount = 2, TriangleAmount = 3, LaneAmount = 20 };

    unsigned short m_amount;
    unsigned short m_shownAmount;
    unsigned short m_nextAmount;
    CG3dVertex m_points[LineAmount];
    CG3dPolyline m_line;
    CG3dVertex m_arrow[TriangleAmount];
    CG3dJVSymbolicDoubleExit m_exit;
    int m_isRamp;
    CGLineStipple m_lanes[LaneAmount];
    CG3dJVLaneState m_state;
};

class CG3dJVSymbolicTripleExit : public CG3dJVSegmentBase {
public:
    CG3dJVSymbolicTripleExit();
    virtual void release() __asm__("FUN_080cba38");
    virtual void draw(const CGMapSymbolicJVStyleDB *style, const void *options) __asm__("FUN_080ca6d4");
    virtual int addTo(CG3dJVDrawList *drawList) const __asm__("FUN_080ca578");
    int calculate(const CGManeuverTile *tile, const CGManeuverSymbol *symbol, int isReversed,
                  const CGMapSymbolicJVStyleDB *style, int isLeft) __asm__("FUN_080cb1f4");

private:
    enum { LineAmount = 2, ArrowAmount = 13, LaneAmount = 20 };

    unsigned short m_amount;
    CG3dVertex m_points[LineAmount];
    CG3dPolyline m_line;
    CG3dVertex m_arrow[ArrowAmount];
    CG3dVertex m_tip;
    CG3dJVSymbolicDoubleExit m_exit;
    CG3dJVSymbolicDoubleExit m_leftExit;
    CG3dJVSymbolicDoubleExit m_rightExit;
    CG3dJVLaneSelection m_selection;
    int m_isLeft;
    int m_isSecond;
    CGLineStipple m_lanes[LaneAmount];
    CG3dJVLaneState m_state;
};

#endif
