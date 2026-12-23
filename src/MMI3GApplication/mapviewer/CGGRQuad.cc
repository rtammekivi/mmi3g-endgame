/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13TGeometryRectC1Ev=0x08d0b728  _ZN8CGGRQuadC1EPK9SGGRPointRK13CGGRTransform=0x092d17dc */
#include "CGGRQuad.h"

TGeometryPoint operator-(const TGeometryPoint &point) __asm__("FUN_092b4b9c");

int CGGRQuad::isVisible(const TGeometryRect &rect, unsigned char &edges) const
{
    if (!edges)
        return 1;
    for (unsigned i = 0; i < CornerCount; i++) {
        if ((edges >> i) & 1) {
            int corner = m_nearest[i];
            if (isOutside(rect.corner(corner), i))
                return 0;
            if (!isOutside(rect.corner(corner ^ 3), i))
                edges &= ~(1 << i);
        }
    }
    return m_bounds.isOverlapping(rect);
}

static inline int isNegative(int value)
{
    return (unsigned)value >> 31 & 1;
}

void CGGRQuad::update()
{
    for (int i = 0; i < CornerCount; i++) {
        m_edges[i] = m_corners[(i + 1) & 3] - m_corners[i];
        m_bounds.include(m_corners[i]);
    }
    if (m_edges[0].m_x * m_edges[1].m_y <= m_edges[0].m_y * m_edges[1].m_x) {
        for (int i = 0; i < CornerCount; i++)
            m_edges[i] = -m_edges[i];
    }
    for (int i = 0; i < CornerCount; i++) {
        unsigned right = (unsigned)-m_edges[i].m_x >> 31;
        unsigned bottom = (unsigned)m_edges[i].m_y >> 30;
        m_nearest[i] = (right & 1) | (bottom & 2);
    }
}

CGGRQuad::CGGRQuad(const SGGRPoint *corners, const CGGRTransform &transform)
{
    if (corners) {
        for (int i = 0; i < CornerCount; i++) {
            SGGRPoint corner = transform * corners[i];
            m_corners[i] = TGeometryPoint((int)corner.m_x, (int)corner.m_y);
        }
    }
    update();
}
