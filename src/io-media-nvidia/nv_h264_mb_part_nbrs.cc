/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fz_bmb {
    int x0;
    int part;
    int x8;
    int field;
    char pad[112 - 16];
};

struct fz_bctx {
    char pad0[0x4efc];
    fz_bmb *cur;
    char pad1[0x4f10 - 0x4f00];
    fz_bmb *mbs;
    char pad2[0x4f20 - 0x4f14];
    int pos;
    int left;
    int top;
    char pad3[0x4f34 - 0x4f2c];
    int nbr_a[4][4];
    int nbr_b[4][4];
    int nbr_done;
    char pad4[0x6c70 - 0x4fb8];
    int mbaff;
};

extern const int fz_blk_tbl[] __asm__("d_082baf6c");

struct fz_bparser {
    char pad0[68];
    fz_bctx ctx;

    void fz_part_nbrs() __asm__("FUN_081d71c0");
};

static inline int fz_blk(fz_bctx *c, int mb, int x, int y)
{
    if (mb < 0)
        return -1;
    int part = c->mbs[mb].part;
    int b8 = (y & 2) | (x >> 1);
    int r = (mb << 4) | (fz_blk_tbl[(part & 3) * 4 + b8] << 2);
    int sub = (part >> (b8 * 2 + 2)) & 3;
    r |= fz_blk_tbl[(sub * 2 + (y & 1)) * 2 + (x & 1)];
    return r;
}

void fz_bparser::fz_part_nbrs()
{
#define c (&ctx)
    int n, i, h, x8, y8, t, m, h2;
    h = (c->cur->part >> 1) & 1;
    n = (c->cur->part & 3) + (((~c->cur->part >> 1) | c->cur->part) & 1);
    t = c->cur->part;
    for (i = 0; i < n; i++) {
        x8 = (i & h) << 1;
        y8 = ((i >> h) & 1) << 1;
        t >>= 2;
        h2 = (t >> 1) & 1;
        m = (t & 3) + (((~t >> 1) | t) & 1);
        for (int j = 0; j < m; j++) {
            int x = (j & h2) | x8;
            int y = ((j >> h2) & 1) | y8;
            int ma, xa, ya, mb, xb, yb;
            if (c->mbaff) {
                xa = (x - 1) & 3;
                if (x == 0) {
                    int cur = c->pos;
                    int v = ((cur & 1) << 3 | y * 2);
                    v >>= c->mbs[c->left].field - c->mbs[cur].field + 1;
                    ma = c->left | ((v >> 2) & 1);
                    ya = v & 3;
                } else {
                    ma = c->pos;
                    ya = y;
                }
                xb = x;
                yb = (y - 1) & 3;
                if (y == 0) {
                    int cur = c->pos;
                    int f = c->mbs[cur].field;
                    if (~f & cur & 1)
                        mb = cur & -2;
                    else
                        mb = c->top | (1 ^ (f & c->mbs[c->top].field & ~cur));
                } else {
                    mb = c->pos;
                }
            } else {
                xa = (x - 1) & 3;
                ya = y;
                ma = x == 0 ? c->left : c->pos;
                xb = x;
                yb = (y - 1) & 3;
                mb = y == 0 ? c->top : c->pos;
            }
            c->nbr_a[i][j] = fz_blk(c, ma, xa, ya);
            c->nbr_b[i][j] = fz_blk(c, mb, xb, yb);
        }
    }
    c->nbr_done = 1;
#undef c
}
