/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

#include "CGGRLineRasterizer.h"

class CGGRRasterLine {
public:
    void draw(const CGGRFixedPoint &from, const CGGRFixedPoint &to) __asm__("FUN_0932cc44");

private:
    int m_0[5];
    CGGRLineRasterizer m_rasterizer;
};

void CGGRRasterLine::draw(const CGGRFixedPoint &from, const CGGRFixedPoint &to)
{
    CGGRFixedPoint start = from;
    CGGRFixedPoint end = to;
    start.round();
    end.round();
    if (m_rasterizer.width() > 1)
        m_rasterizer.drawWideLine(start, end);
    else
        m_rasterizer.drawThinLine(start, end);
}
