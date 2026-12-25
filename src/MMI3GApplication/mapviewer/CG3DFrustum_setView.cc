/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3DRenderer.h"

double squareRoot(double value) __asm__("FUN_08048dcc");

inline SG3DVertex SG3DVertex::operator-() const
{
    return SG3DVertex(-m_values[0], -m_values[1], -m_values[2]);
}

inline SG3DVertex SG3DVertex::operator+(const SG3DVertex &other) const
{
    return SG3DVertex(m_values[0] + other[0], m_values[1] + other[1], m_values[2] + other[2]);
}

inline SG3DVertex SG3DVertex::operator*(double factor) const
{
    return SG3DVertex(m_values[0] * factor, m_values[1] * factor, m_values[2] * factor);
}

inline SG3DVertex &SG3DVertex::operator*=(const SG3DVertex &other)
{
    m_values[0] *= other[0];
    m_values[1] *= other[1];
    m_values[2] *= other[2];
    m_values[3] *= other[3];
    return *this;
}

inline SG3DVertex SG3DVertex::cross(const SG3DVertex &other) const
{
    return SG3DVertex(m_values[1] * other.m_values[2] - other.m_values[1] * m_values[2], m_values[2] * other.m_values[0] - other.m_values[2] * m_values[0], m_values[0] * other.m_values[1] - other.m_values[0] * m_values[1]);
}

inline void SG3DVertex::normalize()
{
    double length = squareRoot(x() * x() + y() * y() + z() * z());
    for (unsigned i = 0; i < 3; i++)
        m_values[i] /= length;
    m_values[3] = 1;
}

void CG3DFrustum::setView(const SG3DVertex &eye, const SG3DVertex &direction, const SG3DVertex &up)
{
    SG3DVertex nearCenter;
    SG3DVertex farCenter;
    SG3DVertex x;
    SG3DVertex y;
    SG3DVertex z;
    m_origin = eye;
    z = -direction;
    x = up.cross(z);
    x.normalize();
    y = z.cross(x);
    y.normalize();
    nearCenter = eye - z * m_near;
    farCenter = eye - z * m_far;
    double oy = m_offset.y();
    double top = 1 - oy;
    double bottom = 1 + oy;
    double ox = m_offset.x();
    double right = 1 - ox;
    double left = 1 + ox;
    SG3DVertex nearTopLeft = nearCenter + y * m_nearSize.y() * top - x * m_nearSize.x() * left;
    SG3DVertex nearTopRight = nearCenter + y * m_nearSize.y() * top + x * m_nearSize.x() * right;
    SG3DVertex nearBottomLeft = nearCenter - y * m_nearSize.y() * bottom - x * m_nearSize.x() * left;
    SG3DVertex nearBottomRight = nearCenter - y * m_nearSize.y() * bottom + x * m_nearSize.x() * right;
    SG3DVertex farTopLeft = farCenter + y * m_farSize.y() * top - x * m_farSize.x() * left;
    SG3DVertex farTopRight = farCenter + y * m_farSize.y() * top + x * m_farSize.x() * right;
    SG3DVertex farBottomLeft = farCenter - y * m_farSize.y() * bottom - x * m_farSize.x() * left;
    SG3DVertex farBottomRight = farCenter - y * m_farSize.y() * bottom + x * m_farSize.x() * right;
    m_origin *= m_scale;
    nearTopLeft *= m_scale;
    nearTopRight *= m_scale;
    nearBottomLeft *= m_scale;
    nearBottomRight *= m_scale;
    farTopLeft *= m_scale;
    farTopRight *= m_scale;
    farBottomLeft *= m_scale;
    farBottomRight *= m_scale;
    m_planes[2].set(nearTopRight, nearTopLeft, farTopLeft);
    m_planes[3].set(nearBottomLeft, nearBottomRight, farBottomRight);
    m_planes[0].set(nearTopLeft, nearBottomLeft, farBottomLeft);
    m_planes[1].set(nearBottomRight, nearTopRight, farBottomRight);
    m_planes[4].set(nearTopLeft, nearTopRight, nearBottomRight);
    m_planes[5].set(farTopRight, farTopLeft, farBottomLeft);
}
