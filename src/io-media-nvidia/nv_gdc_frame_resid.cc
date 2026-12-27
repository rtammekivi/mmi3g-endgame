/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */

extern const int hd_blk_x[16] __asm__("d_0837a544");
extern const int hd_blk_y[16] __asm__("d_0837a584");

struct hd_mb {
    unsigned short f0;
    unsigned short cbp4;
    unsigned char cbp8;
    unsigned char f5;
    unsigned char ac[2];
    unsigned char dc[2];
};

struct hd_pps {
    char pad[0x138];
    int qp;
    int qpc[2];
};

union hd_dc4 {
    short v[4];
    int w[2];
};

struct hd_ent {
    int mv[4][2];
    int lw[2], lo[2];
    int cw[2][2];
    int co[2][2];
    int ref[2];
    int llog, clog;
    int type;
    unsigned char x, y, w, h;
};

struct hd_slc {
    unsigned char out[16][16];
    char pad100[0x120];
    char coefc[8][32];
    short dc[2][4];
    char coef8[4][128];
    char pad530[0x5c0 - 0x530];
    hd_ent ent[16];
    char padc40[0xc80 - 0x5c0 - 16 * 104];
    unsigned char scale4[3][16];
    unsigned char scale8[64];
    char padcf0[8];
    unsigned char *pl[3];
    unsigned char *ry[2][16];
    unsigned char *ru[2][16];
    unsigned char *rv[2][16];
    char pade84[0xec4 - 0xe84];
    int ystride;
    int cstride;
    int fec;
    int lossless;
    char paded4[0xf30 - 0xed4];
    int w, h, x, y;
    int f40;
    int nent;
};

struct hd_resid {
    short y[16][16];
    short c[2][4][16];
};

struct hd_ctx {
    int n;
    void *buf;
    hd_mb *mb;
    hd_pps *pps;
    hd_slc *slc;
    void *f20;
    void *f24;
    void *xf;
};

struct hd_gdc {
    char pad0[0x1a4];
    int param[4];
    char pad1b4[0x33c - 0x1b4];
    hd_ctx q;
};

void hd_luma(hd_gdc *g, int w, int h, int x, int y, const int *mv, int n, int m, const unsigned char *src, int stride,
             unsigned char *dst) __asm__("FUN_08289180");
void hd_chroma(hd_gdc *g, int w, int h, int x, int y, const int *mv, int n, int m, const unsigned char *su,
               const unsigned char *sv, int stride, unsigned char *du, unsigned char *dv) __asm__("FUN_08288860");
void hd_wpred(hd_gdc *g, unsigned char *d, const unsigned char *s, int logwd, int w, int o, int x0, int y0, int wd,
              int ht) __asm__("FUN_08288f80");
void hd_wpred_bi(hd_gdc *g, unsigned char *d, const unsigned char *s0, const unsigned char *s1, int logwd, int w0,
                 int w1, int o0, int o1, int x0, int y0, int wd, int ht) __asm__("FUN_08289080");
void hd_wpred16(hd_gdc *g, unsigned char *d, const unsigned char *s, int logwd, int w, int o, int x0, int y0, int wd,
                int ht) __asm__("FUN_0828b060");
void hd_wpred16_bi(hd_gdc *g, unsigned char *d, const unsigned char *s0, const unsigned char *s1, int logwd, int w0,
                   int w1, int o0, int o1, int x0, int y0, int wd, int ht) __asm__("FUN_0828b160");
void hd_add4(hd_gdc *g, unsigned char *p, short *b, unsigned char *d, int stride) __asm__("_ZN19CNvH264decTransform12ReconLuma4x4EPKhPKsPhi");
void hd_copy4(hd_gdc *g, unsigned char *p, unsigned char *d, int stride) __asm__("_ZN19CNvH264decTransform11CopyLuma4x4EPKhPhi");
void hd_addc(hd_gdc *g, unsigned char *p, short *b, unsigned char *d, int stride) __asm__("_ZN19CNvH264decTransform14ReconChroma4x4EPKhPKsPhi");
void hd_copyc(hd_gdc *g, unsigned char *p, unsigned char *d, int stride) __asm__("_ZN19CNvH264decTransform13CopyChroma4x4EPKhPhi");
void hd_frame_r(hd_gdc *g, hd_resid *e) __asm__("FUN_08255960");

static inline int hd_clip(int v)
{
    int m = 255;
    int r = 0;
    if (v >= 0) {
        r = v;
        if (v > m)
            r = m;
    }
    return r;
}

