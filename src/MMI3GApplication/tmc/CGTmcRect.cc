/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN10CGTmcCoordC1Eii=0x08d62482 _ZN9CGTmcRectC1Ev=0x08d61790 _ZN9CGTmcRectC1ERK10CGTmcCoordS2_=0x08d617b8 _ZN9CGTmcRectC1ERK10CGTmcCoordi=0x08d617d4 _Z10hbListCopyI9CGTmcRectEvPT_PKS1_i=0x08d60190 _ZN7CHBListI9CGTmcRectE6insertEiiPKS0_=0x08d61bc0 _ZN7CHBListI9CGTmcRectE6appendERKS0_=0x08d61d00 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGTmcRect.h"

extern const char s_coord[] __asm__("s_0983c600");
extern const char s_rect[] __asm__("s_0983c5e0");

CHBString CGTmcCoord::toString() const
{
    CHBString text;
    text.format(s_coord, m_x, m_y);
    return text;
}

CGTmcRect::CGTmcRect(const CGTmcCoord &bottomLeft, const CGTmcCoord &topRight)
    : m_bottomLeft(bottomLeft), m_topRight(topRight)
{
}

CGTmcRect::CGTmcRect(const CGTmcCoord &center, int radius)
    : m_bottomLeft(center.x() - radius, center.y() - radius), m_topRight(center.x() + radius, center.y() + radius)
{
}

int CGTmcRect::hasArea() const
{
    return m_bottomLeft.x() != m_topRight.x() && m_bottomLeft.y() != m_topRight.y();
}

int CGTmcRect::contains(const CGTmcCoord &coord) const
{
    return coord.x() > m_bottomLeft.x() && coord.y() > m_bottomLeft.y() && coord.x() < m_topRight.x()
        && coord.y() < m_topRight.y();
}

unsigned CGTmcRect::overlap(const CGTmcRect &other) const
{
    if (other.m_bottomLeft == m_bottomLeft && other.m_topRight == m_topRight)
        return eIdentical;
    if (contains(other.m_bottomLeft) && contains(other.m_topRight))
        return eInside;
    if (other.contains(m_bottomLeft) && other.contains(m_topRight))
        return eAround;
    if (other.m_bottomLeft.y() > m_topRight.y() || other.m_topRight.y() < m_bottomLeft.y())
        return eDisjoint;
    if (other.m_topRight.x() < m_bottomLeft.x() || other.m_bottomLeft.x() > m_topRight.x())
        return eDisjoint;
    if (other.m_bottomLeft.x() <= m_bottomLeft.x() && other.m_bottomLeft.y() >= m_bottomLeft.y())
        return eTopLeft;
    if (other.m_bottomLeft.x() >= m_bottomLeft.x() && other.m_bottomLeft.y() >= m_bottomLeft.y())
        return eTopRight;
    if (other.m_bottomLeft.x() >= m_bottomLeft.x() && other.m_bottomLeft.y() <= m_bottomLeft.y())
        return eBottomRight;
    if (other.m_bottomLeft.x() <= m_bottomLeft.x() && other.m_bottomLeft.y() <= m_bottomLeft.y())
        return eBottomLeft;
    return eIdentical;
}

int CGTmcRect::isEmpty() const
{
    return m_topRight.isEmpty() && m_bottomLeft.isEmpty();
}

CHBString CGTmcRect::toString() const
{
    CHBString text;
    text.format(s_rect, m_bottomLeft.toString().c_str(), m_topRight.toString().c_str());
    return text;
}

template void CHBList<CGTmcRect>::insert(int index, int n, const CGTmcRect *values);

