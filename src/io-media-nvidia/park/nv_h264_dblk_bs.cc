/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
void *ge_memset(void *d, int c, unsigned n) __asm__("memset");
void *ge_memcpy(void *d, const void *s, unsigned n) __asm__("memcpy");

struct ge_mbt {
    unsigned short flags;
    unsigned short cbp;
    char pad4[6];
};

struct ge_info {
    char pad0[2];
    short slice;
    char pad4[3];
    char mode;
    char pad8[16 - 8];
    short aoff;
    short boff;
    char pad14[0x138 - 0x14];
    int qp;
    int qpc[2];
    char pad144[0x1c4 - 0x144];
};

struct ge_sub {
    char pad0[16];
    int mbw;
    ge_mbt *mbt;
    ge_info *info;
    int field;
};

union ge_bsf {
    unsigned char f[4];
    struct {
        unsigned int filt : 1;
        unsigned int intra : 1;
        unsigned int : 4;
        unsigned int on : 2;
    } b;
    unsigned int w;
};

struct ge_ledge {
    ge_bsf f;
    unsigned char tc[4];
};

struct ge_lbs {
    unsigned char a0, b0, a, b;
    ge_ledge e[4];
};

struct ge_cplane {
    unsigned char a0, b0, a, b;
    unsigned char tc[2][4];
};

struct ge_cbs {
    ge_bsf f[2];
    ge_cplane u;
    ge_cplane v;
};

struct ge_dblk {
    void *vt;
    char pad4[64 - 4];
    ge_sub sub;
    char pad60[0xb4 - 0x60];
    ge_lbs l[2];
    ge_cbs c[2];
};

extern const int ge_ab_tab[2][52] __asm__("d_083799bc");
extern const int ge_tc0_tab[3][52] __asm__("d_08379b5c");
extern const int ge_left_blk[16] __asm__("d_08379dcc");
extern const int ge_top_blk[16] __asm__("d_08379e0c");

int ge_mv_left(ge_dblk *d, int q, int p, int x, int y, int lx, int ly) __asm__("FUN_081eaae0");
int ge_mv_top(ge_dblk *d, int q, int p, int x, int y, int lx, int ly) __asm__("FUN_081eae40");

static inline int ge_clip51(int x)
{
    return x < 0 ? 0 : x > 51 ? 51 : x;
}

#define GE_BLK(x, y) ((((y) & 2) << 2) | (((x) & 2) << 1) | (((y) & 1) << 1) | ((x) & 1))

