#ifndef CG3DJVSYMBOLICTURN_H
#define CG3DJVSYMBOLICTURN_H

#pragma interface

#include "CG3dJVSegmentBase.h"

class CG3dJVSymbolicTurn : public CG3dJVSegmentBase {
public:
    CG3dJVSymbolicTurn();
    virtual void release() __asm__("FUN_080c3d5c");
    virtual void draw(const CGMapSymbolicJVStyleDB *style, const void *options) __asm__("FUN_080c3544");
    int calculate(int isRight, const CGMapSymbolicJVStyleDB *style) __asm__("FUN_080c3c08");
    virtual int addTo(CG3dJVDrawList *drawList) const __asm__("FUN_080c34b8");

private:
    enum { ArrowAmount = 9, LineAmount = 2, LaneAmount = 20 };

    unsigned short m_amount;
    CG3dVertex m_points[LineAmount];
    CG3dPolyline m_line;
    CG3dVertex m_arrow[ArrowAmount];
    int m_isRight;
    CGLineStipple m_lanes[LaneAmount];
    CG3dJVLaneState m_state;
};

#endif
