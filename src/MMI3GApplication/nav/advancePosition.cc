/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-follow-jumps -fno-cse-skip-blocks -fomit-frame-pointer */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */
struct SScaledPosition {
    int m_x;
    int m_y;
    char m_kind;
    char m_level;
    unsigned short m_xScale;
};

void advancePosition(SScaledPosition *position, int distance) __asm__("FUN_08ca7ec4");

void advancePosition(SScaledPosition *position, int distance)
{
    if (!position)
        return;
    const volatile unsigned short &scale = position->m_xScale;
    if (!scale)
        return;
    int size = __builtin_abs(distance);
    if (size < 0x8000)
        size = (distance << 15) / position->m_xScale;
    else if (size < 0x20000)
        size = (distance << 13) / position->m_xScale << 2;
    else if (size < 0x80000)
        size = (distance << 11) / position->m_xScale << 4;
    else if (size < 0x200000)
        size = (distance << 9) / position->m_xScale << 6;
    else if (size < 0x800000)
        size = (distance << 7) / position->m_xScale << 8;
    else if (size < 0x2000000)
        size = (distance << 5) / position->m_xScale << 10;
    else if (size < 0x8000000)
        size = (distance << 3) / position->m_xScale << 12;
    else
        size = distance / position->m_xScale << 15;
    position->m_x += size;
}
