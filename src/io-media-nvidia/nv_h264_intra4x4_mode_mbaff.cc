/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-cse-skip-blocks */
struct gj_mbf {
    unsigned short flags;
    char pad[8];
};

struct gj_mbi {
    short x0;
    short slice;
    short type;
    char field;
    char x7[5];
    signed char dt;
    char x13[44 - 13];
    short left;
    short top;
    char x48[4];
    unsigned char *x52;
    char pad56[0x1c4 - 56];
};

struct gj_blk {
    char pad0[0xc40];
    unsigned char m4[16];
    unsigned char m8[4];
    char pad[0xf64 - 0xc54];
};

struct gj_pa {
    char pad0[28];
    int w;
    int h;
    int x220;
    int x224;
    int x228;
    int x22c;
    int x230;
    int x234;
    int x238;
};

struct gj_pb {
    int x23c;
    int cur;
    gj_mbf *flags;
    gj_mbf *flag;
    gj_mbi *mbs;
    gj_mbi *mb;
    gj_blk *blks;
    gj_blk *blk;
};

struct gj_ctx {
    char pad0[0x1fc];
    gj_pa a;
    gj_pb b;
};

extern const int gj_a_blk[16] __asm__("d_08379624");
extern const int gj_b_blk[16] __asm__("d_08379664");
extern const int gj_a_blk_tf[16] __asm__("d_083796a4");
extern const int gj_a_blk_bf[16] __asm__("d_083796e4");
extern const int gj_a_blk_fr[16] __asm__("d_08379724");
extern const int gj_a_in[16] __asm__("d_083797e4");
extern const int gj_b_in[16] __asm__("d_08379824");
extern const int gj_a_bot[16] __asm__("d_08379884");

int gj_is_inter(int t) __asm__("FUN_0824da40");
int gj_avail_a(gj_ctx *c, int blk) __asm__("FUN_081e14a0");
int gj_avail_b(gj_ctx *c, int blk) __asm__("FUN_081e1580");
int gj_avail_c(gj_ctx *c, int blk) __asm__("FUN_081e1620");

void gj_intra4x4_modes_mbaff(gj_ctx *c, int *modes, char *prev, unsigned char *rem) __asm__("FUN_081e0e80");

static inline bool gj_na(gj_ctx *c, int i)
{
    return !gj_avail_a(c, i);
}

static inline bool gj_nb(gj_ctx *c, int i)
{
    return !gj_avail_b(c, i);
}

void gj_intra4x4_modes_mbaff(gj_ctx *c, int *modes, char *prev, unsigned char *rem)
{
    int na, nb, ablk, bblk, forced, ma, mb, pred, mode;
    int frame = !c->b.mbs[c->b.cur].field;
    int top = (c->b.cur & 1) ^ 1;
    for (int i = 0; i < 16; i++) {
        if (gj_a_in[i]) {
            na = c->b.cur;
            ablk = gj_a_blk[i];
        } else {
            ablk = 0;
            int h = c->b.cur >> 1;
            int q = h / c->a.w;
            if (h != q * c->a.w) {
                na = (c->b.cur - 2) & ~1;
                ablk = gj_a_blk[i];
                int nfr = !c->b.mbs[na].field;
                if (frame) {
                    if (top) {
                        if (!nfr)
                            ablk = gj_a_blk_tf[i];
                    } else if (nfr)
                        na++;
                    else
                        ablk = gj_a_blk_bf[i];
                } else if (top) {
                    if (nfr) {
                        bool zero = gj_a_bot[i] == 0;
                        na += !zero;
                        ablk = gj_a_blk_fr[i];
                    }
                } else if (nfr) {
                    bool zero = gj_a_bot[i] == 0;
                    na += !zero;
                    ablk = gj_a_blk_fr[i];
                } else
                    na++;
                if (__builtin_expect(!(c->b.flags[na].flags & 1) || c->b.mbs[na].slice != c->a.x238, 0)) {
                    na = -2;
                    ablk = 0;
                }
            } else
                na = -2;
        }
        if (gj_b_in[i]) {
            nb = c->b.cur;
            bblk = gj_b_blk[i];
        } else {
            nb = -2;
            if (c->b.cur >> 1 >= c->a.w)
                nb = (c->b.cur & ~1) - 2 * c->a.w;
            bblk = gj_b_blk[i];
            if (frame) {
                nb++;
                if (!top)
                    nb = c->b.cur - 1;
            } else if (top) {
                if (nb < 0)
                    goto done;
                if (!c->b.mbs[nb].field)
                    nb++;
            } else
                nb++;
            if (nb >= 0 && (!(c->b.flags[nb].flags & 1) || c->b.mbs[nb].slice != c->a.x238)) {
                nb = -2;
                bblk = 0;
            }
        }
    done:
        if (na < 0 || nb < 0 || (na >= 0 && gj_is_inter(c->b.mbs[na].type) && c->a.x228 == 1)
            || (nb >= 0 && gj_is_inter(c->b.mbs[nb].type) && c->a.x228 == 1))
            forced = 1;
        else
            forced = 0;
        if (forced == 1 || c->b.mbs[na].type != 0)
            ma = 2;
        else if (!(c->b.flags[na].flags & 0x10))
            ma = c->b.blks[na].m4[ablk];
        else {
            int i8 = i >> 2;
            int n = c->b.cur;
            if ((i8 & 1) == 0) {
                if (c->a.x234)
                    n = c->b.mb->left + c->b.mb->x52[i8];
                else
                    n = c->b.mb->left;
            }
            ma = c->b.blks[n].m8[ablk >> 2];
        }
        if (forced == 1 || c->b.mbs[nb].type != 0)
            mb = 2;
        else if (!(c->b.flags[nb].flags & 0x10))
            mb = c->b.blks[nb].m4[bblk];
        else {
            int i8 = i >> 2;
            int n = c->b.cur;
            int j = i8 - 2;
            if (i8 <= 1) {
                if (c->a.x234) {
                    n = c->b.mb->top + c->b.mb->dt;
                    if (c->b.mb->dt == -1)
                        n = c->b.cur - 1;
                } else
                    n = c->b.mb->top;
                j = i8 + 2;
            }
            mb = c->b.blks[n].m8[j];
        }
        pred = mb < ma ? mb : ma;
        if (prev[i])
            mode = pred;
        else if (rem[i] < pred)
            mode = rem[i];
        else
            mode = rem[i] + 1;
        c->b.blk->m4[i] = mode;
        int m = mode;
        if (m == 2) {
            int l = !gj_na(c, i);
            int t = gj_nb(c, i) == 0;
            if (l && t)
                m = 2;
            else if (l)
                m = 10;
            else if (t)
                m = 11;
            else
                m = 9;
        } else if (m == 3 || m == 7) {
            if (!gj_avail_c(c, i))
                m = m == 3 ? 12 : 13;
        }
        modes[i] = m;
    }
}