void ge_bs_mb(ge_dblk *d, int mb) __asm__("FUN_081e9ca0");
void ge_bs_mb(ge_dblk *d0, int mb)
{
    register ge_dblk *d __asm__("r13") = d0;
    __asm__("" : "+r" (d));
    union {
        unsigned char b[32];
        unsigned int w[8];
    } bs;
    register ge_bsf *lv __asm__("r14") = &d->l[0].e[0].f;
    ge_bsf *lh = &d->l[1].e[0].f;
    __asm__ ("" : "+m" (lh));
    __asm__ ("" : "+m" (lh));
    ge_sub *s;

    int field, left, top;
    int aoff, boff, mvlim, slice;
    int n;

    ge_memset(d->c, 0, sizeof d->c);
    ge_memset(d->l, 0, sizeof d->l);
    s = &d->sub;
    if (s->info[mb].mode == 1) {
        ge_memcpy(&d->c[0].f[0], &d->l[0].e[0].f, 4);
        ge_memcpy(&d->c[0].f[1], &d->l[0].e[2].f, 4);
        ge_memcpy(&d->c[1].f[0], &d->l[1].e[0].f, 4);
        ge_memcpy(&d->c[1].f[1], &d->l[1].e[2].f, 4);
        return;
    }
    slice = s->info[mb].mode == 2 ? s->info[mb].slice : -1;
    aoff = s->info[mb].aoff * 2;
    boff = s->info[mb].boff * 2;
    field = s->field == 1;
    mvlim = field ? 2 : 4;

    left = mb % s->mbw ? mb - 1 : -2;
    if (slice >= 0 && left >= 0 && slice != s->info[left].slice)
        { left = -1; }
    n = 0;
    if (left >= 0) {
        if ((s->mbt[left].flags & 0x100) || (s->mbt[mb].flags & 0x100)) {
            lv->w = 0x02020282;
            bs.w[0] = 0x04040404;
        } else {
            unsigned char *f = d->l[0].e[0].f.f;
            for (int j = 0; j < 4; j++) {
                int q = GE_BLK(0, j);
                if ((s->mbt[left].cbp >> ge_left_blk[q]) & 1 || (s->mbt[mb].cbp >> q) & 1) {
                    bs.b[n] = 2;
                    f[j] = 1;
                } else if (ge_mv_left(d, mb, left, 0, j, 4, mvlim)) {
                    bs.b[n] = 1;
                    f[j] = 1;
                }
                n++;
            }
            d->l[0].e[0].f.b.on = f[0] | f[1] | f[2] | f[3];
        }
    }

    n = 4;
    if (s->mbt[mb].flags & 0x100) {
        lv[2 * 2].w = 0x01010141;
        bs.w[2] = 0x03030303;
        if (!(s->mbt[mb].flags & 0x10)) {
            lv[1 * 2].w = 0x01010141;
            lv[3 * 2].w = 0x01010141;
            bs.w[1] = 0x03030303;
            bs.w[3] = 0x03030303;
        }
    } else {
        for (int e = 1; e < 4; e++) {
            if ((s->mbt[mb].flags & 0x10) && (e & 1))
                { n += 4; }
            else {
                unsigned char *f = d->l[0].e[e].f.f;
                __asm__ ("" : "+m" (f));
                for (int j = 0; j < 4; j++) {
                    int q = GE_BLK(e, j);
                    if (s->info[mb].mode != 1) {
                        if (__builtin_expect((s->mbt[mb].cbp >> ge_left_blk[q]) & 1 || (s->mbt[mb].cbp >> q) & 1, 0)) {
                            bs.b[n] = 2;
                            f[j] = 1;
                        } else if (ge_mv_left(d, mb, mb, e, j, 4, mvlim)) {
                            bs.b[n] = 1;
                            f[j] = 1;
                        }
                    }
                    n++;
                }
                d->l[0].e[e].f.b.on = f[0] | f[1] | f[2] | f[3];
            }
        }
    }

    top = mb - s->mbw;
    if (mb < s->mbw)
        { top = -2; }
    if (slice >= 0 && top >= 0 && s->info[top].slice != slice)
        { top = -1; }
    if (top >= 0) {
        if ((s->mbt[top].flags & 0x100) || (s->mbt[mb].flags & 0x100)) {
            if (field) {
                lh->w = 0x01010141;
                bs.w[4] = 0x03030303;
            } else {
                lh->w = 0x02020282;
                bs.w[4] = 0x04040404;
            }
        } else {
            unsigned char *f = d->l[1].e[0].f.f;
            __asm__ ("" : "+r" (f));
            for (int j = 0; j < 4; j++) {
                int q = GE_BLK(j, 0);
                if ((s->mbt[top].cbp >> ge_top_blk[q]) & 1 || (s->mbt[mb].cbp >> q) & 1) {
                    bs.b[16 + j] = 2;
                    f[j] = 1;
                } else if (ge_mv_top(d, mb, top, j, 0, 4, mvlim)) {
                    bs.b[16 + j] = 1;
                    f[j] = 1;
                }
            }
            d->l[1].e[0].f.b.on = f[0] | f[1] | f[2] | f[3];
        }
    }

    n = 4;
    for (int e = 1; e < 4; e++) {
        if ((s->mbt[mb].flags & 0x10) && (e & 1))
            { n += 4; }
        else {
            unsigned char *f = d->l[1].e[e].f.f;
            __asm__ ("" : "+r" (f));
            for (int j = 0; j < 4; j++) {
                int q = GE_BLK(j, e);
                unsigned char v = 3;
                if (!(s->mbt[mb].flags & 0x100)) {
                    if ((s->mbt[mb].cbp >> ge_top_blk[q]) & 1 || (s->mbt[mb].cbp >> q) & 1)
                        { v = 2; }
                    else if (ge_mv_top(d, mb, mb, j, e, 4, mvlim))
                        { v = 1; }
                    else
                        { goto next; }
                }
                bs.b[16 + n] = v;
                f[j] = 1;
            next:
                n++;
            }
            d->l[1].e[e].f.b.on = f[0] | f[1] | f[2] | f[3];
        }
    }

    ge_memcpy(&d->c[0].f[0], &d->l[0].e[0].f, 4);
    ge_memcpy(&d->c[0].f[1], &d->l[0].e[2].f, 4);
    ge_memcpy(&d->c[1].f[0], &d->l[1].e[0].f, 4);
    ge_memcpy(&d->c[1].f[1], &d->l[1].e[2].f, 4);

    if (d->l[0].e[0].f.b.on) {
        int qp = (s->info[left].qp + s->info[mb].qp + 1) >> 1;
        __asm__ ("" : "+r" (qp));
        int ib = ge_clip51(qp + boff);
        int ia = ge_clip51(qp + aoff);
        int iu, iv;
        d->l[0].a0 = ge_ab_tab[0][ia];
        d->l[0].b0 = ge_ab_tab[1][ib];
        qp = (s->info[left].qpc[0] + s->info[mb].qpc[0] + 1) >> 1;
        ib = ge_clip51(qp + boff);
        iu = ge_clip51(qp + aoff);
        qp = (s->info[left].qpc[1] + s->info[mb].qpc[1] + 1) >> 1;
        d->c[0].u.a0 = ge_ab_tab[0][iu];
        d->c[0].u.b0 = ge_ab_tab[1][ib];
        ib = ge_clip51(qp + boff);
        iv = ge_clip51(qp + aoff);
        d->c[0].v.a0 = ge_ab_tab[0][iv];
        d->c[0].v.b0 = ge_ab_tab[1][ib];
        for (int k = 0; k < 4; k++) {
            if (d->l[0].e[0].f.f[k] & 1) {
                int t = bs.b[k] - 1;
                d->l[0].e[0].tc[k] = ge_tc0_tab[t][ia];
                d->c[0].u.tc[0][k] = ge_tc0_tab[t][iu];
                d->c[0].v.tc[0][k] = ge_tc0_tab[t][iv];
            }
        }
    }
    if (d->l[1].e[0].f.b.on) {
        int qp = (s->info[top].qp + s->info[mb].qp + 1) >> 1;
        int ia = ge_clip51(qp + aoff);
        __asm__ ("" : "+r" (ia));
        __asm__ ("" : "+r" (ia));
        int ib = ge_clip51(qp + boff);
        int iu, iv;
        d->l[1].a0 = ge_ab_tab[0][ia];
        d->l[1].b0 = ge_ab_tab[1][ib];
        qp = (s->info[top].qpc[0] + s->info[mb].qpc[0] + 1) >> 1;
        iu = ge_clip51(qp + aoff);
        ib = ge_clip51(qp + boff);
        d->c[1].u.a0 = ge_ab_tab[0][iu];
        d->c[1].u.b0 = ge_ab_tab[1][ib];
        qp = (s->info[top].qpc[1] + s->info[mb].qpc[1] + 1) >> 1;
        iv = ge_clip51(qp + aoff);
        ib = ge_clip51(qp + boff);
        d->c[1].v.a0 = ge_ab_tab[0][iv];
        d->c[1].v.b0 = ge_ab_tab[1][ib];
        for (int k = 0; k < 4; k++) {
            if (d->l[1].e[0].f.f[k] & 1) {
                int t = bs.b[16 + k] - 1;
                *(volatile __typeof__(d->l[1].e[0].tc[k]) *)&d->l[1].e[0].tc[k] = ge_tc0_tab[t][ia];
                d->c[1].u.tc[0][k] = ge_tc0_tab[t][iu];
                d->c[1].v.tc[0][k] = ge_tc0_tab[t][iv];
            }
        }
    }
    if (d->l[0].e[1].f.b.on || d->l[0].e[2].f.b.on || d->l[0].e[3].f.b.on ||
        d->l[1].e[1].f.b.on || d->l[1].e[2].f.b.on || d->l[1].e[3].f.b.on) {
        int qp = (s->info[mb].qp + s->info[mb].qp) >> 1;
        int ia = ge_clip51(qp + aoff);
        int ib = ge_clip51(qp + boff);
        int iu, iv;
        d->l[0].a = d->l[1].a = ge_ab_tab[0][ia];
        d->l[0].b = d->l[1].b = ge_ab_tab[1][ib];
        qp = (s->info[mb].qpc[0] + s->info[mb].qpc[0]) >> 1;
        iu = ge_clip51(qp + aoff);
        ib = ge_clip51(qp + boff);
        qp = (s->info[mb].qpc[1] + s->info[mb].qpc[1]) >> 1;
        d->c[0].u.a = d->c[1].u.a = ge_ab_tab[0][iu];
        d->c[0].u.b = d->c[1].u.b = ge_ab_tab[1][ib];
        iv = ge_clip51(qp + aoff);
        ib = ge_clip51(qp + boff);
        __asm__ ("" : "+m" (ib));
        d->c[0].v.a = d->c[1].v.a = ge_ab_tab[0][iv];
        d->c[0].v.b = d->c[1].v.b = ge_ab_tab[1][ib];
        for (int k = 4; k < 16; k++) {
            if (d->l[0].e[k >> 2].f.f[k & 3] & 1)
                { d->l[0].e[k >> 2].tc[k & 3] = ge_tc0_tab[bs.b[k] - 1][ia]; }
            if (d->l[1].e[k >> 2].f.f[k & 3] & 1)
                { d->l[1].e[k >> 2].tc[k & 3] = ge_tc0_tab[bs.b[16 + k] - 1][ia]; }
        }
        for (int k = 8; k < 12; k++) {
            if (d->l[0].e[k >> 2].f.f[k & 3] & 1) {
                int t = bs.b[k] - 1;
                d->c[0].u.tc[1][k & 3] = ge_tc0_tab[t][iu];
                d->c[0].v.tc[1][k & 3] = ge_tc0_tab[t][iv];
            }
            if (d->l[1].e[k >> 2].f.f[k & 3] & 1) {
                int t = bs.b[16 + k] - 1;
                d->c[1].u.tc[1][k & 3] = ge_tc0_tab[t][iu];
                d->c[1].v.tc[1][k & 3] = ge_tc0_tab[t][iv];
            }
        }
    }
}
