/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN13CG3DRectangle5uniteERKS_=0x08d0cfbc _ZN13CG3DRectangleC1ERK11CScreenRect=0x08d0b6cc _ZN13CG3DRectangleC1Ev=0x08d0b728 _ZNK13CG3DRectangle8containsERK9CG3DPoint=0x08d0c6e8 */
#include "CG3DRectangleSet.h"

extern const int maximumInt __asm__("d_098336f0");
extern const int minimumInt __asm__("d_098336f4");

CG3DRectangle::CG3DRectangle() : m_topLeft(maximumInt, maximumInt), m_bottomRight(minimumInt, minimumInt)
{
}

CG3DRectangle::CG3DRectangle(const CScreenRect &area)
    : m_topLeft(maximumInt, maximumInt), m_bottomRight(minimumInt, minimumInt)
{
    if (area.size().width() && area.size().height()) {
        m_topLeft = CGPixel(area.x(), area.y());
        m_bottomRight = CGPixel(area.right(), area.bottom());
    }
}

void CG3DRectangle::unite(const CG3DRectangle &other)
{
    if (other.left() < left())
        m_topLeft.m_x = other.left();
    if (other.right() > right())
        bottomRight().m_x = other.right();
    if (other.top() < top())
        m_topLeft.m_y = other.top();
    if (other.bottom() > bottom())
        bottomRight().m_y = other.bottom();
}

int CG3DRectangle::contains(const CG3DPoint &position) const
{
    int isInside = 0;
    if (left() <= position.x() && right() >= position.x() && top() <= position.y() && bottom() >= position.y())
        isInside = 1;
    return isInside;
}