void hd_frame_r(hd_gdc *const g, hd_resid *res)
{
    unsigned char p0[16][16];
    unsigned char p1[16][16];
    unsigned char c0[2][8][8];
    unsigned char c1[2][8][8];
    unsigned char cout[2][8][8];
    int r, k, c, i, x, y;
    short *b = res->y[0];
    unsigned char *out = g->q.slc->out[0];

    for (k = 0; k < g->q.slc->nent; k++) {
        hd_ent *e = &g->q.slc->ent[k];
        switch (e->type) {
        case 1:
            if (e->llog < 0) {
                hd_luma(g, g->q.slc->w, g->q.slc->h, g->q.slc->x + e->x, g->q.slc->y + e->y, e->mv[0], e->w, e->h,
                        g->q.slc->ry[0][e->ref[0]], g->q.slc->ystride, &out[e->y * 16 + e->x]);
            } else {
                hd_luma(g, g->q.slc->w, g->q.slc->h, g->q.slc->x + e->x, g->q.slc->y + e->y, e->mv[0], e->w, e->h,
                        g->q.slc->ry[0][e->ref[0]], g->q.slc->ystride, &p0[e->y][e->x]);
                hd_wpred16(g, out, p0[0], e->llog, e->lw[0], e->lo[0], e->x, e->y, e->w, e->h);
            }
            if (e->clog < 0) {
                hd_chroma(g, g->q.slc->w >> 1, g->q.slc->h >> 1, g->q.slc->x + e->x, g->q.slc->y + e->y, e->mv[2], e->w,
                          e->h, g->q.slc->ru[0][e->ref[0]], g->q.slc->rv[0][e->ref[0]], g->q.slc->cstride,
                          &cout[0][e->y >> 1][e->x >> 1], &cout[1][e->y >> 1][e->x >> 1]);
            } else {
                hd_chroma(g, g->q.slc->w >> 1, g->q.slc->h >> 1, g->q.slc->x + e->x, g->q.slc->y + e->y, e->mv[2], e->w,
                          e->h, g->q.slc->ru[0][e->ref[0]], g->q.slc->rv[0][e->ref[0]], g->q.slc->cstride,
                          &c0[0][e->y >> 1][e->x >> 1], &c0[1][e->y >> 1][e->x >> 1]);
                hd_wpred(g, cout[0][0], c0[0][0], e->clog, e->cw[0][0], e->co[0][0], e->x >> 1, e->y >> 1, e->w >> 1,
                         e->h >> 1);
                hd_wpred(g, cout[1][0], c0[1][0], e->clog, e->cw[1][0], e->co[1][0], e->x >> 1, e->y >> 1, e->w >> 1,
                         e->h >> 1);
            }
            break;
        case 2:
            if (e->llog < 0) {
                hd_luma(g, g->q.slc->w, g->q.slc->h, g->q.slc->x + e->x, g->q.slc->y + e->y, e->mv[1], e->w, e->h,
                        g->q.slc->ry[1][e->ref[1]], g->q.slc->ystride, &out[e->y * 16 + e->x]);
            } else {
                hd_luma(g, g->q.slc->w, g->q.slc->h, g->q.slc->x + e->x, g->q.slc->y + e->y, e->mv[1], e->w, e->h,
                        g->q.slc->ry[1][e->ref[1]], g->q.slc->ystride, &p1[e->y][e->x]);
                hd_wpred16(g, out, p1[0], e->llog, e->lw[1], e->lo[1], e->x, e->y, e->w, e->h);
            }
            if (e->clog < 0) {
                hd_chroma(g, g->q.slc->w >> 1, g->q.slc->h >> 1, g->q.slc->x + e->x, g->q.slc->y + e->y, e->mv[3], e->w,
                          e->h, g->q.slc->ru[1][e->ref[1]], g->q.slc->rv[1][e->ref[1]], g->q.slc->cstride,
                          &cout[0][e->y >> 1][e->x >> 1], &cout[1][e->y >> 1][e->x >> 1]);
            } else {
                hd_chroma(g, g->q.slc->w >> 1, g->q.slc->h >> 1, g->q.slc->x + e->x, g->q.slc->y + e->y, e->mv[3], e->w,
                          e->h, g->q.slc->ru[1][e->ref[1]], g->q.slc->rv[1][e->ref[1]], g->q.slc->cstride,
                          &c1[0][e->y >> 1][e->x >> 1], &c1[1][e->y >> 1][e->x >> 1]);
                hd_wpred(g, cout[0][0], c1[0][0], e->clog, e->cw[0][1], e->co[0][1], e->x >> 1, e->y >> 1, e->w >> 1,
                         e->h >> 1);
                hd_wpred(g, cout[1][0], c1[1][0], e->clog, e->cw[1][1], e->co[1][1], e->x >> 1, e->y >> 1, e->w >> 1,
                         e->h >> 1);
            }
            break;
        case 3:
            hd_luma(g, g->q.slc->w, g->q.slc->h, g->q.slc->x + e->x, g->q.slc->y + e->y, e->mv[0], e->w, e->h,
                    g->q.slc->ry[0][e->ref[0]], g->q.slc->ystride, &p0[e->y][e->x]);
            hd_luma(g, g->q.slc->w, g->q.slc->h, g->q.slc->x + e->x, g->q.slc->y + e->y, e->mv[1], e->w, e->h,
                    g->q.slc->ry[1][e->ref[1]], g->q.slc->ystride, &p1[e->y][e->x]);
            hd_wpred16_bi(g, out, p0[0], p1[0], e->llog, e->lw[0], e->lw[1], e->lo[0], e->lo[1], e->x, e->y, e->w,
                          e->h);
            hd_chroma(g, g->q.slc->w >> 1, g->q.slc->h >> 1, g->q.slc->x + e->x, g->q.slc->y + e->y, e->mv[2], e->w,
                      e->h, g->q.slc->ru[0][e->ref[0]], g->q.slc->rv[0][e->ref[0]], g->q.slc->cstride,
                      &c0[0][e->y >> 1][e->x >> 1], &c0[1][e->y >> 1][e->x >> 1]);
            hd_chroma(g, g->q.slc->w >> 1, g->q.slc->h >> 1, g->q.slc->x + e->x, g->q.slc->y + e->y, e->mv[3], e->w,
                      e->h, g->q.slc->ru[1][e->ref[1]], g->q.slc->rv[1][e->ref[1]], g->q.slc->cstride,
                      &c1[0][e->y >> 1][e->x >> 1], &c1[1][e->y >> 1][e->x >> 1]);
            hd_wpred_bi(g, cout[0][0], c0[0][0], c1[0][0], e->clog, e->cw[0][0], e->cw[0][1], e->co[0][0], e->co[0][1],
                        e->x >> 1, e->y >> 1, e->w >> 1, e->h >> 1);
            hd_wpred_bi(g, cout[1][0], c0[1][0], c1[1][0], e->clog, e->cw[1][0], e->cw[1][1], e->co[1][0], e->co[1][1],
                        e->x >> 1, e->y >> 1, e->w >> 1, e->h >> 1);
            break;
        }
    }

    if (!(g->q.mb->f0 & 16)) {
        for (i = 0; i < 16; i++) {
            x = hd_blk_x[i];
            y = hd_blk_y[i];
            if ((g->q.mb->cbp4 >> i) & 1) {
                hd_add4(g, &out[y * 16 + x], b, g->q.slc->pl[0] + (g->q.slc->ystride * y + x), g->q.slc->ystride);
            } else {
                hd_copy4(g, &out[y * 16 + x], g->q.slc->pl[0] + (g->q.slc->ystride * y + x), g->q.slc->ystride);
            }
            b += 16;
        }
    } else {
        for (i = 0; i < 4; i++) {
            x = (i & 1) * 8;
            y = (i & 2) * 4;
            int n = 0;
            int o = 0;
            unsigned char *p = &out[y * 16 + x];
            int stride = g->q.slc->ystride;
            unsigned char *d = g->q.slc->pl[0] + (stride * y + x);
            short *s = b;
            for (r = 0; r < 8; r++) {
                d[0] = hd_clip(p[o] + s[n]);
                const unsigned char *t = p + o;
                d[1] = hd_clip(t[1] + s[n + 1]);
                d[2] = hd_clip(t[2] + s[n + 2]);
                d[3] = hd_clip(t[3] + s[n + 3]);
                d[4] = hd_clip(t[4] + s[n + 4]);
                d[5] = hd_clip(t[5] + s[n + 5]);
                d[6] = hd_clip(t[6] + s[n + 6]);
                d[7] = hd_clip(t[7] + s[n + 7]);
                n += 8;
                d += stride;
                o += 16;
            }
            b += 64;
        }
    }

    for (c = 0; c < 2; c++) {
        b = res->c[0][0];
        if (c)
            b = res->c[1][0];
        for (i = 0; i < 4; i++) {
            x = (i & 1) * 4;
            y = (i >> 1) * 4;
            if (((g->q.mb->ac[c] >> i) & 1) || g->q.mb->dc[c])
                hd_addc(g, &cout[c][y][x], b, g->q.slc->pl[1 + c] + (g->q.slc->cstride * y + x), g->q.slc->cstride);
            else
                hd_copyc(g, &cout[c][y][x], g->q.slc->pl[1 + c] + (g->q.slc->cstride * y + x), g->q.slc->cstride);
            b += 16;
        }
    }
}

void hd_set_param(hd_gdc *g, int i, int v) __asm__("FUN_08256820");
void hd_set_param(hd_gdc *g, int i, int v)
{
    g->param[i] = v;
}
