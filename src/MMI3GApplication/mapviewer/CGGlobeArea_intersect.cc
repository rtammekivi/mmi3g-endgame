/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGGlobeGeometry.h"

extern const SGGlobeArea emptyArea __asm__("d_09d89ab0");

SGGlobeArea &SGGlobeArea::intersect(const SGGlobeArea &other)
{
    if (other.isEmpty()) {
        *this = emptyArea;
    } else if (!isEmpty()) {
        double left = this->left();
        double top = this->top();
        double right = this->right();
        double bottom = this->bottom();
        if (other.left() > left)
            left = other.left();
        if (right > other.right())
            right = other.right();
        if (other.top() > top)
            top = other.top();
        if (bottom > other.bottom())
            bottom = other.bottom();
        if (left > right)
            left = right;
        if (top > bottom)
            top = bottom;
        m_position.m_x = left;
        m_position.m_y = top;
        m_size = SGGlobePosition(right - left, bottom - top);
    }
    return *this;
}
