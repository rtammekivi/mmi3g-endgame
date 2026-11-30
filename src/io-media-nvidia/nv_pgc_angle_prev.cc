/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pp_cell {
    unsigned cat;
    unsigned time;
    unsigned first;
    unsigned ilvu_end;
    unsigned last_vobu;
    unsigned last;
};

struct pp_info {
    void *vt;
    char pad4[8];
    pp_cell cells[255];

    int prev_cell(unsigned c, int n, int *out) __asm__("FUN_0826af80");
};

int pp_info::prev_cell(unsigned c, int n, int *out)
{
    if ((cells[c - 1].cat >> 30 & 3) != 0)
        while ((cells[c - 1].cat >> 30 & 3) != 1)
            c--;
    for (unsigned i = c - 1; i != 0; i--) {
        unsigned m = cells[i - 1].cat >> 30 & 3;
        if (m == 0) {
            *out = i;
            return 1;
        }
        if (m == 1) {
            *out = n + i - 1;
            return 1;
        }
    }
    return 0;
}
