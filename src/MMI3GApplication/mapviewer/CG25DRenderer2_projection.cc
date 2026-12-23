/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG25DRenderer2.h"

int roundToInt(double value) __asm__("FUN_09259a98");

void CG25DRenderer2::fromMap(SGGlobePoint &point) const
{
    SGGlobePosition position(point.m_x, point.m_y);
    transform(position);
    point.m_x = roundToInt(position.m_x);
    point.m_y = roundToInt(position.m_y);
}

void CG25DRenderer2::unitsFromMap(SGGlobePoint &point) const
{
    SGGlobePosition position(point.m_x, point.m_y);
    transform(position);
    point.m_x = roundToInt(position.m_x * 1e7f / 72000.0f);
    point.m_y = roundToInt(position.m_y * 1e7f / 111111.11f);
}
