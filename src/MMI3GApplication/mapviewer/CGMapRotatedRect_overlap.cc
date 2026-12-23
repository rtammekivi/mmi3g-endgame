/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#pragma interface "CGMapRotatedRect_overlap.cc"
#include "CGMapRect.h"

class CGMapRectShape {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3(); virtual void reserved4();
    virtual CGMapRectPoint corner(unsigned index) const;

protected:
    CGMapRectShape();
};

class CGMapUprightRect : public CGMapRectShape {
public:
    int left() const { return m_origin.x(); }
    int top() const { return m_origin.y(); }
    int right() const { return m_origin.x() + m_size.x(); }
    int bottom() const { return m_origin.y() + m_size.y(); }

private:
    CGMapRectPoint m_origin;
    CGMapRectPoint m_size;
};

class CGMapTiltedRect : public CGMapRectShape {
public:
    int overlaps(const CGMapUprightRect &rect) const __asm__("FUN_08d3c1e4");

    const CGMapRectPoint &point(int index) const { return m_corners[index]; }

private:
    CGMapRectPoint m_corners[4];
};

inline float side(const CGMapRectPoint &from, const CGMapRectPoint &to, const CGMapRectPoint &point)
{
    return (float(to.x()) - float(from.x())) * (float(point.y()) - float(from.y())) - (float(point.x()) - float(from.x())) * (float(to.y()) - float(from.y()));
}

inline int isLeft(const CGMapRectPoint &from, const CGMapRectPoint &to, const CGMapRectPoint &point)
{
    if (side(from, to, point) > 0)
        return 1;
    return 0;
}

int CGMapTiltedRect::overlaps(const CGMapUprightRect &rect) const
{
    int isOverlapping = 0;
    if (!(isLeft(m_corners[3], m_corners[0], rect.corner(2)))) {
        if (!(isLeft(m_corners[0], m_corners[1], rect.corner(3)))) {
            if (!(isLeft(m_corners[1], m_corners[2], rect.corner(0)))) {
                if (!(isLeft(m_corners[2], m_corners[3], rect.corner(1)))) {
                    if (m_corners[2].x() >= rect.left() && m_corners[3].y() <= rect.bottom() && m_corners[0].x() <= rect.right() && m_corners[1].y() >= rect.top())
                        isOverlapping = 1;
                }
            }
        }
    }
    return isOverlapping;
}
