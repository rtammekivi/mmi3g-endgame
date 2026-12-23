/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11SGGlobeAreaC1Ev=0x092e8fb4 _ZN11SGGlobeAreaC1ERKS_=0x092e4888 _ZN11SGGlobeAreaC1ERK15SGGlobePositionS2_=0x092e69c0 */
#include "CGGlobeGeometry.h"

SGGlobeArea::SGGlobeArea(const SGGlobeArea &other) : m_position(other.m_position), m_size(other.m_size)
{
}

SGGlobeArea &SGGlobeArea::normalize()
{
    SGGlobeOffset<double> moved;
    double width = 0;
    double height = 0;
    if (m_size.m_x < 0)
        width = m_size.m_x = -m_size.m_x;
    if (m_size.m_y < 0)
        height = m_size.m_y = -m_size.m_y;
    m_position.m_x -= width;
    m_position.m_y -= height;
    return *this;
}

SGGlobeArea::SGGlobeArea(const SGGlobePosition &position, const SGGlobePosition &size) : m_position(position), m_size(size)
{
    normalize();
}

SGGlobeArea &SGGlobeArea::operator=(const SGGlobeArea &other)
{
    m_position = other.m_position;
    m_size = other.m_size;
    return *this;
}

SGGlobeArea::SGGlobeArea()
{
}
