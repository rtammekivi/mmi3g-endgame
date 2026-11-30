/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pa_cell {
    unsigned cat;
    unsigned time;
    unsigned first;
    unsigned ilvu_end;
    unsigned last_vobu;
    unsigned last;
};

struct pa_info {
    void *vt;
    char pad4[8];
    pa_cell cells[255];
    unsigned hdr;

    int next_cell(unsigned c, int n, int *out) __asm__("FUN_0826aee0");
};

int pa_info::next_cell(unsigned c, int n, int *out)
{
    for (unsigned i = c + 1; i <= (hdr & 0xff); i++) {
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
