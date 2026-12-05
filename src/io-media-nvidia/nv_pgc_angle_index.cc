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

    int angle_index(int c) __asm__("FUN_0826b6a0");
};

int pt_info::angle_index(int c)
{
    int j = c, i;
    if ((cells[c - 1].cat >> 28 & 3) != 1)
        i = c;
    else {
        while ((cells[j - 1].cat >> 30 & 3) != 1)
            j--;
        i = j;
    }
    c -= i;
    return c + 1;
}
