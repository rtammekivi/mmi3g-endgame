/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3DRenderer.h"

double squareRoot(double value) __asm__("FUN_08048dcc");

enum { NearPlane = 4, FarPlane };

inline double SG3DVertex::dot(const SG3DVertex &other) const
{
    return m_values[0] * other.m_values[0] + m_values[1] * other.m_values[1] + m_values[2] * other.m_values[2];
}

inline void SG3DVertex::normalize()
{
    double length = squareRoot(x() * x() + y() * y() + z() * z());
    for (unsigned i = 0; i < 3; i++)
        m_values[i] /= length;
    m_values[3] = 1;
}

inline SG3DVertex SG3DVertex::negated() const
{
    return SG3DVertex(-m_values[0], -m_values[1], -m_values[2]);
}

inline void SG3DPlane::set(const SG3DVertex &normal, const SG3DVertex &origin)
{
    m_origin = origin;
    m_normal = normal;
    m_normal.normalize();
    m_distance = -(m_normal.dot(m_origin));
}

void CG3DFrustum::setDepthPlanes(const SG3DVertex &direction, const SG3DVertex &farPoint)
{
    SG3DVertex normal;
    normal = direction.negated();
    normal.m_values[2] = 0;
    normal.normalize();
    m_planes[NearPlane].set(normal.negated(), m_origin);
    m_planes[FarPlane].set(normal, farPoint);
}