void CGTmcRect::addedParts(CHBList<CGTmcRect> &parts, const CGTmcRect &other) const
{
    switch (overlap(other)) {
    case eIdentical:
        return;
    case eDisjoint:
        parts.append(other);
        break;
    case eTopLeft:
        parts.append(CGTmcRect(other.bottomLeft(), CGTmcCoord(m_bottomLeft.x() - 1, other.topRight().y())));
        parts.append(CGTmcRect(CGTmcCoord(m_bottomLeft.x(), m_topRight.y() + 1), other.topRight()));
        break;
    case eTopRight:
        parts.append(CGTmcRect(CGTmcCoord(m_topRight.x() + 1, other.bottomLeft().y()), other.topRight()));
        parts.append(CGTmcRect(CGTmcCoord(other.bottomLeft().x(), m_topRight.y() + 1),
            CGTmcCoord(m_topRight.x(), other.topRight().y())));
        break;
    case eBottomRight:
        parts.append(CGTmcRect(other.bottomLeft(), CGTmcCoord(other.topRight().x(), m_bottomLeft.y() - 1)));
        parts.append(CGTmcRect(CGTmcCoord(m_topRight.x() + 1, m_bottomLeft.y()), other.topRight()));
        break;
    case eBottomLeft:
        parts.append(CGTmcRect(other.bottomLeft(), CGTmcCoord(other.topRight().x(), m_bottomLeft.y() - 1)));
        parts.append(CGTmcRect(CGTmcCoord(other.bottomLeft().x(), m_bottomLeft.y()),
            CGTmcCoord(m_bottomLeft.x() - 1, other.topRight().y())));
        break;
    case eInside:
        return;
    case eAround:
        parts.append(CGTmcRect(other.m_bottomLeft, CGTmcCoord(m_bottomLeft.x(), other.m_topRight.y())));
        parts.append(CGTmcRect(CGTmcCoord(m_bottomLeft.x(), other.m_bottomLeft.y()),
            CGTmcCoord(other.m_topRight.x(), m_bottomLeft.y())));
        parts.append(CGTmcRect(CGTmcCoord(m_bottomLeft.x(), m_topRight.y()), other.m_topRight));
        parts.append(CGTmcRect(CGTmcCoord(m_topRight.x(), m_bottomLeft.y()),
            CGTmcCoord(other.m_topRight.x(), m_topRight.y())));
        break;
    }
}

void CGTmcRect::remainingParts(CHBList<CGTmcRect> &parts, const CGTmcRect &other) const
{
    switch (overlap(other)) {
    case eIdentical:
        return;
    case eDisjoint:
        parts.append(*this);
        break;
    case eTopLeft:
        parts.append(CGTmcRect(m_bottomLeft, CGTmcCoord(m_topRight.x(), other.m_bottomLeft.y() - 1)));
        parts.append(CGTmcRect(CGTmcCoord(other.topRight().x() + 1, other.bottomLeft().y()), m_topRight));
        break;
    case eTopRight:
        parts.append(CGTmcRect(m_bottomLeft, CGTmcCoord(m_topRight.x(), other.bottomLeft().y() - 1)));
        parts.append(CGTmcRect(CGTmcCoord(m_bottomLeft.x(), other.bottomLeft().y()),
            CGTmcCoord(other.bottomLeft().x(), m_topRight.y())));
        break;
    case eBottomRight:
        parts.append(CGTmcRect(m_bottomLeft, CGTmcCoord(other.bottomLeft().x() - 1, other.topRight().y())));
        parts.append(CGTmcRect(CGTmcCoord(other.bottomLeft().x(), other.topRight().y() + 1), m_topRight));
        break;
    case eBottomLeft:
        parts.append(CGTmcRect(CGTmcCoord(m_bottomLeft.x(), other.topRight().y() + 1), m_topRight));
        parts.append(CGTmcRect(CGTmcCoord(other.topRight().x() + 1, m_bottomLeft.y()),
            CGTmcCoord(m_topRight.x(), other.topRight().y())));
        break;
    case eInside:
        parts.append(CGTmcRect(m_bottomLeft, CGTmcCoord(other.m_bottomLeft.x(), m_topRight.y())));
        parts.append(CGTmcRect(CGTmcCoord(other.m_bottomLeft.x(), m_bottomLeft.y()),
            CGTmcCoord(m_topRight.x(), other.m_bottomLeft.y())));
        parts.append(CGTmcRect(CGTmcCoord(other.m_bottomLeft.x(), other.m_topRight.y()), m_topRight));
        parts.append(CGTmcRect(CGTmcCoord(other.m_topRight.x(), other.m_bottomLeft.y()),
            CGTmcCoord(m_topRight.x(), other.m_topRight.y())));
        break;
    case eAround:
        return;
    }
}
