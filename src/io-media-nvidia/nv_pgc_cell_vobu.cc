/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pv_cell {
    unsigned cat;
    unsigned time;
    unsigned first;
    unsigned ilvu_end;
    unsigned last_vobu;
    unsigned last;
};

struct pv_info {
    void *vt;
    char pad4[8];
    pv_cell cells[255];

    int next_cell(unsigned c, int n, int *out) __asm__("FUN_0826aee0");
    int is_first(unsigned c, unsigned s) __asm__("FUN_0826b180");
    int is_last_vobu(unsigned c, unsigned s) __asm__("FUN_0826b1a0");
    int ends_seamless(unsigned c, unsigned s) __asm__("FUN_0826b1c0");
};

int pv_info::is_first(unsigned c, unsigned s)
{
    return s == cells[c - 1].first;
}

int pv_info::is_last_vobu(unsigned c, unsigned s)
{
    return s == cells[c - 1].last_vobu;
}

int pv_info::ends_seamless(unsigned c, unsigned s)
{
    if (s != cells[c - 1].last_vobu)
        return 0;
    int n;
    if (next_cell(c, 1, &n) == 0)
        return 1;
    return (cells[n - 1].cat >> 27 & 1) ^ 1;
}
