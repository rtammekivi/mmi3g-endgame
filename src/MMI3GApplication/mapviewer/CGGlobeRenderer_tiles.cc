/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __sdivsi3_i4=0x08048e3c */
#include "CGGlobeRenderer.h"

int roundToInt(double value) __asm__("FUN_09259a98");

extern const SGGlobePosition viewDistance __asm__("d_09d89a98");

void CGGlobeRenderer::corners(SGGlobeCorner *corners, unsigned quadrant, unsigned size)
{
    corners[0].set(0, 0, 0);
    corners[1].set(0, 0, 0);
    corners[2].set(0, 0, 0);
    corners[3].set(0, 0, 0);
    switch (quadrant) {
    case 0:
        corners[0].set(0, 0, 0);
        corners[2].set(1, size - 1, 0);
        corners[1].set(4, (size - 1) / 2, (size - 1) / 2);
        corners[3].set(6, (size - 1) / 2, 0);
        break;
    case 1:
        corners[0].set(1, size - 1, 0);
        corners[2].set(2, size - 1, size - 1);
        corners[1].set(4, (size - 1) / 2, (size - 1) / 2);
        corners[3].set(7, size - 1, (size - 1) / 2);
        break;
    case 2:
        corners[0].set(2, size - 1, size - 1);
        corners[2].set(3, 0, size - 1);
        corners[1].set(4, (size - 1) / 2, (size - 1) / 2);
        corners[3].set(8, (size - 1) / 2, size - 1);
        break;
    case 3:
        corners[0].set(3, 0, size - 1);
        corners[2].set(0, 0, 0);
        corners[1].set(4, (size - 1) / 2, (size - 1) / 2);
        corners[3].set(5, 0, (size - 1) / 2);
        break;
    }
}

void CGGlobeRenderer::setVisible(const SGGlobeWindow &window)
{
    setVisible(SGGlobePosition(window.m_x, window.m_y),
               SGGlobePosition(window.m_x + window.m_size.m_x, window.m_y + window.m_size.m_y), 1);
}

void CGGlobeRenderer::resetTile(SGGlobeTile &tile) const
{
    tile.m_position = viewDistance;
    tile.m_flags = 0;
    tile.m_vertexCount = -1;
}

int CGGlobeRenderer::wrap(int value, int count) const
{
    int result = value % count;
    if (result < 0)
        result += count;
    return result;
}

void CGGlobeRenderer::stepSpiral(int &x, int &y, int &stepX, int &stepY, int &remaining, int &length) const
{
    x += stepX;
    y += stepY;
    if (--remaining == 0) {
        if (stepX) {
            length++;
            stepY = -stepX;
            stepX = 0;
        } else {
            stepX = stepY;
            stepY = 0;
        }
        remaining = length;
    }
}

void CGGlobeRenderer::scroll(const SGGlobePoint &distance, float &height)
{
    SGGlobeVector move(distance.m_x / 1e7f * 72000.0f, distance.m_y / 1e7f * 111111.11f);
    height /= 100.0f;
    scroll(move);
    height *= 100.0f;
}

void CGGlobeRenderer::toMap(SGGlobePoint &point) const
{
    if (m_projection) {
        SGGlobePosition position(point.m_x, point.m_y);
        m_projection->toMap(position);
        int x = roundToInt(position.m_x);
        int y = roundToInt(position.m_y);
        point = SGGlobePoint(x, y);
    }
}

void CGGlobeRenderer::fromMap(SGGlobePoint &point) const
{
    if (m_projection) {
        SGGlobePosition position(point.m_x, point.m_y);
        m_projection->fromMap(position);
        int x = roundToInt(position.m_x);
        int y = roundToInt(position.m_y);
        point = SGGlobePoint(x, y);
    }
}

void CGGlobeRenderer::unitsToMap(SGGlobePoint &point) const
{
    if (m_projection) {
        SGGlobePosition position(point.m_x * 72000.0f / 1e7f, point.m_y * 111111.11f / 1e7f);
        m_projection->toMap(position);
        point.m_x = roundToInt(position.m_x);
        point.m_y = roundToInt(position.m_y);
    }
}

void CGGlobeRenderer::unitsFromMap(SGGlobePoint &point) const
{
    if (m_projection) {
        SGGlobePosition position(point.m_x, point.m_y);
        m_projection->fromMap(position);
        point.m_x = roundToInt(position.m_x * 1e7f / 72000.0f);
        point.m_y = roundToInt(position.m_y * 1e7f / 111111.11f);
    }
}
