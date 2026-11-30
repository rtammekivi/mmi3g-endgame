/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pt_cell {
    unsigned cat;
    unsigned time;
    unsigned first;
    unsigned ilvu_end;
    unsigned last_vobu;
    unsigned last;
};

struct pt_info {
    void *vt;
    char pad4[8];
    pt_cell cells[255];

    unsigned cell_type(int c) __asm__("FUN_0826b680");
};

unsigned pt_info::cell_type(int c)
{
    return cells[c - 1].cat >> 16 & 31;
}
