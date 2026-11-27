/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __divdi3_i4=0x08045630 */

struct NvTsPcr {
    int x0[6];
    int valid;
    long long pcr;
    int x36[2];
    int err;
};

struct NvTsSrc {
    char x0[0x1bc];
    NvTsPcr t;
};

int nv_ts_done(NvTsSrc *s, int r) __asm__("FUN_080ea5c0");

int nv_ts_set_pcr(NvTsSrc *s, long long pcr) __asm__("FUN_080ea420");
int nv_ts_set_pcr(NvTsSrc *s, long long pcr)
{
    NvTsPcr *t = &s->t;
    if (!t->valid) {
        t->pcr = pcr / 300;
        t->valid = 1;
    } else if (pcr < t->pcr) {
        t->pcr -= 0x200000000LL;
    }
    return nv_ts_done(s, 0);
}
