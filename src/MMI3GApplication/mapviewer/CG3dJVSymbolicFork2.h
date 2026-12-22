#ifndef CG3DJVSYMBOLICFORK2_H
#define CG3DJVSYMBOLICFORK2_H

#pragma interface

#include "CG3dJVSegmentBase.h"

struct CGManeuverTile;

class CG3dJVSymbolicFork2 : public CG3dJVSegmentBase {
public:
    CG3dJVSymbolicFork2();
    virtual void release() __asm__("FUN_080cd544");
    virtual void draw(const CGMapSymbolicJVStyleDB *style, const void *options) __asm__("FUN_080cd6bc");
    int calculate(const CGManeuverTile *tile, int street, int isReversed, const CGMapSymbolicJVStyleDB *style)
        __asm__("FUN_080cd158");
    virtual int addTo(CG3dJVDrawList *drawList) const __asm__("FUN_080cd0b8");

private:
    enum { TriangleAmount = 3, LineAmount = 2, LaneAmount = 20 };

    unsigned short m_amount;
    unsigned short m_leftAmount;
    unsigned short m_rightAmount;
    CG3dVertex m_points[LineAmount];
    CG3dPolyline m_line;
    CG3dVertex m_left[TriangleAmount];
    CG3dVertex m_right[TriangleAmount];
    int m_isMirrored;
    CGLineStipple m_lanes[LaneAmount];
    CG3dJVLaneState m_state;
};

#endif
