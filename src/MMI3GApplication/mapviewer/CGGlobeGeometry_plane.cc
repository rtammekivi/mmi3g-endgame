/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGGlobeGeometry.h"

float squareRoot(float value) __asm__("FUN_08049788");

inline CGGlobeVector CGGlobeVector::difference(const CGGlobeVector &other) const
{
    return CGGlobeVector(m_values[0] - other.m_values[0], m_values[1] - other.m_values[1], m_values[2] - other.m_values[2]);
}

inline CGGlobeVector CGGlobeVector::cross(const CGGlobeVector &other) const
{
    return CGGlobeVector(y() * other.z() - other.y() * z(), z() * other.x() - other.z() * x(), x() * other.y() - other.x() * y());
}

inline float CGGlobeVector::dot(const CGGlobeVector &other) const
{
    return m_values[0] * other.m_values[0] + m_values[1] * other.m_values[1] + m_values[2] * other.m_values[2];
}

inline void CGGlobeVector::normalize()
{
    float length = squareRoot(x() * x() + y() * y() + z() * z());
    for (unsigned i = 0; i < 3; i++)
        m_values[i] /= length;
    m_values[3] = 1.0f;
}

void SGGlobePlane::set(const CGGlobeVector &first, const CGGlobeVector &origin, const CGGlobeVector &second)
{
    CGGlobeVector firstEdge;
    CGGlobeVector secondEdge;
    firstEdge = first.difference(origin);
    secondEdge = second.difference(origin);
    m_normal = secondEdge.cross(firstEdge);
    m_normal.normalize();
    m_origin = origin;
    m_distance = -(m_normal.dot(m_origin));
}
