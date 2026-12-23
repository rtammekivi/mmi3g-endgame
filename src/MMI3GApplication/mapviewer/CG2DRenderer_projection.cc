/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG2DRenderer.h"

int roundToInt(double value) __asm__("FUN_09259a98");

void CG2DRenderer::fromMap(SGGlobePoint &point) const
{
    SGGlobePosition position(point.m_x, point.m_y);
    m_inverse.apply(position);
    point.m_x = roundToInt(position.m_x);
    point.m_y = roundToInt(position.m_y);
}

void CG2DRenderer::unitsToMap(SGGlobePoint &point) const
{
    SGGlobePosition position(point.m_x * 72000.0f / 1e7f, point.m_y * 111111.11f / 1e7f);
    m_view.apply(position);
    point.m_x = roundToInt(position.m_x);
    point.m_y = roundToInt(position.m_y);
}

void CG2DRenderer::unitsFromMap(SGGlobePoint &point) const
{
    SGGlobePosition position(point.m_x, point.m_y);
    m_inverse.apply(position);
    point.m_x = roundToInt(position.m_x * 1e7f / 72000.0f);
    point.m_y = roundToInt(position.m_y * 1e7f / 111111.11f);
}

void CG2DRenderer::toView(SGGlobePoint &point) const
{
    if (m_styles) {
        SGGlobePosition position(point.m_x, point.m_y);
        m_styles->toView(position);
        point.m_x = (int)position.m_x;
        point.m_y = (int)position.m_y;
    }
}
