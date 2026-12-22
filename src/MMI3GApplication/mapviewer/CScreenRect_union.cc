/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1ERKS_=0x08121ba0 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"

CScreenRect &CScreenRect::operator|=(const CScreenRect &other)
{
    if (size().isEmpty())
        return *this = other;
    if (!other.size().isEmpty()) {
        int left = m_position.m_x;
        int right = left + size().m_width;
        int top = m_position.m_y;
        int bottom = size().m_height + top;
        if (other.m_position.m_x < left)
            left = other.m_position.m_x;
        int otherRight = other.m_position.m_x + other.size().m_width;
        if (otherRight > right)
            right = otherRight;
        if (other.m_position.m_y < top)
            top = other.m_position.m_y;
        int otherBottom = other.m_position.m_y + other.size().m_height;
        if (otherBottom > bottom)
            bottom = otherBottom;
        m_position.m_x = left;
        m_position.m_y = top;
        m_size = CScreenSize(right - left, bottom - top);
    }
    return *this;
}
