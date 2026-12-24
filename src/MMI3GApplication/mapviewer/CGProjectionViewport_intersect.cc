/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGMapProjection.h"

extern const CGProjectionViewport nullRect __asm__("d_09d0f298");

CGProjectionViewport &CGProjectionViewport::operator&=(const CGProjectionViewport &other)
{
    if (other.m_size.isEmpty()) {
        *this = nullRect;
    } else if (!m_size.isEmpty()) {
        int left = m_x;
        int top = m_y;
        int right = this->right();
        int bottom = this->bottom();
        if (left < other.m_x)
            left = other.m_x;
        if (right > other.right())
            right = other.right();
        if (top < other.m_y)
            top = other.m_y;
        if (bottom > other.bottom())
            bottom = other.bottom();
        if (left > right)
            left = right;
        if (top > bottom)
            top = bottom;
        m_x = left;
        m_y = top;
        m_size = CGProjectionSize(right - left, bottom - top);
    }
    return *this;
}
