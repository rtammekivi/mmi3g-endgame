/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-reorder-blocks */
struct pw_cell {
    unsigned cat;
    unsigned time;
    unsigned first;
    unsigned ilvu_end;
    unsigned last_vobu;
    unsigned last;
};

struct pw_info {
    void *vt;
    char pad4[8];
    pw_cell cells[255];

    unsigned angle_cell(unsigned c, int n) __asm__("FUN_0826b120");
};

unsigned pw_info::angle_cell(unsigned c, int n)
{
    if ((cells[c - 1].cat >> 28 & 3) == 1)
        for (;;) {
            if ((cells[c - 1].cat >> 30 & 3) == 1)
                return c + n - 1;
            c--;
        }
    return c;
}
