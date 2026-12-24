/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-builtin-fabsf -fno-builtin-sqrtf -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 fabsf=0x08049f68 sqrtf=0x08049788 __movstrSI12_i4=0x0804d180 */
#include "CG3DVector3D.h"

extern "C" float fabsf(float value);
extern "C" float sqrtf(float value);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char fileCG3DVector3D[] __asm__("s_09a276c0");

CG3DVector3D CG3DVector3D::operator-(const CG3DVector3D &other) const
{
    return CG3DVector3D(m_x - other.x(), m_y - other.y(), m_z - other.z());
}

int CG3DVector3D::isSame(const CG3DVector3D &other, float tolerance) const
{
    CG3DVector3D difference = *this - other;
    return fabsf(difference.m_x) < tolerance && fabsf(difference.m_y) < tolerance && fabsf(difference.m_z) < tolerance;
}

CG3DVector3D CG3DVector3D::operator+(const CG3DVector3D &other) const
{
    return CG3DVector3D(m_x + other.x(), m_y + other.y(), m_z + other.z());
}

CG3DVector3D CG3DVector3D::cross(const CG3DVector3D &other) const
{
    return CG3DVector3D(m_y * other.z() - m_z * other.y(), m_z * other.x() - m_x * other.z(), m_x * other.y() - m_y * other.x());
}

float CG3DVector3D::dot(const CG3DVector3D &other) const
{
    return m_x * other.x() + m_y * other.y() + m_z * other.z();
}

CG3DVector3D CG3DVector3D::operator*(float factor) const
{
    return CG3DVector3D(m_x * factor, m_y * factor, m_z * factor);
}

CG3DVector3D CG3DVector3D::operator-() const
{
    return CG3DVector3D(-m_x, -m_y, -m_z);
}

float CG3DVector3D::length() const
{
    return sqrtf(m_x * m_x + m_y * m_y + m_z * m_z);
}

void CG3DVector3D::normalize()
{
    float size = length();
    if (size > 0)
        *this = *this * (1 / size);
}

float CG3DVector3D::operator[](unsigned index) const
{
    switch (index) {
    case 0:
        return m_x;
    case 1:
        return m_y;
    case 2:
        return m_z;
    default:
        hbAssertFailed(91, fileCG3DVector3D);
        return 0;
    }
}
