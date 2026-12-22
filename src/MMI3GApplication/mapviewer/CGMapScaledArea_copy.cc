/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fstrict-aliasing -fno-rerun-cse-after-loop -fcheck-new */
/* asmtree-syms: _ZN15CGMapScaledAreaC1ERKS_=0x08d22690 */

struct CGMapAreaPoint {
    int m_x;
    int m_y;
};

struct CGMapScaledArea {
    CGMapScaledArea(const CGMapScaledArea &other);

    CGMapAreaPoint m_topLeft;
    CGMapAreaPoint m_bottomRight;
    float m_scale;
};

CGMapScaledArea::CGMapScaledArea(const CGMapScaledArea &other)
    : m_topLeft(other.m_topLeft), m_bottomRight(other.m_bottomRight), m_scale(other.m_scale)
{
}
