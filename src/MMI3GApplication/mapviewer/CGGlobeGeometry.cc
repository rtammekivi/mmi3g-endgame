/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN11SGGlobeKnotC1Ev=0x092e0e20 _ZN11SGGlobeKnotC1ERKS_=0x092e5934 _ZN10SGGlobeKeyC1Ev=0x092e7174 _ZN10SGGlobeKeyC1ERKfRK11SGGlobeKnot=0x092e5964 _ZN14CGGlobeFrustumC1Ev=0x092e478c */
#include "CGGlobeGeometry.h"

SGGlobeRect &SGGlobeRect::operator=(const SGGlobeRect &other)
{
    m_x = other.m_x;
    m_y = other.m_y;
    m_width = other.m_width;
    m_height = other.m_height;
    return *this;
}

void CGGlobeFrustum::setScale(const CGGlobeVector &scale)
{
    m_scale = scale;
}

CGGlobeFrustum::CGGlobeFrustum() : m_width(0), m_height(0), m_origin(0, 0, 0, 1), m_scale(1, 1, 1, 1)
{
}

CGGlobeVector CGGlobeVector::operator-(const CGGlobeVector &other) const
{
    return CGGlobeVector(m_values[0] - other.m_values[0], m_values[1] - other.m_values[1], m_values[2] - other.m_values[2], 1);
}

SGGlobeRect &SGGlobeRect::normalize()
{
    SGGlobeOffset<float> moved;
    float width = 0;
    float height = 0;
    if (m_width < 0)
        width = m_width = -m_width;
    if (m_height < 0)
        height = m_height = -m_height;
    m_x -= width;
    m_y -= height;
    return *this;
}

SGGlobeKnot::SGGlobeKnot(const SGGlobeKnot &other) : m_position(other.m_position), m_16(other.m_16), m_20(other.m_20)
{
}

SGGlobeKey::SGGlobeKey(const float &time, const SGGlobeKnot &knot) : m_time(time), m_knot(knot)
{
}

SGGlobeKnot &SGGlobeKnot::operator=(const SGGlobeKnot &other)
{
    if (this != &other) {
        m_position = other.m_position;
        m_16 = other.m_16;
        m_20 = other.m_20;
    }
    return *this;
}

SGGlobeKnot::SGGlobeKnot() : m_16(0), m_20(0)
{
}

SGGlobeKey::SGGlobeKey() : m_time(0)
{
}
