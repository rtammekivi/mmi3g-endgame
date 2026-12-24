/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3DRenderer.h"

double squareRoot(double value) __asm__("FUN_08048dcc");

inline SG3DVertex SG3DVertex::difference(const SG3DVertex &other) const
{
    return SG3DVertex(m_values[0] - other.m_values[0], m_values[1] - other.m_values[1], m_values[2] - other.m_values[2]);
}

inline SG3DVertex SG3DVertex::cross(const SG3DVertex &other) const
{
    return SG3DVertex(y() * other.z() - other.y() * z(), z() * other.x() - other.z() * x(), x() * other.y() - other.x() * y());
}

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

void SG3DPlane::set(const SG3DVertex &first, const SG3DVertex &origin, const SG3DVertex &second)
{
    SG3DVertex firstEdge;
    SG3DVertex secondEdge;
    firstEdge = first.difference(origin);
    secondEdge = second.difference(origin);
    m_normal = secondEdge.cross(firstEdge);
    m_normal.normalize();
    m_origin = origin;
    m_distance = -(m_normal.dot(m_origin));
}
