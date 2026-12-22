/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN10CG3dBoundsC1Ev=0x080cd118 */
#include "CG3dGeometry.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_file[] __asm__("s_093e1ecc");
extern const float maximumCoordinate __asm__("d_09d0d208");
extern const float minimumCoordinate __asm__("d_09d0d20c");

CG3dBounds::CG3dBounds()
{
    m_minimum.fill(maximumCoordinate);
    CG3dPoint2 &maximum = m_maximum;
    maximum.m_coordinates[1] = maximum.m_coordinates[0] = minimumCoordinate;
}

void CG3dBounds::clear()
{
    CG3dPoint2 center;
    center.fill(0.0f);
    m_minimum.fill(maximumCoordinate);
    CG3dPoint2 &maximum = m_maximum;
    maximum.m_coordinates[1] = maximum.m_coordinates[0] = minimumCoordinate;
}

float CG3dPoint2::at(int index) const
{
    switch (index) {
    case 0:
        return m_coordinates[0];
    case 1:
        return m_coordinates[1];
    }
    hbAssertFailed(318, s_file);
    return 0.0f;
}

void CG3dBounds::extend(const CG3dPoint2 &point)
{
    for (int i = 0; i <= 1; i++) {
        const float value = point.at(i);
        if (value < m_minimum.at(i))
            m_minimum.at(i) = value;
        if (value > m_maximum.at(i))
            m_maximum.at(i) = value;
    }
}
