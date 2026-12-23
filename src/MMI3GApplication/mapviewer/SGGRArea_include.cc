/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
struct SGGRArea {
    void include(const SGGRArea &other) __asm__("FUN_092dc714");

    float m_left;
    float m_top;
    float m_right;
    float m_bottom;
};

void SGGRArea::include(const SGGRArea &other)
{
    float left = other.m_left;
    if (left < m_left)
        m_left = left;
    float right = other.m_right;
    if (right > m_right)
        m_right = right;
    float top = other.m_top;
    if (top < m_top)
        m_top = top;
    float bottom = other.m_bottom;
    if (bottom > m_bottom)
        m_bottom = bottom;
}
