/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-cse-follow-jumps -fno-cse-skip-blocks */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */

struct SNavPoint {
    int m_x;
    int m_y;
    short m_8;
    short m_scale;
};

void moveX(SNavPoint *point, int distance) __asm__("FUN_0827c470");

void moveX(SNavPoint *point, int distance)
{
    if (!point)
        return;
    if (*(volatile short *)&point->m_scale) {
        int offset = __builtin_abs(distance);
        if (offset <= 0x7fff)
            offset = (distance << 15) / (unsigned short)point->m_scale;
        else if (offset <= 0x1ffff)
            offset = ((distance << 13) / (unsigned short)point->m_scale) << 2;
        else if (offset <= 0x7ffff)
            offset = ((distance << 11) / (unsigned short)point->m_scale) << 4;
        else if (offset <= 0x1fffff)
            offset = ((distance << 9) / (unsigned short)point->m_scale) << 6;
        else if (offset <= 0x7fffff)
            offset = ((distance << 7) / (unsigned short)point->m_scale) << 8;
        else if (offset <= 0x1ffffff)
            offset = ((distance << 5) / (unsigned short)point->m_scale) << 10;
        else if (offset <= 0x7ffffff)
            offset = ((distance << 3) / (unsigned short)point->m_scale) << 12;
        else
            offset = (distance / (unsigned short)point->m_scale) << 15;
        point->m_x += offset;
    }
}
