/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
struct SGGRCoord {
    float m_x;
    float m_y;
};

extern const int outlineSize __asm__("d_09a0690c");

void toOutlineCoord(int unused, const SGGRCoord &position, SGGRCoord &coord) __asm__("FUN_092da090");

void toOutlineCoord(int unused, const SGGRCoord &position, SGGRCoord &coord)
{
    float x = position.m_x;
    coord.m_x = x / (outlineSize / 2);
    float y = position.m_y;
    coord.m_y = y / (outlineSize * outlineSize);
}
