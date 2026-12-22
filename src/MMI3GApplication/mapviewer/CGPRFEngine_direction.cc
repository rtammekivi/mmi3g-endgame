/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1ERKS_=0x08121ba0 __fpscr_values=0x09a61230 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGPRFEngine.h"

float getCosine(short angle) __asm__("FUN_08cf950c");
float getSine(short angle) __asm__("FUN_08cf94bc");
UInt16 getAngle(int x, int y) __asm__("FUN_08cf965c");

CScreenRect CScreenRect::operator&(const CScreenRect &other) const
{
    if (other.size().isEmpty())
        return other;
    if (size().isEmpty())
        return *this;
    int left = m_position.m_x;
    int right = left + size().m_width;
    int top = m_position.m_y;
    int bottom = top + size().m_height;
    if (left < other.m_position.m_x)
        left = other.m_position.m_x;
    int otherRight = other.m_position.m_x + other.size().m_width;
    if (right > otherRight)
        right = otherRight;
    if (top < other.m_position.m_y)
        top = other.m_position.m_y;
    int otherBottom = other.m_position.m_y + other.size().m_height;
    if (bottom > otherBottom)
        bottom = otherBottom;
    if (left > right)
        left = right;
    if (top > bottom)
        top = bottom;
    return CScreenRect(CScreenPoint(left, top), CScreenSize(right - left, bottom - top));
}

bool CGPRFEngine::layoutAlong(const CScreenPoint &from, const CScreenPoint &to, const int *text, CGPRFGlyph *glyphs, CGPRFObstacle *obstacle, int layer, CScreenRect *bounds) const
{
    UInt16 angle = getAngle(to.m_x - from.m_x, from.m_y - to.m_y);
    CScreenPoint position = from;
    CScreenPoint *overhang = 0;
    switch (m_horizontal) {
    case AlignCenter: {
        CScreenRect extent;
        getExtent(text, 1000, extent, overhang, 0);
        position.m_x = (from.m_x + to.m_x) / 2;
        position.m_y = (from.m_y + to.m_y) / 2;
        int x = position.m_x;
        position.m_x = x - static_cast<int>(getCosine(angle) * extent.m_size.m_width * 0.5f);
        int y = position.m_y;
        position.m_y = y + static_cast<int>(getSine(angle) * extent.m_size.m_width * 0.5f);
        break;
    }
    case AlignRight: {
        CScreenRect extent;
        getExtent(text, 1000, extent, overhang, 0);
        int x = to.m_x;
        position.m_x = x - static_cast<int>(getCosine(angle) * extent.m_size.m_width);
        int y = to.m_y;
        position.m_y = y + static_cast<int>(getSine(angle) * extent.m_size.m_width);
        break;
    }
    }
    return layoutRotated(position, text, glyphs, angle, bounds, obstacle, layer, 0);
}
