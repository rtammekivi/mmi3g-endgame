/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CLwtPoiSearch.h"

int readScales(int type, int y, double *horizontal, double *vertical) __asm__("FUN_093872dc");

static inline double min(double first, double second)
{
    return first <= second ? first : second;
}

void CLwtPoiSearcher::setPosition(int x, int y)
{
    m_position.m_x = x;
    m_position.m_y = y;
    initScale(&m_position);
    m_x = x;
    m_y = y;
    double horizontal = 1.0;
    double vertical = 1.0;
    if (!readScales(3, m_position.m_y, &horizontal, &vertical))
        m_scale = min(horizontal, vertical);
    else
        m_scale = 1.0f;
}

unsigned CLwtPoiSearcher::getScaledDistance(int distance)
{
    return (unsigned)(m_scale * distance);
}
