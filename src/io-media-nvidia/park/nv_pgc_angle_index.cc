/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-expensive-optimizations */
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

    int angle_index(int c) __asm__("FUN_0826b6a0");
};

int pt_info::angle_index(int c)
{
    int i = c;
    if ((cells[c - 1].cat >> 28 & 3) == 1) {
        int j = c;
        while ((cells[j - 1].cat >> 30 & 3) != 1)
            j--;
        i = j;
    }
    return c - i + 1;
}
