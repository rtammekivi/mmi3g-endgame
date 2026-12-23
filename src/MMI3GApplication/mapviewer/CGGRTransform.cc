/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN10SGGRBoundsC1Ev=0x092b20d0 _ZN13CGGRTransformC1Ev=0x08d59844 */
#include "CGGRTransform.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char fileCGGRTileRenderer[] __asm__("s_09a06910");
extern const double largestDouble __asm__("d_09d0d1f8");
extern const double smallestDouble __asm__("d_09d0d200");

int CGGRTransform::hasSameScale(const CGGRTransform &other) const
{
    return m_values[0][0] == other.m_values[0][0] && m_values[0][1] == other.m_values[0][1] && m_values[1][0] == other.m_values[1][0]
           && m_values[1][1] == other.m_values[1][1];
}

SGGRBounds::SGGRBounds() : m_from(largestDouble, largestDouble), m_to(smallestDouble, smallestDouble)
{
}

SGGRPoint CGGRTransform::operator*(const SGGRPoint &point) const
{
    return SGGRPoint(point.m_x * m_values[0][0] + m_values[0][1] * point.m_y + m_values[0][2], m_values[1][0] * point.m_x + m_values[1][1] * point.m_y + m_values[1][2]);
}

CGGRTransform CGGRTransform::inverse() const
{
    CGGRTransform inverse;
    double determinant = m_values[0][0] * m_values[1][1] - m_values[0][1] * m_values[1][0];
    if (determinant == 0) {
        hbAssertFailed(407, fileCGGRTileRenderer);
    } else {
        double factor = 1 / determinant;
        inverse.m_values[0][0] = m_values[1][1] * factor;
        inverse.m_values[0][1] = -m_values[0][1] * factor;
        inverse.m_values[0][2] = (m_values[0][1] * m_values[1][2] - m_values[0][2] * m_values[1][1]) * factor;
        inverse.m_values[1][0] = -m_values[1][0] * factor;
        inverse.m_values[1][1] = m_values[0][0] * factor;
        inverse.m_values[1][2] = (m_values[0][2] * m_values[1][0] - m_values[0][0] * m_values[1][2]) * factor;
    }
    return inverse;
}

void SGGRBounds::include(const SGGRPoint &point)
{
    for (int axis = 0; axis < 2; axis++) {
        double value = point[axis];
        if (value < m_from[axis])
            m_from[axis] = value;
        if (value > m_to[axis])
            m_to[axis] = value;
    }
}

void CGGRTransform::operator*=(const double &factor)
{
    m_values[0][0] *= factor;
    m_values[0][1] *= factor;
    m_values[0][2] *= factor;
    m_values[1][0] *= factor;
    m_values[1][1] *= factor;
    m_values[1][2] *= factor;
}

SGGRVector CGGRTransform::operator*(const SGGRVector &vector) const
{
    return SGGRVector(m_values[0][0] * vector.m_x + m_values[0][1] * vector.m_y + m_values[0][2], m_values[1][0] * vector.m_x + m_values[1][1] * vector.m_y + m_values[1][2]);
}
