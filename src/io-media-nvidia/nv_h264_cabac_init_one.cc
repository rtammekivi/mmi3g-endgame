/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ga_ctx {
    char pad0[0x4b38];
    unsigned char st[460][2];
};

struct ga_parser {
    char pad0[68];
    ga_ctx c;
};

void ga_init_one(ga_parser *p, int ctx, int m, int n, int qp) __asm__("FUN_081d98e0");

static inline int ga_clip(int lo, int hi, int v)
{
    int r = lo;
    if (v >= lo) {
        r = v;
        if (v > hi)
            r = hi;
    }
    return r;
}

void ga_init_one(ga_parser *const p, const int ctx, int m, int n, int qp)
{
    int one = 1;
    int q = ga_clip(0, 51, qp);
    int v = ((m * q) >> 4) + n;
    int pre = 1;
    if (v >= one) {
        pre = v;
        if (pre > 126)
            pre = 126;
    }
    if (pre <= 63) {
        ga_ctx *c = &p->c;
        unsigned char *s = ((ga_ctx *)(ctx * 2 + (long)c))->st[0];
        s[0] = 63 - pre;
        s[1] = 0;
    } else {
        ga_ctx *c = &p->c;
        unsigned char *s = ((ga_ctx *)(ctx * 2 + (long)c))->st[0];
        s[0] = pre - 64;
        s[1] = 1;
    }
}
