/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct SearchSub12 {
    int f0[13];
    int f52;
};

struct SearchSub8 {
    int f0[27];
    int f108;
};

struct SearchItem {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
};

struct SearchCtx {
    int f0[2];
    struct SearchSub8 *f8;
    struct SearchSub12 *f12;
    int f16;
    int count;
    int cap;
    struct SearchItem *cur;
    struct SearchItem items[100];
    int f2832;
};

int Chart_Parse(struct SearchSub8 *sub, int *count, unsigned short flags) __asm__("FUN_0810f96c");
void Search_TakeError(int *out, int *src) __asm__("FUN_080b21d8");

static inline void Search_Fill(struct SearchCtx *s, int n, int *a, int *b, int *c, int *d)
{
    struct SearchSub12 *sub = s->f12;
    int k = 0;
    int i;
    struct SearchItem *cur = s->items;

    s->cur = cur;
    for (i = 0; i < n; i++) {
        int idx = a[i];
        int bv = b[i];

        idx--;
        if (idx != s->f2832) {
            cur[k].f8 = idx;
            cur[k].f12 = bv;
            cur[k].f16 = c[i];
        } else {
            cur[k].f8 = sub->f52;
        }
        cur[k].f0 = k;
        cur[k].f4 = k + 1;
        cur[k].f24 = 1;
        cur[k].f20 = d[i];
        k++;
    }
    s->count = k;
    s->cap = k;
}

int Search_Run(struct SearchCtx *s, int n, int *a, int *b, int *c, int *d, int *outErr, unsigned short flags)
    __asm__("FUN_080b239c");

int Search_Run(struct SearchCtx *s, int n, int *a, int *b, int *c, int *d, int *outErr, unsigned short flags)
{
    int res;
    int r;

    *outErr = 0;
    r = 0;
    Search_Fill(s, n, a, b, c, d);
    res = 0;
    if (s->count == 0)
        return 0x4686;
    r = Chart_Parse(s->f8, &s->count, flags);
    if (s->f8->f108 != 0) {
        Search_TakeError(&res, &s->f8->f108);
        return res;
    }
    *outErr = r;
    return 0;
}
