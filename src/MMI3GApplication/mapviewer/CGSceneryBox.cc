/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Flt=0x09a61148 _ZN12CGSceneryBoxC1Ev=0x093c6244 */
#include "CGSceneryGeometry.h"

struct FloatLimits {
    char m_values[40];
    float m_largest;
    char m_gap[28];
};

extern "C" FloatLimits _Flt;

CGSceneryBox::CGSceneryBox()
{
    minimum().set(_Flt.m_largest, _Flt.m_largest, _Flt.m_largest);
    maximum().set(-_Flt.m_largest, -_Flt.m_largest, -_Flt.m_largest);
}

void CGSceneryBox::include(const CGSceneryPoint &point)
{
    float x = point.x();
    if (m_minimum[0] > x)
        m_minimum[0] = x;
    if (m_maximum[0] < x)
        m_maximum[0] = x;
    float y = point.y();
    if (m_minimum[1] > y)
        m_minimum[1] = y;
    if (m_maximum[1] < y)
        m_maximum[1] = y;
    float z = point.z();
    if (m_minimum[2] > z)
        m_minimum[2] = z;
    if (m_maximum[2] < z)
        m_maximum[2] = z;
}

CGSceneryPoint CGSceneryBox::centre() const
{
    return minimum().sum(maximum()) * 0.5f;
}
