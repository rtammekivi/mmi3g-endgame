/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3DRenderer.h"

int roundToInt(double value) __asm__("FUN_09259a98");

void CG3DRenderer::scroll(const SGGlobePoint &distance, float &height)
{
    SGGlobeVector move(distance.m_x / 1e7f * 72000.0f, distance.m_y / 1e7f * 111111.11f);
    height /= 100.0f;
    scroll(move);
    height *= 100.0f;
}

void CG3DRenderer::toMap(SGGlobePoint &point) const
{
    if (m_projection) {
        SGGlobePosition position(point.m_x, point.m_y);
        m_projection->toMap(position);
        int x = roundToInt(position.m_x);
        int y = roundToInt(position.m_y);
        point = SGGlobePoint(x, y);
    }
}

void CG3DRenderer::fromMap(SGGlobePoint &point) const
{
    if (m_projection) {
        SGGlobePosition position(point.m_x, point.m_y);
        m_projection->fromMap(position);
        int x = roundToInt(position.m_x);
        int y = roundToInt(position.m_y);
        point = SGGlobePoint(x, y);
    }
}

void CG3DRenderer::unitsToMap(SGGlobePoint &point) const
{
    if (m_projection) {
        SGGlobePosition position(point.m_x * 72000.0f / 1e7f, point.m_y * 111111.11f / 1e7f);
        m_projection->toMap(position);
        point.m_x = roundToInt(position.m_x);
        point.m_y = roundToInt(position.m_y);
    }
}

void CG3DRenderer::unitsFromMap(SGGlobePoint &point) const
{
    if (m_projection) {
        SGGlobePosition position(point.m_x, point.m_y);
        m_projection->fromMap(position);
        point.m_x = roundToInt(position.m_x * 1e7f / 72000.0f);
        point.m_y = roundToInt(position.m_y * 1e7f / 111111.11f);
    }
}
